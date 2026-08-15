#include "LeapInputManager.h"

#include <cmath>

#if JUCE_WINDOWS
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#else
#include <dlfcn.h>
#endif

namespace
{
    constexpr std::uint32_t pollTimeoutMs = 8;

    float distanceMm(const LEAP_VECTOR& a, const LEAP_VECTOR& b) noexcept
    {
        const float dx = a.x - b.x;
        const float dy = a.y - b.y;
        const float dz = a.z - b.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

#if JUCE_WINDOWS
    void* loadLibrary(const wchar_t* name)
    {
        return reinterpret_cast<void*>(::LoadLibraryExW(name, nullptr, LOAD_LIBRARY_SEARCH_DEFAULT_DIRS));
    }

    void* getSymbol(void* module, const char* name)
    {
        return reinterpret_cast<void*>(::GetProcAddress(reinterpret_cast<HMODULE>(module), name));
    }

    void unloadLibrary(void* module)
    {
        if (module != nullptr)
            ::FreeLibrary(reinterpret_cast<HMODULE>(module));
    }
#else
    void* loadLibrary(const char* name) { return ::dlopen(name, RTLD_NOW | RTLD_LOCAL); }
    void* getSymbol(void* module, const char* name) { return ::dlsym(module, name); }
    void unloadLibrary(void* module) { if (module != nullptr) ::dlclose(module); }
#endif

    template <typename FunctionPointer>
    bool bindFunction(void* module, FunctionPointer& target, const char* name)
    {
        target = reinterpret_cast<FunctionPointer>(getSymbol(module, name));
        return target != nullptr;
    }
}

LeapInputManager::~LeapInputManager()
{
    stop();
}

bool LeapInputManager::LeapApi::load()
{
    unload();

#if JUCE_WINDOWS
    module = loadLibrary(L"LeapC.dll");
#elif JUCE_MAC
    module = loadLibrary("libLeapC.dylib");
#else
    module = loadLibrary("libLeapC.so");
#endif

    if (module == nullptr)
    {
        error = "LeapC runtime library could not be loaded.";
        return false;
    }

    const bool allBound =
        bindFunction(module, createConnection, "LeapCreateConnection") &&
        bindFunction(module, openConnection, "LeapOpenConnection") &&
        bindFunction(module, pollConnection, "LeapPollConnection") &&
        bindFunction(module, closeConnection, "LeapCloseConnection") &&
        bindFunction(module, destroyConnection, "LeapDestroyConnection");

    if (!allBound)
    {
        error = "LeapC.dll was found, but one or more required LeapC exports are missing.";
        unload();
        return false;
    }

    error.clear();
    return true;
}

void LeapInputManager::LeapApi::unload() noexcept
{
    createConnection = nullptr;
    openConnection = nullptr;
    pollConnection = nullptr;
    closeConnection = nullptr;
    destroyConnection = nullptr;

    unloadLibrary(module);
    module = nullptr;
}

bool LeapInputManager::start()
{
    if (running.load(std::memory_order_acquire))
        return true;

    stop();

    if (!api.load())
    {
        const juce::SpinLock::ScopedLockType lock(errorLock);
        lastError = api.getError();
        return false;
    }

    LEAP_CONNECTION_CONFIG config{};
    config.size = sizeof(config);

    if (api.createConnection(&config, &connection) != eLeapRS_Success || connection == nullptr)
    {
        const juce::SpinLock::ScopedLockType lock(errorLock);
        lastError = "LeapCreateConnection failed.";
        api.unload();
        return false;
    }

    if (api.openConnection(connection) != eLeapRS_Success)
    {
        const juce::SpinLock::ScopedLockType lock(errorLock);
        lastError = "LeapOpenConnection failed. Check the Ultraleap Tracking Service.";
        api.destroyConnection(connection);
        connection = nullptr;
        api.unload();
        return false;
    }

    shouldExit.store(false, std::memory_order_release);
    running.store(true, std::memory_order_release);
    worker = std::thread(&LeapInputManager::threadMain, this);
    return true;
}

void LeapInputManager::stop() noexcept
{
    shouldExit.store(true, std::memory_order_release);

    if (worker.joinable())
        worker.join();

    running.store(false, std::memory_order_release);

    if (connection != nullptr && api.isLoaded())
    {
        api.closeConnection(connection);
        api.destroyConnection(connection);
        connection = nullptr;
    }

    api.unload();
    publishNoHand(0);
}

LeapInputManager::Snapshot LeapInputManager::getLatestSnapshot() const noexcept
{
    Snapshot copy;

    for (int attempt = 0; attempt < 4; ++attempt)
    {
        const auto before = lockSequence.load(std::memory_order_acquire);
        if ((before & 1u) != 0u)
            continue;

        copy = sharedSnapshot;
        std::atomic_thread_fence(std::memory_order_acquire);

        const auto after = lockSequence.load(std::memory_order_relaxed);
        if (before == after)
            return copy;
    }

    return copy;
}

juce::String LeapInputManager::getLastError() const
{
    const juce::SpinLock::ScopedLockType lock(errorLock);
    return lastError;
}

void LeapInputManager::threadMain() noexcept
{
    while (!shouldExit.load(std::memory_order_acquire))
    {
        LEAP_CONNECTION_MESSAGE message{};
        const auto result = api.pollConnection(connection, pollTimeoutMs, &message);

        if (result == eLeapRS_Timeout)
            continue;

        if (result != eLeapRS_Success)
        {
            publishNoHand(juce::Time::getHighResolutionTicks());
            continue;
        }

        if (message.type != eLeapEventType_Tracking || message.tracking_event == nullptr)
            continue;

        const auto& event = *message.tracking_event;

        if (event.nHands == 0 || event.pHands == nullptr)
        {
            publishNoHand(event.info.timestamp);
            continue;
        }

        // Monophonic controller: use the first tracked hand.
        const auto& hand = event.pHands[0];
        const auto& thumbTip = hand.digits[0].distal.next_joint;
        const auto& indexTip = hand.digits[1].distal.next_joint;
        const auto& middleTip = hand.digits[2].distal.next_joint;
        const auto& wrist = hand.arm.next_joint;

        Snapshot next;
        next.handVisible = true;
        next.palmXmm = hand.palm.position.x;
        next.wristXmm = wrist.x;
        next.indexTipXmm = indexTip.x;
        next.palmYmm = hand.palm.position.y;
        next.palmZmm = hand.palm.position.z;
        next.grabStrength = juce::jlimit(0.0f, 1.0f, hand.grab_strength);
        next.pinchStrength = juce::jlimit(0.0f, 1.0f, hand.pinch_strength);
        next.indexExtended = hand.digits[1].is_extended != 0;
        next.middleExtended = hand.digits[2].is_extended != 0;
        next.ringExtended = hand.digits[3].is_extended != 0;
        next.pinkyExtended = hand.digits[4].is_extended != 0;
        next.thumbIndexDistanceMm = distanceMm(thumbTip, indexTip);
        next.thumbMiddleDistanceMm = distanceMm(thumbTip, middleTip);
        next.indexMiddleDistanceMm = distanceMm(indexTip, middleTip);
        next.frameTimestampUs = event.info.timestamp;
        next.sequence = event.info.frame_id;
        publish(next);
    }

    running.store(false, std::memory_order_release);
}

void LeapInputManager::publish(const Snapshot& value) noexcept
{
    lockSequence.fetch_add(1, std::memory_order_acq_rel); // odd: write in progress
    sharedSnapshot = value;
    lockSequence.fetch_add(1, std::memory_order_release); // even: published
}

void LeapInputManager::publishNoHand(std::int64_t timestampUs) noexcept
{
    Snapshot next;
    next.frameTimestampUs = timestampUs;
    publish(next);
}

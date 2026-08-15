#pragma once

#include <atomic>
#include <cstdint>
#include <thread>

#include <juce_core/juce_core.h>
#include <LeapC.h>

class LeapInputManager
{
public:
    struct Snapshot
    {
        bool handVisible = false;

        float palmXmm = 0.0f;
        float wristXmm = 0.0f;
        float indexTipXmm = 0.0f;

        float palmYmm = 0.0f;
        float palmZmm = 0.0f;

        float grabStrength = 0.0f;
        float pinchStrength = 0.0f;

        // Per-finger extension states from LeapC. These are used by the
        // low-latency piano-key gate without doing geometry on the audio thread.
        bool indexExtended = true;
        bool middleExtended = true;
        bool ringExtended = true;
        bool pinkyExtended = true;

        // Pairwise fingertip distances used by Three-Finger Pinch mode.
        float thumbIndexDistanceMm = 1000.0f;
        float thumbMiddleDistanceMm = 1000.0f;
        float indexMiddleDistanceMm = 1000.0f;

        std::int64_t frameTimestampUs = 0;
        std::uint64_t sequence = 0;
    };

    LeapInputManager() = default;
    ~LeapInputManager();

    LeapInputManager(const LeapInputManager&) = delete;
    LeapInputManager& operator=(const LeapInputManager&) = delete;

    bool start();
    void stop() noexcept;

    [[nodiscard]] Snapshot getLatestSnapshot() const noexcept;
    [[nodiscard]] bool isRunning() const noexcept { return running.load(std::memory_order_acquire); }
    [[nodiscard]] juce::String getLastError() const;

private:
    class LeapApi
    {
    public:
        bool load();
        void unload() noexcept;
        [[nodiscard]] bool isLoaded() const noexcept { return module != nullptr; }
        [[nodiscard]] juce::String getError() const { return error; }

        decltype(&LeapCreateConnection) createConnection = nullptr;
        decltype(&LeapOpenConnection) openConnection = nullptr;
        decltype(&LeapPollConnection) pollConnection = nullptr;
        decltype(&LeapCloseConnection) closeConnection = nullptr;
        decltype(&LeapDestroyConnection) destroyConnection = nullptr;

    private:
        void* module = nullptr;
        juce::String error;
    };

    void threadMain() noexcept;
    void publish(const Snapshot& value) noexcept;
    void publishNoHand(std::int64_t timestampUs) noexcept;

    LeapApi api;
    LEAP_CONNECTION connection = nullptr;

    std::thread worker;
    std::atomic<bool> shouldExit{ false };
    std::atomic<bool> running{ false };

    // Single-writer seqlock. Leap thread writes; audio/UI threads read without locks.
    mutable std::atomic<std::uint64_t> lockSequence{ 0 };
    Snapshot sharedSnapshot;

    mutable juce::SpinLock errorLock;
    juce::String lastError;
};

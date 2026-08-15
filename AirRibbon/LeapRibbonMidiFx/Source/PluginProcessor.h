#pragma once

#include <atomic>
#include <juce_audio_processors/juce_audio_processors.h>

#include "LeapInputManager.h"

class LeapRibbonAudioProcessor final : public juce::AudioProcessor
{
public:
    struct UiState
    {
        bool handVisible = false;
        bool gateClosed = false;
        float normalisedX = 0.5f;
        int hoveredNote = -1;
        int soundingNote = -1;
    };

    LeapRibbonAudioProcessor();
    ~LeapRibbonAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return true; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    [[nodiscard]] UiState getUiState() const noexcept;
    [[nodiscard]] juce::AudioProcessorValueTreeState& getParameters() noexcept { return parameters; }

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    enum class XPositionMode : int
    {
        palm = 0,
        wrist,
        indexTip
    };

    enum class GateMode : int
    {
        fist = 0,
        pinch,
        threeFingerPinch,
        indexKey,
        fastSqueeze
    };

    static constexpr int midiChannel = 1;
    static constexpr int pitchBendRangeSemitones = 48;
    static constexpr float trackingMinXmm = -220.0f;
    static constexpr float trackingMaxXmm = 220.0f;

    static constexpr float fistOnThreshold = 0.72f;
    static constexpr float fistOffThreshold = 0.56f;
    static constexpr float pinchOnThreshold = 0.78f;
    static constexpr float pinchOffThreshold = 0.58f;
    static constexpr float threeFingerOnDistanceMm = 24.0f;
    static constexpr float threeFingerOffDistanceMm = 34.0f;

    // Index Key: at least two support fingers must remain curled. The index
    // finger then behaves like a short-travel piano key.
    static constexpr int indexKeyMinimumCurledSupportFingers = 2;

    // Fast Squeeze: trigger from closing speed, but require a minimum amount
    // of actual closure to reject tracking spikes. Values are grab-strength
    // units per second and can be tuned after performance testing.
    static constexpr float fastSqueezeOnVelocityPerSecond = 2.20f;
    static constexpr float fastSqueezeMinimumGrab = 0.30f;
    static constexpr float fastSqueezeReleaseGrab = 0.20f;
    static constexpr float fastSqueezeReleaseVelocityPerSecond = -1.20f;
    static constexpr double staleFrameSeconds = 0.15;

    void sendNoteOn(juce::MidiBuffer&, int note, int sampleOffset);
    void sendNoteOff(juce::MidiBuffer&, int note, int sampleOffset);
    void sendPitchBend(juce::MidiBuffer&, int value14Bit, int sampleOffset);
    void sendPitchBendRangeRpn(juce::MidiBuffer&, int sampleOffset);
    void silence(juce::MidiBuffer&, int sampleOffset);
    void publishUi(bool handVisible, bool gateClosed, float normalisedX,
        int hoveredNote, int soundingNote) noexcept;

    [[nodiscard]] bool isSnapshotFresh(const LeapInputManager::Snapshot&) const noexcept;
    [[nodiscard]] static int noteFromPosition(float continuousNote, int baseNote, int totalNotes) noexcept;
    [[nodiscard]] static int bendFromSemitoneDelta(float semitones) noexcept;
    [[nodiscard]] static float selectedXmm(const LeapInputManager::Snapshot&, XPositionMode) noexcept;
    [[nodiscard]] bool updateGateState(const LeapInputManager::Snapshot&, GateMode) noexcept;
    void resetGateDetectorState() noexcept;

    juce::AudioProcessorValueTreeState parameters;
    LeapInputManager leapManager;

    bool gateClosed = false;
    int soundingNote = -1;
    int discreteLatchedNote = -1;
    float glideAnchorPosition = 0.0f;
    int glideAnchorNote = -1;
    bool bendRangeSent = false;
    bool previousGlideEnabled = false;
    int previousXPositionMode = 0;
    int previousGateMode = 0;

    // State used only by the tracking-derived gate detectors. Updated once per
    // new Leap frame, never allocated and never locked on the audio thread.
    std::uint64_t gateDetectorSequence = 0;
    std::int64_t previousGateTimestampUs = 0;
    float previousGrabStrength = 0.0f;
    float grabVelocityPerSecond = 0.0f;

    mutable std::uint64_t previousTrackingSequence = 0;
    mutable double lastTrackingChangeSeconds = 0.0;

    std::atomic<bool> uiHandVisible{ false };
    std::atomic<bool> uiGateClosed{ false };
    std::atomic<float> uiNormalisedX{ 0.5f };
    std::atomic<int> uiHoveredNote{ -1 };
    std::atomic<int> uiSoundingNote{ -1 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LeapRibbonAudioProcessor)
};

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace ParameterIds
{
    constexpr auto baseNote = "baseNote";
    constexpr auto octaves = "octaves";
    constexpr auto glide = "glide";
    constexpr auto xPosition = "xPosition";
    constexpr auto gateMode = "gateMode";
}

LeapRibbonAudioProcessor::LeapRibbonAudioProcessor()
    : AudioProcessor(BusesProperties()),
    parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

LeapRibbonAudioProcessor::~LeapRibbonAudioProcessor()
{
    leapManager.stop();
}

juce::AudioProcessorValueTreeState::ParameterLayout LeapRibbonAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID{ ParameterIds::baseNote, 1 }, "Base Note", 0, 127, 48));

    layout.add(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID{ ParameterIds::octaves, 1 }, "Octaves", 1, 4, 2));

    layout.add(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID{ ParameterIds::glide, 1 }, "Glide", true));

    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID{ ParameterIds::xPosition, 1 }, "X Position",
        juce::StringArray{ "Palm", "Wrist", "Index Tip" }, 0));

    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID{ ParameterIds::gateMode, 1 }, "Note On",
        juce::StringArray{ "Fist", "Pinch", "Three-Finger Pinch",
                            "Index Key", "Fast Squeeze" }, 0));

    return layout;
}

void LeapRibbonAudioProcessor::prepareToPlay(double, int)
{
    gateClosed = false;
    soundingNote = -1;
    discreteLatchedNote = -1;
    glideAnchorNote = -1;
    bendRangeSent = false;
    previousGlideEnabled = false;
    previousXPositionMode = juce::roundToInt(parameters.getRawParameterValue(ParameterIds::xPosition)->load());
    previousGateMode = juce::roundToInt(parameters.getRawParameterValue(ParameterIds::gateMode)->load());
    resetGateDetectorState();
    leapManager.start();
}

void LeapRibbonAudioProcessor::releaseResources()
{
    leapManager.stop();
    gateClosed = false;
    soundingNote = -1;
    discreteLatchedNote = -1;
    glideAnchorNote = -1;
    bendRangeSent = false;
    resetGateDetectorState();
    publishUi(false, false, 0.5f, -1, -1);
}

bool LeapRibbonAudioProcessor::isBusesLayoutSupported(const BusesLayout&) const
{
    return true;
}

juce::AudioProcessorEditor* LeapRibbonAudioProcessor::createEditor()
{
    return new LeapRibbonAudioProcessorEditor(*this);
}

void LeapRibbonAudioProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi)
{
    audio.clear();

    const auto snapshot = leapManager.getLatestSnapshot();
    const bool handVisible = snapshot.handVisible && isSnapshotFresh(snapshot);

    const int baseNote = juce::roundToInt(parameters.getRawParameterValue(ParameterIds::baseNote)->load());
    const int octaves = juce::roundToInt(parameters.getRawParameterValue(ParameterIds::octaves)->load());
    const bool glideEnabled = parameters.getRawParameterValue(ParameterIds::glide)->load() >= 0.5f;
    const int xModeIndex = juce::roundToInt(parameters.getRawParameterValue(ParameterIds::xPosition)->load());
    const int gateModeIndex = juce::roundToInt(parameters.getRawParameterValue(ParameterIds::gateMode)->load());
    const auto xMode = static_cast<XPositionMode>(juce::jlimit(0, 2, xModeIndex));
    const auto selectedGateMode = static_cast<GateMode>(juce::jlimit(0, 4, gateModeIndex));
    const int totalNotes = octaves * 12;

    if (glideEnabled != previousGlideEnabled
        || xModeIndex != previousXPositionMode
        || gateModeIndex != previousGateMode)
    {
        silence(midi, 0);
        gateClosed = false;
        previousGlideEnabled = glideEnabled;
        previousXPositionMode = xModeIndex;
        previousGateMode = gateModeIndex;
        bendRangeSent = false;
        resetGateDetectorState();
    }

    if (!handVisible)
    {
        silence(midi, 0);
        gateClosed = false;
        resetGateDetectorState();
        publishUi(false, false, uiNormalisedX.load(std::memory_order_relaxed), -1, -1);
        return;
    }

    const float normalisedX = juce::jlimit(0.0f, 0.999999f,
        juce::jmap(selectedXmm(snapshot, xMode), trackingMinXmm, trackingMaxXmm, 0.0f, 1.0f));

    const float continuousNote = static_cast<float>(baseNote) + normalisedX * static_cast<float>(totalNotes);
    const int hoveredNote = noteFromPosition(continuousNote, baseNote, totalNotes);

    updateGateState(snapshot, selectedGateMode);

    if (!gateClosed)
    {
        silence(midi, 0);
        publishUi(true, false, normalisedX, hoveredNote, -1);
        return;
    }

    if (!glideEnabled)
    {
        // Small state hysteresis prevents repeated Note Off/On at note boundaries.
        int targetNote = hoveredNote;
        if (discreteLatchedNote >= baseNote && discreteLatchedNote < baseNote + totalNotes)
        {
            constexpr float boundaryHysteresis = 0.08f;
            const float lower = static_cast<float>(discreteLatchedNote) - boundaryHysteresis;
            const float upper = static_cast<float>(discreteLatchedNote + 1) + boundaryHysteresis;
            if (continuousNote >= lower && continuousNote < upper)
                targetNote = discreteLatchedNote;
        }

        if (targetNote != discreteLatchedNote)
        {
            if (soundingNote >= 0)
                sendNoteOff(midi, soundingNote, 0);

            discreteLatchedNote = targetNote;
            soundingNote = targetNote;
            sendPitchBend(midi, 8192, 0);
            sendNoteOn(midi, soundingNote, 0);
        }

        publishUi(true, true, normalisedX, hoveredNote, soundingNote);
        return;
    }

    discreteLatchedNote = -1;

    if (!bendRangeSent)
    {
        sendPitchBendRangeRpn(midi, 0);
        bendRangeSent = true;
    }

    if (soundingNote < 0)
    {
        glideAnchorPosition = continuousNote;
        glideAnchorNote = hoveredNote;
        soundingNote = glideAnchorNote;
        sendPitchBend(midi, 8192, 0);
        sendNoteOn(midi, soundingNote, 0);
    }

    const float semitoneDelta = continuousNote - glideAnchorPosition;
    sendPitchBend(midi, bendFromSemitoneDelta(semitoneDelta), 0);
    publishUi(true, true, normalisedX, hoveredNote, soundingNote);
}

float LeapRibbonAudioProcessor::selectedXmm(const LeapInputManager::Snapshot& snapshot,
    XPositionMode mode) noexcept
{
    switch (mode)
    {
    case XPositionMode::wrist:    return snapshot.wristXmm;
    case XPositionMode::indexTip: return snapshot.indexTipXmm;
    case XPositionMode::palm:
    default:                      return snapshot.palmXmm;
    }
}

bool LeapRibbonAudioProcessor::updateGateState(const LeapInputManager::Snapshot& snapshot,
    GateMode mode) noexcept
{
    // Update velocity only once for each new tracking frame. processBlock may
    // run several times between Leap frames. Reusing the last velocity avoids
    // zero-delta divisions and audio-buffer-size-dependent behaviour.
    if (snapshot.sequence != gateDetectorSequence)
    {
        if (previousGateTimestampUs > 0 && snapshot.frameTimestampUs > previousGateTimestampUs)
        {
            const float deltaSeconds = static_cast<float>(snapshot.frameTimestampUs - previousGateTimestampUs)
                * 0.000001f;

            if (deltaSeconds > 0.0001f && deltaSeconds < 0.100f)
            {
                const float rawVelocity = (snapshot.grabStrength - previousGrabStrength) / deltaSeconds;
                // A small one-pole filter suppresses single-frame skeleton spikes
                // while preserving a fast attack. No look-ahead or frame delay.
                grabVelocityPerSecond += 0.65f * (rawVelocity - grabVelocityPerSecond);
            }
        }

        gateDetectorSequence = snapshot.sequence;
        previousGateTimestampUs = snapshot.frameTimestampUs;
        previousGrabStrength = snapshot.grabStrength;
    }

    switch (mode)
    {
    case GateMode::fist:
        if (!gateClosed && snapshot.grabStrength >= fistOnThreshold)
            gateClosed = true;
        else if (gateClosed && snapshot.grabStrength <= fistOffThreshold)
            gateClosed = false;
        break;

    case GateMode::pinch:
        if (!gateClosed && snapshot.pinchStrength >= pinchOnThreshold)
            gateClosed = true;
        else if (gateClosed && snapshot.pinchStrength <= pinchOffThreshold)
            gateClosed = false;
        break;

    case GateMode::threeFingerPinch:
    {
        const bool allInsideOn = snapshot.thumbIndexDistanceMm <= threeFingerOnDistanceMm
            && snapshot.thumbMiddleDistanceMm <= threeFingerOnDistanceMm
            && snapshot.indexMiddleDistanceMm <= threeFingerOnDistanceMm;

        const bool anyOutsideOff = snapshot.thumbIndexDistanceMm >= threeFingerOffDistanceMm
            || snapshot.thumbMiddleDistanceMm >= threeFingerOffDistanceMm
            || snapshot.indexMiddleDistanceMm >= threeFingerOffDistanceMm;

        if (!gateClosed && allInsideOn)
            gateClosed = true;
        else if (gateClosed && anyOutsideOff)
            gateClosed = false;
        break;
    }

    case GateMode::indexKey:
    {
        const int curledSupportFingers = static_cast<int>(!snapshot.middleExtended)
            + static_cast<int>(!snapshot.ringExtended)
            + static_cast<int>(!snapshot.pinkyExtended);
        const bool supportReady = curledSupportFingers >= indexKeyMinimumCurledSupportFingers;

        if (!gateClosed && supportReady && !snapshot.indexExtended)
            gateClosed = true;
        else if (gateClosed && snapshot.indexExtended)
            gateClosed = false;
        break;
    }

    case GateMode::fastSqueeze:
        if (!gateClosed
            && snapshot.grabStrength >= fastSqueezeMinimumGrab
            && grabVelocityPerSecond >= fastSqueezeOnVelocityPerSecond)
        {
            gateClosed = true;
        }
        else if (gateClosed
            && (snapshot.grabStrength <= fastSqueezeReleaseGrab
                || grabVelocityPerSecond <= fastSqueezeReleaseVelocityPerSecond))
        {
            gateClosed = false;
        }
        break;
    }

    return gateClosed;
}

void LeapRibbonAudioProcessor::resetGateDetectorState() noexcept
{
    gateDetectorSequence = 0;
    previousGateTimestampUs = 0;
    previousGrabStrength = 0.0f;
    grabVelocityPerSecond = 0.0f;
}

void LeapRibbonAudioProcessor::sendNoteOn(juce::MidiBuffer& midi, int note, int sampleOffset)
{
    midi.addEvent(juce::MidiMessage::noteOn(midiChannel, juce::jlimit(0, 127, note), (juce::uint8)110), sampleOffset);
}

void LeapRibbonAudioProcessor::sendNoteOff(juce::MidiBuffer& midi, int note, int sampleOffset)
{
    midi.addEvent(juce::MidiMessage::noteOff(midiChannel, juce::jlimit(0, 127, note)), sampleOffset);
}

void LeapRibbonAudioProcessor::sendPitchBend(juce::MidiBuffer& midi, int value14Bit, int sampleOffset)
{
    midi.addEvent(juce::MidiMessage::pitchWheel(midiChannel, juce::jlimit(0, 16383, value14Bit)), sampleOffset);
}

void LeapRibbonAudioProcessor::sendPitchBendRangeRpn(juce::MidiBuffer& midi, int sampleOffset)
{
    midi.addEvent(juce::MidiMessage::controllerEvent(midiChannel, 101, 0), sampleOffset);
    midi.addEvent(juce::MidiMessage::controllerEvent(midiChannel, 100, 0), sampleOffset);
    midi.addEvent(juce::MidiMessage::controllerEvent(midiChannel, 6, pitchBendRangeSemitones), sampleOffset);
    midi.addEvent(juce::MidiMessage::controllerEvent(midiChannel, 38, 0), sampleOffset);
    midi.addEvent(juce::MidiMessage::controllerEvent(midiChannel, 101, 127), sampleOffset);
    midi.addEvent(juce::MidiMessage::controllerEvent(midiChannel, 100, 127), sampleOffset);
}

void LeapRibbonAudioProcessor::silence(juce::MidiBuffer& midi, int sampleOffset)
{
    if (soundingNote >= 0)
        sendNoteOff(midi, soundingNote, sampleOffset);

    if (soundingNote >= 0 || gateClosed)
        sendPitchBend(midi, 8192, sampleOffset);

    soundingNote = -1;
    discreteLatchedNote = -1;
    glideAnchorNote = -1;
}

bool LeapRibbonAudioProcessor::isSnapshotFresh(const LeapInputManager::Snapshot& snapshot) const noexcept
{
    if (snapshot.frameTimestampUs <= 0)
        return snapshot.handVisible;

    const double now = juce::Time::getMillisecondCounterHiRes() * 0.001;
    if (snapshot.sequence != previousTrackingSequence)
    {
        previousTrackingSequence = snapshot.sequence;
        lastTrackingChangeSeconds = now;
    }

    return snapshot.handVisible && (now - lastTrackingChangeSeconds) <= staleFrameSeconds;
}

int LeapRibbonAudioProcessor::noteFromPosition(float continuousNote, int baseNote, int totalNotes) noexcept
{
    return juce::jlimit(baseNote, juce::jmin(127, baseNote + totalNotes - 1),
        static_cast<int>(std::floor(continuousNote)));
}

int LeapRibbonAudioProcessor::bendFromSemitoneDelta(float semitones) noexcept
{
    const float normalised = juce::jlimit(-1.0f, 1.0f,
        semitones / static_cast<float>(pitchBendRangeSemitones));
    return juce::jlimit(0, 16383, juce::roundToInt(8192.0f + normalised * 8191.0f));
}

void LeapRibbonAudioProcessor::publishUi(bool handVisible, bool closed, float x,
    int hoveredNote, int currentSoundingNote) noexcept
{
    uiNormalisedX.store(x, std::memory_order_relaxed);
    uiHoveredNote.store(hoveredNote, std::memory_order_relaxed);
    uiSoundingNote.store(currentSoundingNote, std::memory_order_relaxed);
    uiGateClosed.store(closed, std::memory_order_relaxed);
    uiHandVisible.store(handVisible, std::memory_order_release);
}

LeapRibbonAudioProcessor::UiState LeapRibbonAudioProcessor::getUiState() const noexcept
{
    UiState state;
    state.handVisible = uiHandVisible.load(std::memory_order_acquire);
    state.gateClosed = uiGateClosed.load(std::memory_order_relaxed);
    state.normalisedX = uiNormalisedX.load(std::memory_order_relaxed);
    state.hoveredNote = uiHoveredNote.load(std::memory_order_relaxed);
    state.soundingNote = uiSoundingNote.load(std::memory_order_relaxed);
    return state;
}

void LeapRibbonAudioProcessor::getStateInformation(juce::MemoryBlock& destination)
{
    if (auto xml = parameters.copyState().createXml())
        copyXmlToBinary(*xml, destination);
}

void LeapRibbonAudioProcessor::setStateInformation(const void* data, int size)
{
    if (auto xml = getXmlFromBinary(data, size))
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LeapRibbonAudioProcessor();
}

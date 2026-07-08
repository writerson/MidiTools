#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
WhiteKeyMapperAudioProcessor::WhiteKeyMapperAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
#if ! JucePlugin_IsMidiEffect
#if ! JucePlugin_IsSynth
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
#endif
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)
#endif
    )
#endif
{
}

WhiteKeyMapperAudioProcessor::~WhiteKeyMapperAudioProcessor()
{
    closeMidiInput();
    closeMidiOutput();
}

//==============================================================================
const juce::String WhiteKeyMapperAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool WhiteKeyMapperAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool WhiteKeyMapperAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool WhiteKeyMapperAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double WhiteKeyMapperAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

//==============================================================================
int WhiteKeyMapperAudioProcessor::getNumPrograms()
{
    return 1;
}

int WhiteKeyMapperAudioProcessor::getCurrentProgram()
{
    return 0;
}

void WhiteKeyMapperAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String WhiteKeyMapperAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void WhiteKeyMapperAudioProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

//==============================================================================
void WhiteKeyMapperAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(sampleRate, samplesPerBlock);
}

void WhiteKeyMapperAudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool WhiteKeyMapperAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused(layouts);
    return true;
#else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

#if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
#endif

    return true;
#endif
}
#endif

//==============================================================================
int WhiteKeyMapperAudioProcessor::mapWhiteKeyToChromatic(int noteNumber, int baseNote)
{
    auto getWhiteIndex = [](int semitone) -> int
        {
            switch (semitone)
            {
            case 0:  return 0; // C
            case 2:  return 1; // D
            case 4:  return 2; // E
            case 5:  return 3; // F
            case 7:  return 4; // G
            case 9:  return 5; // A
            case 11: return 6; // B
            default: return -1; // Black key
            }
        };

    const int inputOctave = noteNumber / 12;
    const int inputSemitone = noteNumber % 12;
    const int inputWhiteIndex = getWhiteIndex(inputSemitone);

    if (inputWhiteIndex < 0)
        return -1;

    const int baseOctave = baseNote / 12;
    const int baseSemitone = baseNote % 12;
    const int baseWhiteIndex = getWhiteIndex(baseSemitone);

    if (baseWhiteIndex < 0)
        return -1;

    const int inputWhiteNumber = inputOctave * 7 + inputWhiteIndex;
    const int baseWhiteNumber = baseOctave * 7 + baseWhiteIndex;

    const int whiteDistanceFromBase = inputWhiteNumber - baseWhiteNumber;

    return baseNote + whiteDistanceFromBase;
}

juce::MidiBuffer WhiteKeyMapperAudioProcessor::processMidiBuffer(const juce::MidiBuffer& inputBuffer)
{
    juce::MidiBuffer processedMidi;

    for (const auto metadata : inputBuffer)
    {
        auto message = metadata.getMessage();
        const auto samplePosition = metadata.samplePosition;

        if (mappingEnabled && message.isNoteOnOrOff())
        {
            const int mappedNote = mapWhiteKeyToChromatic(message.getNoteNumber(), baseNote);

            if (mappedNote < 0)
                continue;

            const int finalNote = juce::jlimit(0, 127, mappedNote + transposeSemitones);
            message.setNoteNumber(finalNote);
        }

        processedMidi.addEvent(message, samplePosition);
    }

    return processedMidi;
}

void WhiteKeyMapperAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    buffer.clear();

    auto processedMidi = processMidiBuffer(midiMessages);
    midiMessages.swapWith(processedMidi);
}

//==============================================================================
// Standalone MIDI input callback
void WhiteKeyMapperAudioProcessor::handleIncomingMidiMessage(juce::MidiInput* source,
    const juce::MidiMessage& message)
{
    juce::ignoreUnused(source);

    juce::MidiBuffer input;
    input.addEvent(message, 0);

    auto processed = processMidiBuffer(input);

    const juce::ScopedLock lock(midiLock);

    if (midiOutput != nullptr)
    {
        for (const auto metadata : processed)
            midiOutput->sendMessageNow(metadata.getMessage());
    }
}

//==============================================================================
bool WhiteKeyMapperAudioProcessor::openMidiInputByName(const juce::String& deviceName)
{
    closeMidiInput();

    if (deviceName == "None" || deviceName.isEmpty())
    {
        selectedMidiInputName = "None";
        return true;
    }

    auto devices = juce::MidiInput::getAvailableDevices();

    for (const auto& device : devices)
    {
        if (device.name == deviceName)
        {
            midiInput = juce::MidiInput::openDevice(device.identifier, this);

            if (midiInput != nullptr)
            {
                selectedMidiInputName = device.name;
                midiInput->start();
                return true;
            }
        }
    }

    selectedMidiInputName = "None";
    return false;
}

bool WhiteKeyMapperAudioProcessor::openMidiOutputByName(const juce::String& deviceName)
{
    closeMidiOutput();

    if (deviceName == "None" || deviceName.isEmpty())
    {
        selectedMidiOutputName = "None";
        return true;
    }

    auto devices = juce::MidiOutput::getAvailableDevices();

    for (const auto& device : devices)
    {
        if (device.name == deviceName)
        {
            midiOutput = juce::MidiOutput::openDevice(device.identifier);

            if (midiOutput != nullptr)
            {
                selectedMidiOutputName = device.name;
                return true;
            }
        }
    }

    selectedMidiOutputName = "None";
    return false;
}

void WhiteKeyMapperAudioProcessor::closeMidiInput()
{
    if (midiInput != nullptr)
    {
        midiInput->stop();
        midiInput.reset();
    }

    selectedMidiInputName = "None";
}

void WhiteKeyMapperAudioProcessor::closeMidiOutput()
{
    midiOutput.reset();
    selectedMidiOutputName = "None";
}

juce::String WhiteKeyMapperAudioProcessor::getSelectedMidiInputName() const
{
    return selectedMidiInputName;
}

juce::String WhiteKeyMapperAudioProcessor::getSelectedMidiOutputName() const
{
    return selectedMidiOutputName;
}

bool WhiteKeyMapperAudioProcessor::isMidiInputOpen() const
{
    return midiInput != nullptr;
}

bool WhiteKeyMapperAudioProcessor::isMidiOutputOpen() const
{
    return midiOutput != nullptr;
}

//==============================================================================
void WhiteKeyMapperAudioProcessor::setMappingEnabled(bool shouldBeEnabled)
{
    mappingEnabled = shouldBeEnabled;
}

bool WhiteKeyMapperAudioProcessor::getMappingEnabled() const
{
    return mappingEnabled;
}

void WhiteKeyMapperAudioProcessor::setBaseNote(int midiNoteNumber)
{
    baseNote = juce::jlimit(0, 127, midiNoteNumber);
}

int WhiteKeyMapperAudioProcessor::getBaseNote() const
{
    return baseNote;
}

void WhiteKeyMapperAudioProcessor::setTransposeSemitones(int semitones)
{
    transposeSemitones = juce::jlimit(-48, 48, semitones);
}

int WhiteKeyMapperAudioProcessor::getTransposeSemitones() const
{
    return transposeSemitones;
}

//==============================================================================
bool WhiteKeyMapperAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* WhiteKeyMapperAudioProcessor::createEditor()
{
    return new WhiteKeyMapperAudioProcessorEditor(*this);
}

//==============================================================================
void WhiteKeyMapperAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = std::make_unique<juce::XmlElement>("WhiteKeyMapperState");

    state->setAttribute("mappingEnabled", mappingEnabled);
    state->setAttribute("baseNote", baseNote);
    state->setAttribute("transposeSemitones", transposeSemitones);
    state->setAttribute("selectedMidiInputName", selectedMidiInputName);
    state->setAttribute("selectedMidiOutputName", selectedMidiOutputName);

    copyXmlToBinary(*state, destData);
}

void WhiteKeyMapperAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    auto state = getXmlFromBinary(data, sizeInBytes);

    if (state == nullptr)
        return;

    if (!state->hasTagName("WhiteKeyMapperState"))
        return;

    mappingEnabled = state->getBoolAttribute("mappingEnabled", true);
    baseNote = state->getIntAttribute("baseNote", 36);
    transposeSemitones = state->getIntAttribute("transposeSemitones", 0);

    selectedMidiInputName = state->getStringAttribute("selectedMidiInputName", "None");
    selectedMidiOutputName = state->getStringAttribute("selectedMidiOutputName", "None");
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new WhiteKeyMapperAudioProcessor();
}
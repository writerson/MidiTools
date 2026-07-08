#pragma once

#include <JuceHeader.h>

//==============================================================================
class WhiteKeyMapperAudioProcessor : public juce::AudioProcessor,
    public juce::MidiInputCallback
{
public:
    //==============================================================================
    WhiteKeyMapperAudioProcessor();
    ~WhiteKeyMapperAudioProcessor() override;

    //==============================================================================
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
#endif

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    //==============================================================================
    void handleIncomingMidiMessage(juce::MidiInput* source,
        const juce::MidiMessage& message) override;

    // Standalone MIDI device control
    bool openMidiInputByName(const juce::String& deviceName);
    bool openMidiOutputByName(const juce::String& deviceName);

    void closeMidiInput();
    void closeMidiOutput();

    juce::String getSelectedMidiInputName() const;
    juce::String getSelectedMidiOutputName() const;

    bool isMidiInputOpen() const;
    bool isMidiOutputOpen() const;

    // Mapper settings
    void setMappingEnabled(bool shouldBeEnabled);
    bool getMappingEnabled() const;

    void setBaseNote(int midiNoteNumber);
    int getBaseNote() const;

    void setTransposeSemitones(int semitones);
    int getTransposeSemitones() const;

private:
    //==============================================================================
    static int mapWhiteKeyToChromatic(int noteNumber, int baseNote);

    juce::MidiBuffer processMidiBuffer(const juce::MidiBuffer& inputBuffer);

    // Standalone MIDI
    juce::CriticalSection midiLock;

    std::unique_ptr<juce::MidiInput> midiInput;
    std::unique_ptr<juce::MidiOutput> midiOutput;

    juce::String selectedMidiInputName = "None";
    juce::String selectedMidiOutputName = "None";

    // Mapper state
    bool mappingEnabled = true;
    int baseNote = 36;              // C2
    int transposeSemitones = 0;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WhiteKeyMapperAudioProcessor)
};
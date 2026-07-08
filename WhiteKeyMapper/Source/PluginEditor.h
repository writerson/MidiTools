#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
class WhiteKeyMapperAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    WhiteKeyMapperAudioProcessorEditor(WhiteKeyMapperAudioProcessor&);
    ~WhiteKeyMapperAudioProcessorEditor() override;

    //==============================================================================
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    //==============================================================================
    void populateMidiDeviceLists();
    void populateBaseNoteList();
    void populateTransposeList();
    void updateStatus();

    //==============================================================================
    juce::Label titleLabel;

    juce::Label inputLabel;
    juce::Label outputLabel;
    juce::Label baseNoteLabel;
    juce::Label transposeLabel;
    juce::Label statusLabel;

    juce::ComboBox midiInputBox;
    juce::ComboBox midiOutputBox;
    juce::ComboBox baseNoteBox;
    juce::ComboBox transposeBox;

    juce::ToggleButton mappingEnabledButton;

    //==============================================================================
    WhiteKeyMapperAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WhiteKeyMapperAudioProcessorEditor)
};
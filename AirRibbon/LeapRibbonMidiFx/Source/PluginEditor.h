#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class LeapRibbonAudioProcessorEditor final : public juce::AudioProcessorEditor,
    private juce::Timer
{
public:
    explicit LeapRibbonAudioProcessorEditor(LeapRibbonAudioProcessor&);
    ~LeapRibbonAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void configureControls();
    void rebuildBaseNoteItems();

    [[nodiscard]] juce::Rectangle<float> keyboardBounds() const noexcept;
    [[nodiscard]] static juce::String midiNoteName(int midiNote);
    [[nodiscard]] static bool isBlackKey(int midiNote) noexcept;

    LeapRibbonAudioProcessor& processor;

    juce::ComboBox baseNoteBox;
    juce::ComboBox octaveBox;
    juce::ToggleButton glideButton{ "GLIDE" };
    juce::ComboBox xPositionBox;
    juce::ComboBox gateModeBox;
    juce::Label statusLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> baseNoteAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> octaveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> glideAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> xPositionAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> gateModeAttachment;

    LeapRibbonAudioProcessor::UiState uiState;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LeapRibbonAudioProcessorEditor)
};

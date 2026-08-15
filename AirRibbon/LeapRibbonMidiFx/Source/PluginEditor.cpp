#include "PluginEditor.h"

namespace
{
    constexpr int toolbarHeight = 52;
    constexpr int editorWidth = 1440;
    constexpr int editorHeight = 460;
    constexpr auto baseNoteParameter = "baseNote";
    constexpr auto octaveParameter = "octaves";
    constexpr auto glideParameter = "glide";
    constexpr auto xPositionParameter = "xPosition";
    constexpr auto gateModeParameter = "gateMode";
}

LeapRibbonAudioProcessorEditor::LeapRibbonAudioProcessorEditor(LeapRibbonAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setResizable(true, true);
    setResizeLimits(840, 280, 2560, 1200);
    setSize(editorWidth, editorHeight);

    configureControls();

    auto& parameters = processor.getParameters();
    baseNoteAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        parameters, baseNoteParameter, baseNoteBox);
    octaveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        parameters, octaveParameter, octaveBox);
    glideAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        parameters, glideParameter, glideButton);
    xPositionAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        parameters, xPositionParameter, xPositionBox);
    gateModeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        parameters, gateModeParameter, gateModeBox);

    startTimerHz(60);
}

void LeapRibbonAudioProcessorEditor::configureControls()
{
    rebuildBaseNoteItems();
    addAndMakeVisible(baseNoteBox);

    for (int octave = 1; octave <= 4; ++octave)
        octaveBox.addItem(juce::String(octave) + (octave == 1 ? " OCTAVE" : " OCTAVES"), octave);
    addAndMakeVisible(octaveBox);

    glideButton.setClickingTogglesState(true);
    addAndMakeVisible(glideButton);

    xPositionBox.addItem("PALM", 1);
    xPositionBox.addItem("WRIST", 2);
    xPositionBox.addItem("INDEX TIP", 3);
    addAndMakeVisible(xPositionBox);

    gateModeBox.addItem("FIST", 1);
    gateModeBox.addItem("PINCH", 2);
    gateModeBox.addItem("3-FINGER PINCH", 3);
    gateModeBox.addItem("INDEX KEY", 4);
    gateModeBox.addItem("FAST SQUEEZE", 5);
    addAndMakeVisible(gateModeBox);

    statusLabel.setJustificationType(juce::Justification::centredRight);
    statusLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.78f));
    addAndMakeVisible(statusLabel);
}

void LeapRibbonAudioProcessorEditor::rebuildBaseNoteItems()
{
    baseNoteBox.clear(juce::dontSendNotification);
    for (int note = 0; note <= 127; ++note)
        baseNoteBox.addItem(midiNoteName(note), note + 1);
}

void LeapRibbonAudioProcessorEditor::resized()
{
    auto top = getLocalBounds().removeFromTop(toolbarHeight).reduced(8, 7);

    baseNoteBox.setBounds(top.removeFromLeft(112));
    top.removeFromLeft(7);
    octaveBox.setBounds(top.removeFromLeft(124));
    top.removeFromLeft(7);
    glideButton.setBounds(top.removeFromLeft(78));
    top.removeFromLeft(7);
    xPositionBox.setBounds(top.removeFromLeft(126));
    top.removeFromLeft(7);
    gateModeBox.setBounds(top.removeFromLeft(184));
    top.removeFromLeft(7);
    statusLabel.setBounds(top);
}

juce::Rectangle<float> LeapRibbonAudioProcessorEditor::keyboardBounds() const noexcept
{
    return getLocalBounds().withTrimmedTop(toolbarHeight).toFloat();
}

void LeapRibbonAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff111318));

    const auto keys = keyboardBounds();
    const int baseNote = juce::roundToInt(processor.getParameters().getRawParameterValue(baseNoteParameter)->load());
    const int octaves = juce::roundToInt(processor.getParameters().getRawParameterValue(octaveParameter)->load());
    const int noteCount = octaves * 12;
    const float keyWidth = keys.getWidth() / static_cast<float>(noteCount);

    for (int index = 0; index < noteCount; ++index)
    {
        const int note = baseNote + index;
        const auto key = juce::Rectangle<float>(keys.getX() + keyWidth * static_cast<float>(index),
            keys.getY(), keyWidth, keys.getHeight());

        juce::Colour fill = isBlackKey(note) ? juce::Colour(0xff252a32) : juce::Colour(0xfff4f5f7);

        if (uiState.handVisible && note == uiState.hoveredNote)
            fill = uiState.gateClosed ? juce::Colour(0xff1677ff)
            : fill.interpolatedWith(juce::Colour(0xff67b7ff), 0.48f);

        g.setColour(fill);
        g.fillRect(key.reduced(1.0f, 0.0f));

        g.setColour(isBlackKey(note) ? juce::Colours::white.withAlpha(0.22f)
            : juce::Colours::black.withAlpha(0.20f));
        g.drawRect(key, 1.0f);

        if (keyWidth >= 34.0f)
        {
            g.setColour(isBlackKey(note) ? juce::Colours::white.withAlpha(0.72f)
                : juce::Colours::black.withAlpha(0.62f));
            g.setFont(juce::FontOptions(juce::jlimit(10.0f, 18.0f, keyWidth * 0.28f)));
            g.drawFittedText(midiNoteName(note), key.toNearestInt().reduced(3).removeFromBottom(28),
                juce::Justification::centred, 1);
        }
    }

    if (uiState.handVisible)
    {
        const float x = keys.getX() + juce::jlimit(0.0f, 1.0f, uiState.normalisedX) * keys.getWidth();
        const float radius = juce::jlimit(8.0f, 17.0f, keys.getHeight() * 0.045f);
        const float y = keys.getCentreY();

        g.setColour(juce::Colours::black.withAlpha(0.30f));
        g.fillEllipse(x - radius - 3.0f, y - radius + 4.0f, radius * 2.0f + 6.0f, radius * 2.0f + 6.0f);

        g.setColour(uiState.gateClosed ? juce::Colour(0xff005bd8) : juce::Colour(0xffffb000));
        g.fillEllipse(x - radius, y - radius, radius * 2.0f, radius * 2.0f);

        g.setColour(juce::Colours::white.withAlpha(0.92f));
        g.drawEllipse(x - radius, y - radius, radius * 2.0f, radius * 2.0f, 2.0f);
    }

    g.setColour(juce::Colours::white.withAlpha(0.12f));
    g.drawHorizontalLine(toolbarHeight, 0.0f, static_cast<float>(getWidth()));
}

void LeapRibbonAudioProcessorEditor::timerCallback()
{
    uiState = processor.getUiState();

    if (!uiState.handVisible)
        statusLabel.setText("NO HAND", juce::dontSendNotification);
    else if (uiState.gateClosed)
        statusLabel.setText("PLAYING  " + midiNoteName(uiState.hoveredNote), juce::dontSendNotification);
    else
        statusLabel.setText("READY  " + midiNoteName(uiState.hoveredNote), juce::dontSendNotification);

    repaint();
}

juce::String LeapRibbonAudioProcessorEditor::midiNoteName(int midiNote)
{
    if (midiNote < 0 || midiNote > 127)
        return "-";

    static constexpr const char* names[] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    const int octave = midiNote / 12 - 1;
    return juce::String(names[midiNote % 12]) + juce::String(octave);
}

bool LeapRibbonAudioProcessorEditor::isBlackKey(int midiNote) noexcept
{
    switch ((midiNote % 12 + 12) % 12)
    {
    case 1: case 3: case 6: case 8: case 10: return true;
    default: return false;
    }
}

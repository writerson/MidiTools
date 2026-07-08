#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
WhiteKeyMapperAudioProcessorEditor::WhiteKeyMapperAudioProcessorEditor(WhiteKeyMapperAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    titleLabel.setText("Whitekey ReMapper for Chromatic Scale", juce::dontSendNotification);
    titleLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(titleLabel);

    inputLabel.setText("MIDI Input:", juce::dontSendNotification);
    addAndMakeVisible(inputLabel);
    addAndMakeVisible(midiInputBox);

    outputLabel.setText("MIDI Output:", juce::dontSendNotification);
    addAndMakeVisible(outputLabel);
    addAndMakeVisible(midiOutputBox);

    mappingEnabledButton.setButtonText("Mapping Enabled");
    mappingEnabledButton.setToggleState(audioProcessor.getMappingEnabled(), juce::dontSendNotification);
    mappingEnabledButton.onClick = [this]
        {
            audioProcessor.setMappingEnabled(mappingEnabledButton.getToggleState());
            updateStatus();
        };
    addAndMakeVisible(mappingEnabledButton);

    baseNoteLabel.setText("Base Note:", juce::dontSendNotification);
    addAndMakeVisible(baseNoteLabel);
    addAndMakeVisible(baseNoteBox);

    transposeLabel.setText("Transpose:", juce::dontSendNotification);
    addAndMakeVisible(transposeLabel);
    addAndMakeVisible(transposeBox);

    statusLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(statusLabel);

    populateMidiDeviceLists();
    populateBaseNoteList();
    populateTransposeList();

    midiInputBox.onChange = [this]()
        {
            if (midiInputBox.getSelectedId() == 1)
                audioProcessor.closeMidiInput();
            else
                audioProcessor.openMidiInputByName(midiInputBox.getText());

            updateStatus();
        };

    midiOutputBox.onChange = [this]()
        {
            if (midiOutputBox.getSelectedId() == 1)
                audioProcessor.closeMidiOutput();
            else
                audioProcessor.openMidiOutputByName(midiOutputBox.getText());

            updateStatus();
        };

    baseNoteBox.onChange = [this]
        {
            const int note = baseNoteBox.getSelectedId() - 1;
            audioProcessor.setBaseNote(note);
            updateStatus();
        };

    transposeBox.onChange = [this]
        {
            const int transpose = transposeBox.getSelectedId() - 49;
            audioProcessor.setTransposeSemitones(transpose);
            updateStatus();
        };

    updateStatus();

    setSize(460, 280);
}

WhiteKeyMapperAudioProcessorEditor::~WhiteKeyMapperAudioProcessorEditor()
{
}

//==============================================================================
void WhiteKeyMapperAudioProcessorEditor::populateMidiDeviceLists()
{
    midiInputBox.clear(juce::dontSendNotification);
    midiOutputBox.clear(juce::dontSendNotification);

    midiInputBox.addItem("Select MIDI Input...", 1);
    midiOutputBox.addItem("Select MIDI Output...", 1);

    int itemId = 2;

    for (const auto& input : juce::MidiInput::getAvailableDevices())
        midiInputBox.addItem(input.name, itemId++);

    itemId = 2;

    for (const auto& output : juce::MidiOutput::getAvailableDevices())
        midiOutputBox.addItem(output.name, itemId++);

    if (audioProcessor.getSelectedMidiInputName() == "None")
        midiInputBox.setSelectedId(1, juce::dontSendNotification);
    else
        midiInputBox.setText(audioProcessor.getSelectedMidiInputName(),
            juce::dontSendNotification);

    if (audioProcessor.getSelectedMidiOutputName() == "None")
        midiOutputBox.setSelectedId(1, juce::dontSendNotification);
    else
        midiOutputBox.setText(audioProcessor.getSelectedMidiOutputName(),
            juce::dontSendNotification);
}

void WhiteKeyMapperAudioProcessorEditor::populateBaseNoteList()
{
    baseNoteBox.clear(juce::dontSendNotification);

    static const char* noteNames[12] =
    {
        "C", "C#", "D", "D#", "E", "F",
        "F#", "G", "G#", "A", "A#", "B"
    };

    for (int note = 0; note <= 127; ++note)
    {
        const int octave = (note / 12) - 1;
        const juce::String name = juce::String(noteNames[note % 12]) + juce::String(octave);
        baseNoteBox.addItem(name, note + 1);
    }

    baseNoteBox.setSelectedId(audioProcessor.getBaseNote() + 1, juce::dontSendNotification);
}

void WhiteKeyMapperAudioProcessorEditor::populateTransposeList()
{
    transposeBox.clear(juce::dontSendNotification);

    for (int semitone = -48; semitone <= 48; ++semitone)
    {
        juce::String label;

        if (semitone > 0)
            label = "+" + juce::String(semitone);
        else
            label = juce::String(semitone);

        transposeBox.addItem(label, semitone + 49);
    }

    transposeBox.setSelectedId(audioProcessor.getTransposeSemitones() + 49, juce::dontSendNotification);
}

//==============================================================================
void WhiteKeyMapperAudioProcessorEditor::updateStatus()
{
    juce::String inputState = audioProcessor.isMidiInputOpen() ? "Connected" : "Not Connected";
    juce::String outputState = audioProcessor.isMidiOutputOpen() ? "Connected" : "Not Connected";

    if (audioProcessor.getSelectedMidiInputName() == "None")
        inputState = "None";

    if (audioProcessor.getSelectedMidiOutputName() == "None")
        outputState = "None";

    statusLabel.setText(
        "Input: " + audioProcessor.getSelectedMidiInputName()
        + " (" + inputState + ")"
        + " | Output: "
        + audioProcessor.getSelectedMidiOutputName()
        + " (" + outputState + ")",
        juce::dontSendNotification);
}

//==============================================================================
void WhiteKeyMapperAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(15.0f));
}

void WhiteKeyMapperAudioProcessorEditor::resized()
{
    titleLabel.setBounds(20, 18, getWidth() - 40, 30);

    inputLabel.setBounds(20, 65, 110, 24);
    midiInputBox.setBounds(140, 65, 280, 24);

    outputLabel.setBounds(20, 100, 110, 24);
    midiOutputBox.setBounds(140, 100, 280, 24);

    mappingEnabledButton.setBounds(140, 135, 220, 24);

    baseNoteLabel.setBounds(20, 170, 110, 24);
    baseNoteBox.setBounds(140, 170, 120, 24);

    transposeLabel.setBounds(20, 205, 110, 24);
    transposeBox.setBounds(140, 205, 120, 24);

    statusLabel.setBounds(20, 240, getWidth() - 40, 24);
}
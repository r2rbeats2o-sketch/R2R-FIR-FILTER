#include "PluginEditor.h"

R2RFIRFilterAudioProcessorEditor::R2RFIRFilterAudioProcessorEditor(R2RFIRFilterAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(680, 430);
    titleLabel.setText("R2R FIR FILTER", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(juce::FontOptions(29.0f, juce::Font::bold)));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xffff3038));
    addAndMakeVisible(titleLabel);
    subtitleLabel.setText("FINITE IMPULSE RESPONSE  /  STEREO PROCESSOR", juce::dontSendNotification);
    subtitleLabel.setFont(juce::Font(juce::FontOptions(11.0f)));
    subtitleLabel.setColour(juce::Label::textColourId, juce::Colours::silver);
    addAndMakeVisible(subtitleLabel);

    typeBox.addItem("LOW PASS", 1);
    typeBox.addItem("HIGH PASS", 2);
    typeBox.addItem("BAND PASS", 3);
    qualityBox.addItem("ECO 129", 1);
    qualityBox.addItem("NORMAL 257", 2);
    qualityBox.addItem("HIGH 513", 3);
    for (auto* box : { &typeBox, &qualityBox })
    {
        box->setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff202027));
        box->setColour(juce::ComboBox::textColourId, juce::Colours::white);
        box->setColour(juce::ComboBox::outlineColourId, juce::Colour(0xffe52d36));
        addAndMakeVisible(*box);
    }
    styleSlider(lowSlider, "LOW CUT");
    styleSlider(highSlider, "HIGH CUT");
    styleSlider(mixSlider, "WET / DRY");
    styleSlider(gainSlider, "OUTPUT dB");

    auto& state = audioProcessor.parameters;
    typeAttachment = std::make_unique<ComboAttachment>(state, "TYPE", typeBox);
    qualityAttachment = std::make_unique<ComboAttachment>(state, "QUALITY", qualityBox);
    lowAttachment = std::make_unique<SliderAttachment>(state, "LOW", lowSlider);
    highAttachment = std::make_unique<SliderAttachment>(state, "HIGH", highSlider);
    mixAttachment = std::make_unique<SliderAttachment>(state, "MIX", mixSlider);
    gainAttachment = std::make_unique<SliderAttachment>(state, "GAIN", gainSlider);
}

void R2RFIRFilterAudioProcessorEditor::styleSlider(juce::Slider& s, const juce::String& name)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 90, 22);
    s.setName(name);
    s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff3038));
    s.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff45454d));
    s.setColour(juce::Slider::thumbColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff202027));
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff45454d));
    addAndMakeVisible(s);
}

void R2RFIRFilterAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff101014));
    g.setColour(juce::Colour(0xffe52d36));
    g.fillRoundedRectangle(22.0f, 93.0f, 636.0f, 2.0f, 1.0f);
    g.setColour(juce::Colour(0xff1b1b22));
    g.fillRoundedRectangle(22.0f, 115.0f, 636.0f, 285.0f, 12.0f);
    g.setColour(juce::Colour(0xffe52d36));
    g.drawRoundedRectangle(22.0f, 115.0f, 636.0f, 285.0f, 12.0f, 1.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    g.drawText("FILTER MODE", 36, 130, 150, 20, juce::Justification::left);
    g.drawText("FIR QUALITY", 490, 130, 150, 20, juce::Justification::left);
    g.setColour(juce::Colours::grey);
    g.setFont(juce::Font(juce::FontOptions(10.0f)));
    g.drawText("R2R AUDIO ENGINE  •  LINEAR-PHASE FIR", 25, 408, 630, 16, juce::Justification::centred);
}

void R2RFIRFilterAudioProcessorEditor::resized()
{
    titleLabel.setBounds(25, 17, 420, 45);
    subtitleLabel.setBounds(28, 61, 420, 22);
    typeBox.setBounds(36, 153, 210, 32);
    qualityBox.setBounds(490, 153, 150, 32);
    lowSlider.setBounds(36, 205, 145, 165);
    highSlider.setBounds(190, 205, 145, 165);
    mixSlider.setBounds(344, 205, 145, 165);
    gainSlider.setBounds(498, 205, 145, 165);
}

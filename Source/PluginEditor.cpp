#include "PluginEditor.h"

namespace
{
const juce::Colour bgTop (0xff24242c);
const juce::Colour bgBottom (0xff09090d);
const juce::Colour panelTop (0xff303039);
const juce::Colour panelBottom (0xff15151c);
const juce::Colour accent (0xffff3038);
}

R2RFIRFilterAudioProcessorEditor::R2RFIRFilterAudioProcessorEditor(R2RFIRFilterAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(860, 570);
    setResizable(true, true);
    setResizeLimits(760, 520, 1100, 720);

    titleLabel.setText("R2R FIR FILTER", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(juce::FontOptions(30.0f, juce::Font::bold)));
    titleLabel.setColour(juce::Label::textColourId, accent);
    addAndMakeVisible(titleLabel);

    subtitleLabel.setText("PROFESSIONAL LINEAR-PHASE FIR PROCESSOR   /   STEREO AUDIO ENGINE", juce::dontSendNotification);
    subtitleLabel.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    subtitleLabel.setColour(juce::Label::textColourId, juce::Colour(0xffb8b8c2));
    addAndMakeVisible(subtitleLabel);

    typeBox.addItem("LOW-PASS", 1);
    typeBox.addItem("HIGH-PASS", 2);
    typeBox.addItem("BAND-PASS", 3);
    qualityBox.addItem("ECO  /  129 TAPS", 1);
    qualityBox.addItem("NORMAL  /  257 TAPS", 2);
    qualityBox.addItem("HIGH  /  513 TAPS", 3);

    for (auto* box : { &typeBox, &qualityBox })
    {
        box->setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff17171e));
        box->setColour(juce::ComboBox::textColourId, juce::Colours::white);
        box->setColour(juce::ComboBox::outlineColourId, accent);
        box->setColour(juce::ComboBox::arrowColourId, accent);
        addAndMakeVisible(*box);
    }

    styleSlider(inputGainSlider, inputGainLabel, "INPUT GAIN", " dB");
    styleSlider(lowSlider, lowLabel, "LOW CUTOFF", " Hz");
    styleSlider(highSlider, highLabel, "HIGH CUTOFF", " Hz");
    styleSlider(mixSlider, mixLabel, "WET / DRY MIX", " %");
    styleSlider(outputGainSlider, outputGainLabel, "OUTPUT GAIN", " dB");

    auto& state = audioProcessor.parameters;
    typeAttachment = std::make_unique<ComboAttachment>(state, "TYPE", typeBox);
    qualityAttachment = std::make_unique<ComboAttachment>(state, "QUALITY", qualityBox);
    inputGainAttachment = std::make_unique<SliderAttachment>(state, "INGAIN", inputGainSlider);
    lowAttachment = std::make_unique<SliderAttachment>(state, "LOW", lowSlider);
    highAttachment = std::make_unique<SliderAttachment>(state, "HIGH", highSlider);
    mixAttachment = std::make_unique<SliderAttachment>(state, "MIX", mixSlider);
    outputGainAttachment = std::make_unique<SliderAttachment>(state, "GAIN", outputGainSlider);
}

void R2RFIRFilterAudioProcessorEditor::styleSlider(juce::Slider& s, juce::Label& label,
                                                    const juce::String& name, const juce::String& suffix)
{
    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    label.setColour(juce::Label::textColourId, juce::Colour(0xffeeeeF4));
    addAndMakeVisible(label);

    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 88, 23);
    s.setTextValueSuffix(suffix);
    s.setName(name);
    s.setColour(juce::Slider::rotarySliderFillColourId, accent);
    s.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff555560));
    s.setColour(juce::Slider::thumbColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff101016));
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff555560));
    addAndMakeVisible(s);
}

void R2RFIRFilterAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto area = getLocalBounds().toFloat();
    g.setGradientFill(juce::ColourGradient(bgTop, 0.0f, 0.0f, bgBottom, 0.0f, getHeight(), false));
    g.fillAll();

    // Raised header plate and accent rail.
    auto header = juce::Rectangle<float>(18.0f, 14.0f, getWidth() - 36.0f, 88.0f);
    g.setColour(juce::Colour(0x90000000));
    g.fillRoundedRectangle(header.translated(0.0f, 5.0f), 15.0f);
    g.setGradientFill(juce::ColourGradient(panelTop, header.getX(), header.getY(),
                                           panelBottom, header.getRight(), header.getBottom(), false));
    g.fillRoundedRectangle(header, 15.0f);
    g.setColour(juce::Colour(0xff555560));
    g.drawRoundedRectangle(header, 15.0f, 1.0f);
    g.setColour(accent);
    g.fillRoundedRectangle(30.0f, 91.0f, getWidth() - 60.0f, 3.0f, 1.5f);

    // Main control deck.
    auto deck = juce::Rectangle<float>(18.0f, 120.0f, getWidth() - 36.0f, getHeight() - 164.0f);
    g.setColour(juce::Colour(0x99000000));
    g.fillRoundedRectangle(deck.translated(0.0f, 7.0f), 18.0f);
    g.setGradientFill(juce::ColourGradient(panelTop, deck.getX(), deck.getY(),
                                           panelBottom, deck.getRight(), deck.getBottom(), false));
    g.fillRoundedRectangle(deck, 18.0f);
    g.setColour(juce::Colour(0xff62626d));
    g.drawRoundedRectangle(deck, 18.0f, 1.2f);

    g.setColour(accent.withAlpha(0.85f));
    g.fillRoundedRectangle(32.0f, 134.0f, 4.0f, 30.0f, 2.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    g.drawText("FILTER ENGINE", 45, 136, 170, 24, juce::Justification::centredLeft);
    g.drawText("FIR RESOLUTION", getWidth() - 230, 136, 180, 24, juce::Justification::centredRight);

    // Recessed frequency-response display styling.
    auto display = juce::Rectangle<float>(35.0f, 184.0f, getWidth() - 70.0f, 52.0f);
    g.setColour(juce::Colour(0xff09090d));
    g.fillRoundedRectangle(display, 8.0f);
    g.setColour(juce::Colour(0xff34343d));
    g.drawRoundedRectangle(display, 8.0f, 1.0f);
    for (int i = 1; i < 8; ++i)
    {
        const float x = display.getX() + display.getWidth() * i / 8.0f;
        g.setColour(juce::Colour(0xff282830));
        g.drawVerticalLine(juce::roundToInt(x), display.getY() + 5.0f, display.getBottom() - 5.0f);
    }
    for (int i = 1; i < 3; ++i)
    {
        const float y = display.getY() + display.getHeight() * i / 3.0f;
        g.drawHorizontalLine(juce::roundToInt(y), display.getX() + 5.0f, display.getRight() - 5.0f);
    }
    juce::Path curve;
    curve.startNewSubPath(display.getX() + 8.0f, display.getCentreY() + 13.0f);
    curve.cubicTo(display.getX() + display.getWidth() * 0.28f, display.getBottom() - 4.0f,
                  display.getX() + display.getWidth() * 0.36f, display.getY() + 3.0f,
                  display.getX() + display.getWidth() * 0.53f, display.getCentreY());
    curve.cubicTo(display.getX() + display.getWidth() * 0.70f, display.getY() + 4.0f,
                  display.getX() + display.getWidth() * 0.82f, display.getBottom() - 5.0f,
                  display.getRight() - 8.0f, display.getCentreY() + 13.0f);
    g.setColour(accent.withAlpha(0.9f));
    g.strokePath(curve, juce::PathStrokeType(2.0f));

    g.setColour(juce::Colour(0xff9999a4));
    g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
    g.drawText("R2R AUDIO  •  LINEAR PHASE  •  STEREO", 20, getHeight() - 29,
               getWidth() - 40, 16, juce::Justification::centred);
}

void R2RFIRFilterAudioProcessorEditor::resized()
{
    const int w = getWidth();
    titleLabel.setBounds(34, 22, 430, 42);
    subtitleLabel.setBounds(37, 64, w - 74, 20);

    typeBox.setBounds(45, 157, 210, 27);
    qualityBox.setBounds(w - 245, 157, 200, 27);

    const int left = 34;
    const int gap = 8;
    const int columnWidth = (w - 2 * left - 4 * gap) / 5;
    juce::Slider* sliders[] = { &inputGainSlider, &lowSlider, &highSlider, &mixSlider, &outputGainSlider };
    juce::Label* labels[] = { &inputGainLabel, &lowLabel, &highLabel, &mixLabel, &outputGainLabel };

    for (int i = 0; i < 5; ++i)
    {
        const int x = left + i * (columnWidth + gap);
        labels[i]->setBounds(x, 258, columnWidth, 24);
        sliders[i]->setBounds(x, 282, columnWidth, juce::jmax(150, getHeight() - 365));
    }
}

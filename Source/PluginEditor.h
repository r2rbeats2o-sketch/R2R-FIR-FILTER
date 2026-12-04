#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class R2RFIRFilterAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit R2RFIRFilterAudioProcessorEditor(R2RFIRFilterAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    R2RFIRFilterAudioProcessor& audioProcessor;
    juce::ComboBox typeBox, qualityBox;
    juce::Slider inputGainSlider, lowSlider, highSlider, mixSlider, outputGainSlider;
    juce::Label titleLabel, subtitleLabel;
    juce::Label inputGainLabel, lowLabel, highLabel, mixLabel, outputGainLabel;
    std::unique_ptr<ComboAttachment> typeAttachment, qualityAttachment;
    std::unique_ptr<SliderAttachment> inputGainAttachment, lowAttachment, highAttachment, mixAttachment, outputGainAttachment;

    void styleSlider(juce::Slider&, juce::Label&, const juce::String&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(R2RFIRFilterAudioProcessorEditor)
};

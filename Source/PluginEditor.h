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
    juce::Slider lowSlider, highSlider, mixSlider, gainSlider;
    juce::Label titleLabel, subtitleLabel;
    std::unique_ptr<ComboAttachment> typeAttachment, qualityAttachment;
    std::unique_ptr<SliderAttachment> lowAttachment, highAttachment, mixAttachment, gainAttachment;
    void styleSlider(juce::Slider&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(R2RFIRFilterAudioProcessorEditor)
};

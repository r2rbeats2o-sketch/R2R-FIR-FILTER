#pragma once
#include <JuceHeader.h>
#include <array>
#include <vector>

class R2RFIRFilterAudioProcessor final : public juce::AudioProcessor
{
public:
    R2RFIRFilterAudioProcessor();
    ~R2RFIRFilterAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "R2R FIR FILTER"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    void rebuildCoefficients();
    float processSample(int channel, float input) noexcept;

    double currentSampleRate = 44100.0;
    std::vector<float> coefficients;
    std::array<std::vector<float>, 2> delayLines;
    std::array<size_t, 2> writePositions { 0, 0 };
    int activeTaps = 257;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(R2RFIRFilterAudioProcessor)
};

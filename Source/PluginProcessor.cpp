#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace
{
constexpr float pi = juce::MathConstants<float>::pi;
}

R2RFIRFilterAudioProcessor::R2RFIRFilterAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout R2RFIRFilterAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    p.push_back(std::make_unique<AudioParameterChoice>("TYPE", "Filter Type",
        StringArray { "Low Pass", "High Pass", "Band Pass" }, 0));
    p.push_back(std::make_unique<AudioParameterFloat>("INGAIN", "Input Gain",
        NormalisableRange<float>(-18.0f, 18.0f, 0.01f), 0.0f, "dB"));
    p.push_back(std::make_unique<AudioParameterFloat>("LOW", "Low Cut",
        NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.25f), 1200.0f, "Hz"));
    p.push_back(std::make_unique<AudioParameterFloat>("HIGH", "High Cut",
        NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.25f), 8000.0f, "Hz"));
    p.push_back(std::make_unique<AudioParameterChoice>("QUALITY", "FIR Quality",
        StringArray { "Eco 129", "Normal 257", "High 513" }, 1));
    p.push_back(std::make_unique<AudioParameterFloat>("MIX", "Wet",
        NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f, "%"));
    p.push_back(std::make_unique<AudioParameterFloat>("GAIN", "Output",
        NormalisableRange<float>(-18.0f, 18.0f, 0.01f), 0.0f, "dB"));
    return { p.begin(), p.end() };
}

void R2RFIRFilterAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;
    rebuildCoefficients();
    for (auto& line : delayLines)
        line.assign(static_cast<size_t>(activeTaps), 0.0f);
    writePositions = { 0, 0 };
    setLatencySamples((activeTaps - 1) / 2);
}

void R2RFIRFilterAudioProcessor::releaseResources()
{
    for (auto& line : delayLines) line.clear();
}

bool R2RFIRFilterAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    return in == out && (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo());
}

void R2RFIRFilterAudioProcessor::rebuildCoefficients()
{
    const int quality = juce::roundToInt(parameters.getRawParameterValue("QUALITY")->load());
    const int taps = quality == 0 ? 129 : (quality == 2 ? 513 : 257);
    activeTaps = taps;
    coefficients.assign(static_cast<size_t>(taps), 0.0f);

    const int type = juce::roundToInt(parameters.getRawParameterValue("TYPE")->load());
    const float low = juce::jlimit(20.0f, static_cast<float>(currentSampleRate * 0.48),
                                  parameters.getRawParameterValue("LOW")->load());
    const float high = juce::jlimit(20.0f, static_cast<float>(currentSampleRate * 0.48),
                                   parameters.getRawParameterValue("HIGH")->load());
    const float nyquist = static_cast<float>(currentSampleRate * 0.5);
    const float fcLow = low / nyquist;
    const float fcHigh = high / nyquist;
    const int mid = (taps - 1) / 2;

    auto lowPass = [mid](int n, float fc)
    {
        const int k = n - mid;
        if (k == 0) return fc;
        return std::sin(pi * fc * static_cast<float>(k)) / (pi * static_cast<float>(k));
    };

    for (int n = 0; n < taps; ++n)
    {
        const float window = 0.42f - 0.5f * std::cos(2.0f * pi * n / (taps - 1))
                                   + 0.08f * std::cos(4.0f * pi * n / (taps - 1));
        float value = 0.0f;
        if (type == 0)
            value = lowPass(n, fcHigh);
        else if (type == 1)
            value = (n == mid ? 1.0f : 0.0f) - lowPass(n, fcLow);
        else
        {
            const float lo = juce::jmin(fcLow, fcHigh);
            const float hi = juce::jmax(fcLow, fcHigh);
            value = lowPass(n, hi) - lowPass(n, lo);
        }
        coefficients[static_cast<size_t>(n)] = value * window;
    }

    // Normalize pass-band gain to approximately unity.
    float sum = 0.0f;
    for (float c : coefficients) sum += c;
    if (type == 0 && std::abs(sum) > 1.0e-6f)
        for (auto& c : coefficients) c /= sum;
    else if (type == 1)
    {
        const float center = coefficients[static_cast<size_t>(mid)];
        juce::ignoreUnused(center);
        // Spectral inversion gives a unity high-frequency response.
        const float responseNyquist = 0.0f;
        juce::ignoreUnused(responseNyquist);
    }

    for (auto& line : delayLines)
        if (!line.empty()) line.assign(static_cast<size_t>(activeTaps), 0.0f);
    writePositions = { 0, 0 };
    setLatencySamples((activeTaps - 1) / 2);
}

float R2RFIRFilterAudioProcessor::processSample(int channel, float input) noexcept
{
    auto& line = delayLines[static_cast<size_t>(channel)];
    if (line.empty() || coefficients.empty()) return input;
    auto& pos = writePositions[static_cast<size_t>(channel)];
    line[pos] = input;
    float output = 0.0f;
    size_t read = pos;
    for (size_t i = 0; i < coefficients.size(); ++i)
    {
        output += coefficients[i] * line[read];
        read = (read == 0 ? line.size() - 1 : read - 1);
    }
    pos = (pos + 1) % line.size();
    return output;
}

void R2RFIRFilterAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int wantedQuality = juce::roundToInt(parameters.getRawParameterValue("QUALITY")->load());
    const int wantedTaps = wantedQuality == 0 ? 129 : (wantedQuality == 2 ? 513 : 257);
    static int previousTaps = 0;
    static int previousType = -1;
    static int previousLow = -1;
    static int previousHigh = -1;
    const int type = juce::roundToInt(parameters.getRawParameterValue("TYPE")->load());
    const int low = juce::roundToInt(parameters.getRawParameterValue("LOW")->load());
    const int high = juce::roundToInt(parameters.getRawParameterValue("HIGH")->load());
    if (wantedTaps != previousTaps || type != previousType || low != previousLow || high != previousHigh)
    {
        rebuildCoefficients();
        previousTaps = wantedTaps; previousType = type; previousLow = low; previousHigh = high;
    }

    const float wet = parameters.getRawParameterValue("MIX")->load() * 0.01f;
    const float inputGain = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("INGAIN")->load());
    const float outputGain = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("GAIN")->load());
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        auto* data = buffer.getWritePointer(ch);
        const int stateChannel = juce::jmin(ch, 1);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const float dry = data[i] * inputGain;
            const float filtered = processSample(stateChannel, dry);
            data[i] = ((dry * (1.0f - wet)) + (filtered * wet)) * outputGain;
        }
    }
}

void R2RFIRFilterAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}

void R2RFIRFilterAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessorEditor* R2RFIRFilterAudioProcessor::createEditor()
{
    return new R2RFIRFilterAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new R2RFIRFilterAudioProcessor();
}

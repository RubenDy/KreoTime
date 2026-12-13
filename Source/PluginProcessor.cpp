#include "PluginProcessor.h"
#include "PluginEditor.h"

KreoTimeShiftAudioProcessor::KreoTimeShiftAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{}

juce::AudioProcessorValueTreeState::ParameterLayout KreoTimeShiftAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "offsetMs", 1 }, "Offset (ms)",
        juce::NormalisableRange<float>(-1000.0f, 1000.0f, 0.01f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel("ms")));
    return layout;
}

void KreoTimeShiftAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    // Fixed 1000 ms latency allows negative offsets through host plug-in delay compensation.
    setLatencySamples((int) std::llround(sampleRate));
    maxDelaySamples = (int) std::ceil(sampleRate * 2.0) + samplesPerBlock + 8;
    ringBuffer.setSize(juce::jmax(1, getTotalNumInputChannels()), maxDelaySamples, false, true, true);
    ringBuffer.clear();
    writePosition = 0;
}

void KreoTimeShiftAudioProcessor::releaseResources()
{
    ringBuffer.setSize(0, 0);
}

bool KreoTimeShiftAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    if (in != out) return false;
    return in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo();
}

void KreoTimeShiftAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ignoreUnused(midi);
    juce::ScopedNoDenormals noDenormals;
    const int channels = juce::jmin(buffer.getNumChannels(), ringBuffer.getNumChannels());
    const int numSamples = buffer.getNumSamples();
    if (channels == 0 || maxDelaySamples == 0) return;

    const float offsetMs = parameters.getRawParameterValue("offsetMs")->load();
    const double delayMs = juce::jlimit(0.0, 2000.0, 1000.0 + (double) offsetMs);
    const int delaySamples = juce::jlimit(0, maxDelaySamples - 1,
        (int) std::llround(delayMs * currentSampleRate / 1000.0));

    for (int n = 0; n < numSamples; ++n)
    {
        const int readPosition = (writePosition - delaySamples + maxDelaySamples) % maxDelaySamples;
        for (int ch = 0; ch < channels; ++ch)
        {
            const float input = buffer.getSample(ch, n);
            ringBuffer.setSample(ch, writePosition, input);
            buffer.setSample(ch, n, ringBuffer.getSample(ch, readPosition));
        }
        writePosition = (writePosition + 1) % maxDelaySamples;
    }
    for (int ch = channels; ch < buffer.getNumChannels(); ++ch)
        buffer.clear(ch, 0, numSamples);
}

juce::AudioProcessorEditor* KreoTimeShiftAudioProcessor::createEditor()
{
    return new KreoTimeShiftAudioProcessorEditor(*this);
}

void KreoTimeShiftAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void KreoTimeShiftAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new KreoTimeShiftAudioProcessor();
}
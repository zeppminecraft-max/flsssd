#include "PluginProcessor.h"
#include "PluginEditor.h"

YTAudioImporterPROAudioProcessor::YTAudioImporterPROAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

bool YTAudioImporterPROAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo();
}

void YTAudioImporterPROAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                                    juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    // Utility plugin: intentionally passes incoming audio through unchanged.
    juce::ignoreUnused(buffer);
}

juce::AudioProcessorEditor* YTAudioImporterPROAudioProcessor::createEditor()
{
    return new YTAudioImporterPROAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new YTAudioImporterPROAudioProcessor();
}

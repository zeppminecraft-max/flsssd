#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class YTAudioImporterPROAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit YTAudioImporterPROAudioProcessorEditor(YTAudioImporterPROAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    YTAudioImporterPROAudioProcessor& processor;
    juce::Label urlLabel, statusLabel, formatLabel, analysisLabel;
    juce::TextEditor urlInput;
    juce::ComboBox formatBox;
    juce::TextButton openYoutubeButton { "Open YouTube link" };
    juce::TextButton chooseFileButton { "Choose local audio" };
    juce::TextButton analyzeButton { "Analyze audio" };
    juce::TextButton exportButton { "Export / show file" };
    juce::String selectedFile;
    juce::String analysisText { "BPM: —     Key: —" };

    void chooseAudioFile();
    void analyzeAudioFile();
    void openYoutube();
    void showSelectedFile();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(YTAudioImporterPROAudioProcessorEditor)
};

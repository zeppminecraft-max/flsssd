#include "PluginEditor.h"

YTAudioImporterPROAudioProcessorEditor::YTAudioImporterPROAudioProcessorEditor(
    YTAudioImporterPROAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(440, 350);

    urlLabel.setText("YOUTUBE URL", juce::dontSendNotification);
    urlLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(urlLabel);

    urlInput.setTextToShowWhenEmpty("Paste a YouTube URL here", juce::Colours::grey);
    addAndMakeVisible(urlInput);

    formatLabel.setText("OUTPUT FORMAT", juce::dontSendNotification);
    formatLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(formatLabel);

    formatBox.addItem("WAV", 1);
    formatBox.addItem("MP3", 2);
    formatBox.setSelectedId(1);
    addAndMakeVisible(formatBox);

    openYoutubeButton.onClick = [this] { openYoutube(); };
    chooseFileButton.onClick = [this] { chooseAudioFile(); };
    analyzeButton.onClick = [this] { analyzeAudioFile(); };
    exportButton.onClick = [this] { showSelectedFile(); };

    addAndMakeVisible(openYoutubeButton);
    addAndMakeVisible(chooseFileButton);
    addAndMakeVisible(analyzeButton);
    addAndMakeVisible(exportButton);

    statusLabel.setText("YouTube links open in your browser. Import audio you own or are authorized to use.",
                        juce::dontSendNotification);
    statusLabel.setColour(juce::Label::textColourId, juce::Colours::silver);
    statusLabel.setJustificationType(juce::Justification::centredLeft);
    statusLabel.setMinimumHorizontalScale(0.75f);
    addAndMakeVisible(statusLabel);

    analysisLabel.setText(analysisText, juce::dontSendNotification);
    analysisLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    analysisLabel.setFont(juce::Font(18.0f, juce::Font::bold));
    addAndMakeVisible(analysisLabel);
}

void YTAudioImporterPROAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff171923));
    g.setColour(juce::Colour(0xff9b83ff));
    g.fillRoundedRectangle(14.0f, 12.0f, 412.0f, 42.0f, 9.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(20.0f, juce::Font::bold));
    g.drawText("YT AUDIO IMPORTER PRO", 26, 17, 390, 30, juce::Justification::centredLeft);
}

void YTAudioImporterPROAudioProcessorEditor::resized()
{
    urlLabel.setBounds(20, 68, 400, 20);
    urlInput.setBounds(20, 91, 400, 34);
    openYoutubeButton.setBounds(20, 135, 192, 34);
    chooseFileButton.setBounds(228, 135, 192, 34);
    formatLabel.setBounds(20, 184, 180, 20);
    formatBox.setBounds(20, 207, 120, 32);
    analyzeButton.setBounds(158, 207, 128, 32);
    exportButton.setBounds(298, 207, 122, 32);
    analysisLabel.setBounds(20, 255, 400, 30);
    statusLabel.setBounds(20, 292, 400, 45);
}

void YTAudioImporterPROAudioProcessorEditor::openYoutube()
{
    const auto url = urlInput.getText().trim();
    if (url.isEmpty())
    {
        statusLabel.setText("Paste a YouTube URL first.", juce::dontSendNotification);
        return;
    }
    juce::URL parsed(url);
    if (!url.contains("youtube.com") && !url.contains("youtu.be"))
    {
        statusLabel.setText("Please enter a youtube.com or youtu.be URL.", juce::dontSendNotification);
        return;
    }
    parsed.launchInDefaultBrowser();
    statusLabel.setText("Opened YouTube in your browser. Use an authorized audio file for import.",
                        juce::dontSendNotification);
}

void YTAudioImporterPROAudioProcessorEditor::chooseAudioFile()
{
    auto chooser = std::make_shared<juce::FileChooser>(
        "Select an audio file you own or are authorized to use",
        juce::File{}, "*.wav;*.mp3;*.aiff;*.flac;*.ogg");

    chooser->launchAsync(juce::FileBrowserComponent::openMode
                         | juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& fc)
        {
            const auto file = fc.getResult();
            if (file.existsAsFile())
            {
                selectedFile = file.getFullPathName();
                statusLabel.setText("Selected: " + file.getFileName(), juce::dontSendNotification);
                analysisText = "Audio selected — analysis module is next.";
                analysisLabel.setText(analysisText, juce::dontSendNotification);
            }
        });
}

void YTAudioImporterPROAudioProcessorEditor::analyzeAudioFile()
{
    if (selectedFile.isEmpty())
    {
        statusLabel.setText("Choose a local audio file first.", juce::dontSendNotification);
        return;
    }
    statusLabel.setText("Analysis engine is not included in this starter build yet.",
                        juce::dontSendNotification);
}

void YTAudioImporterPROAudioProcessorEditor::showSelectedFile()
{
    if (selectedFile.isEmpty())
    {
        statusLabel.setText("Choose an audio file first.", juce::dontSendNotification);
        return;
    }
    juce::File(selectedFile).revealToUser();
    statusLabel.setText("File shown in Windows Explorer. Drag it into the FL Studio Playlist.",
                        juce::dontSendNotification);
}

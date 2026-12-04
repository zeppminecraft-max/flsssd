cmake_minimum_required(VERSION 3.22)
project(YTAudioImporterPRO VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(YTAudioImporterPRO
    COMPANY_NAME "IndependentTools"
    PLUGIN_MANUFACTURER_CODE Idtl
    PLUGIN_CODE Ytai
    FORMATS VST3
    PRODUCT_NAME "YT Audio Importer PRO"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(YTAudioImporterPRO)

target_sources(YTAudioImporterPRO PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(YTAudioImporterPRO PRIVATE cxx_std_17)
target_compile_definitions(YTAudioImporterPRO PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(YTAudioImporterPRO PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

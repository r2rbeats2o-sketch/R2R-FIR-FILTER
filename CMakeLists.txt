cmake_minimum_required(VERSION 3.22)
project(R2R_FIR_FILTER VERSION 1.0.0 LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(R2RFIRFilter
    COMPANY_NAME "R2R"
    BUNDLE_ID "com.r2r.firfilter"
    PLUGIN_MANUFACTURER_CODE R2R0
    PLUGIN_CODE R2F1
    FORMATS VST3
    PRODUCT_NAME "R2R FIR FILTER"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx EQ)

juce_generate_juce_header(R2RFIRFilter)

target_sources(R2RFIRFilter PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_compile_features(R2RFIRFilter PRIVATE cxx_std_17)
target_compile_definitions(R2RFIRFilter PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(R2RFIRFilter PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags)

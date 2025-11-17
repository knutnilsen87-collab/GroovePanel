option(BUILD_GROOVE_BENCH "Build console bench app" OFF)
cmake_minimum_required(VERSION 3.20)
project(GroovePanelPoC VERSION 0.3.0 LANGUAGES CXX)
set(JUCE_DIR "C:/dev/harmonia-dual/build/_deps/juce-src")
add_subdirectory(\ JUCE_ext_90797d)


# set(JUCE_DIR "C:/JUCE")
add_library(GroovePanel STATIC
    Source/AppProcessor.cpp
    Source/EditorFactory.cpp
    Source/AppEditor.cpp
    Source/GrooveEngine.cpp
    Source/TheoryCore.cpp
    Source/KeyIntelligence.cpp
    Source/MidiExport.cpp
)
target_include_directories(GroovePanel PUBLIC Source)
set_property(TARGET GroovePanel PROPERTY CXX_STANDARD 17)

if (TARGET juce::juce_audio_processors)
    target_link_libraries(GroovePanel PRIVATE juce::juce_audio_utils juce::juce_audio_processors juce::juce_gui_extra)

    juce_add_plugin(GroovePanelFX
        COMPANY_NAME "EchoGroove"
        BUNDLE_ID com.echogroove.groovepanel
        IS_SYNTH TRUE
        NEEDS_MIDI_INPUT TRUE
        IS_MIDI_EFFECT TRUE
        COPY_PLUGIN_AFTER_BUILD TRUE
        FORMATS VST3
        PRODUCT_NAME "Groove Panel")
    target_sources(GroovePanelFX PRIVATE
        Source/AppProcessor.cpp
        Source/EditorFactory.cpp
        Source/AppEditor.cpp
        Source/GrooveEngine.cpp
        Source/TheoryCore.cpp
        Source/KeyIntelligence.cpp
        Source/MidiExport.cpp
    /source/TokensDemoComponent.cpp
    target_include_directories(GroovePanelFX PRIVATE Source)
    target_link_libraries(GroovePanelFX PRIVATE juce::juce_audio_utils juce::juce_audio_processors juce::juce_gui_extra)

#     add_executable(groove_bench Bench/main.cpp)
#     target_link_libraries(groove_bench PRIVATE GroovePanel juce::juce_audio_processors)
endif()












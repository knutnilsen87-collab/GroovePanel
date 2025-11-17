cmake_minimum_required(VERSION 3.22.1)

project(JucePlugin VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(JUCE_ext_latest)

juce_add_plugin(${PROJECT_NAME}
  FORMATS VST3
  BUNDLE_ID no.groovepanel.plugin
  PRODUCT_NAME "Groove Panel FX"
  COMPANY_NAME "GroovePanel"
  IS_SYNTH TRUE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT TRUE
  EDITOR_WANTS_KEYBOARD_FOCUS TRUE
  COPY_PLUGIN_AFTER_BUILD TRUE
  PLUGIN_MANUFACTURER_CODE Groo
  PLUGIN_CODE GPLF
)

target_link_libraries(${PROJECT_NAME}
  PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_cryptography
    juce::juce_opengl
    juce::juce_osc
)

target_sources (${PROJECT_NAME}
  PRIVATE
    Source/AppProcessor.cpp
    Source/AppProcessor.h
    Source/AppEditor.cpp
    Source/AppEditor.h

    Source/CreateEditor.cpp
    Source/EditorFactory.cpp

    Source/FeelEngine.h
    Source/FeelEngine.cpp

    Source/TimelineMidiRenderer.h
    Source/TimelineMidiRenderer.cpp

    Source/ui/TimelineModel.h
    Source/ui/CenterTimelineComponent.h
    Source/ui/CenterTimelineComponent.cpp

    Source/ui/DockPanelsView.h
    Source/ui/DockPanelsView.cpp
)

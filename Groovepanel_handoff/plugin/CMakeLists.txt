cmake_minimum_required(VERSION 3.15)

project(GroovePanel
    VERSION 1.0.0
    DESCRIPTION "GroovePanel FX Plugin"
    LANGUAGES CXX)

add_subdirectory("JUCE_ext_latest")


# --- FBL:auto:src-begin ---

# --- FBL:auto:plugin-begin ---
juce_add_plugin(GroovePanelFX
    COMPANY_NAME "Groovepanel"
    PLUGIN_MANUFACTURER_CODE GPLF
    PLUGIN_CODE GPL1
    IS_MIDI_EFFECT TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
    FORMATS VST3
    PRODUCT_NAME "Groove Panel"
)
# --- FBL:auto:plugin-end ---
target_sources(GroovePanelFX PRIVATE
    Source/AppEditor.cpp
    Source/AppProcessor.cpp
    Source/CreateEditor.cpp
    Source/EditorFactory.cpp
    Source/FeelEngine.cpp
    Source/GrooveEngine.cpp
    Source/KeyIntelligence.cpp
    Source/MidiExport.cpp
    Source/TheoryCore.cpp
    Source/TokensDemoComponent.cpp
)
# --- FBL:auto:src-end ---






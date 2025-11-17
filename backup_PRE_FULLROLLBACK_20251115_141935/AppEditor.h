#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

#include "AppProcessor.h"
#include "TimelineMidiRenderer.h"
#include "ui/Theme.h"
#include "ui/TopBarComponent.h"
#include "ui/DockPanelsView.h"
#include "ui/ExportDrawerComponent.h"
#include "ui/TimelineModel.h"

/**
    AppEditor

    - Top bar + Docked view (scale/chords, timeline, AI suggestions)
    - Buttons:
        * New progression
        * Generate bass
        * Generate melody
        * Export MIDI (chords + melody + bass)
*/
class AppEditor  : public juce::AudioProcessorEditor,
                   public juce::KeyListener
{
public:
    explicit AppEditor (AppProcessor&);
    ~AppEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    bool keyPressed (const juce::KeyPress& key, juce::Component* originating) override;

private:
    AppProcessor& processor;
    EchoGrooveTheme::LookAndFeel lookAndFeel;

    TimelineModel        timelineModel;
    TimelineMidiSettings midiSettings;

    TopBarComponent       topBar;
    DockPanelsView        dockView;
    ExportDrawerComponent exportDrawer;

    // --- Internal helpers ---
    void setupCallbacks();

    void applyTemplate (int index);
    void newProgression();
    void generateBass();
    void generateMelody();
    void exportAllMidi();

    void clearAllLanes();
    void addChordProgression (const std::vector<juce::String>& roman,
                              double beatsPerChord);

    void generateBassFromChords (double beatsPerChord);
    void generateMelodyFromChords (double beatsPerChord);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AppEditor)
};

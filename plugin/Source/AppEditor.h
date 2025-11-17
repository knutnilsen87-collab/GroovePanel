#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

#include "AppProcessor.h"
#include "ui/Theme.h"
#include "ui/TopBarComponent.h"
#include "ui/DockPanelsView.h"
#include "ui/HarmonicOrbitView.h"
#include "ui/ExportDrawerComponent.h"

// Minimal, safe editor without experimental timeline wiring.
// View switch: 1 = DockPanels, 2 = HarmonicOrbit.

class AppEditor  : public juce::AudioProcessorEditor,
                   public juce::KeyListener
{
public:
    enum class MainViewMode { DockPanels, HarmonicOrbit };

    explicit AppEditor (AppProcessor&);
    ~AppEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    bool keyPressed (const juce::KeyPress& key, juce::Component* originating) override;

private:
    AppProcessor&                      processor;
    EchoGrooveTheme::LookAndFeel       lookAndFeel;

    TopBarComponent                    topBar;
    DockPanelsView                     dockView;
    HarmonicOrbitView                  orbitView;
    ExportDrawerComponent              exportDrawer;

    MainViewMode                       viewMode { MainViewMode::DockPanels };

    void updateViewVisibility();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AppEditor)
};

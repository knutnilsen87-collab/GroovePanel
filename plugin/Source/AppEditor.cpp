#include "AppEditor.h"

AppEditor::AppEditor (AppProcessor& p)
    : juce::AudioProcessorEditor (&p),
      processor (p)
{
    setLookAndFeel (&lookAndFeel);
    setSize (1024, 576);
    setWantsKeyboardFocus (true);
    addKeyListener (this);

    addAndMakeVisible (topBar);
    addAndMakeVisible (dockView);
    addAndMakeVisible (orbitView);
    addAndMakeVisible (exportDrawer);

    viewMode = MainViewMode::DockPanels;
    updateViewVisibility();
}

AppEditor::~AppEditor()
{
    setLookAndFeel (nullptr);
}

void AppEditor::updateViewVisibility()
{
    const bool showDock  = (viewMode == MainViewMode::DockPanels);
    const bool showOrbit = (viewMode == MainViewMode::HarmonicOrbit);

    dockView .setVisible (showDock);
    orbitView.setVisible (showOrbit);

    // ExportDrawer: alltid synlig inntil videre
    exportDrawer.setVisible (true);
}

void AppEditor::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    auto grad   = EchoGrooveTheme::LookAndFeel::makeBackgroundGradient (bounds);
    g.setGradientFill (grad);
    g.fillAll();
}

void AppEditor::resized()
{
    auto r = getLocalBounds();

    auto top = r.removeFromTop (52);
    topBar.setBounds (top.reduced (8, 8));

    const int drawerHeight = 64;
    auto drawerArea        = r.removeFromBottom (drawerHeight);
    exportDrawer.setBounds (drawerArea.reduced (8, 8));

    auto centre = r.reduced (8);

    if (viewMode == MainViewMode::DockPanels)
        dockView.setBounds (centre);
    else
        orbitView.setBounds (centre);
}

bool AppEditor::keyPressed (const juce::KeyPress& key, juce::Component*)
{
    // 1 = Dock view
    if (key.getTextCharacter() == '1')
    {
        viewMode = MainViewMode::DockPanels;
        updateViewVisibility();
        resized();
        return true;
    }

    // 2 = Harmonic Orbit view
    if (key.getTextCharacter() == '2')
    {
        viewMode = MainViewMode::HarmonicOrbit;
        updateViewVisibility();
        resized();
        return true;
    }

    // Space = la host håndtere play/stop
    if (key.getKeyCode() == juce::KeyPress::spaceKey)
        return false;

    return false;
}

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

class ExportDrawerComponent : public juce::Component
{
public:
    std::function<void()> onExportAllRequested;

    ExportDrawerComponent()
    {
        title.setText ("Export & Drag out MIDI", juce::dontSendNotification);
        title.setJustificationType (juce::Justification::centredLeft);
        title.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (title);

        btnExportAll.setButtonText ("Export MIDI");
        btnExportAll.onClick = [this]
        {
            if (onExportAllRequested)
                onExportAllRequested();
        };
        addAndMakeVisible (btnExportAll);
    }

    void paint (juce::Graphics& g) override
    {
        using namespace EchoGrooveTheme::Colours;
        auto r = getLocalBounds().toFloat();

        g.setColour (panelStart.withAlpha (0.95f));
        g.fillRoundedRectangle (r, 12.0f);

        g.setColour (border);
        g.drawRoundedRectangle (r.reduced (1.0f), 11.0f, 1.0f);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (12);
        auto top = r.removeFromTop (24);
        title.setBounds (top);

        r.removeFromTop (4);
        btnExportAll.setBounds (r.removeFromTop (28).reduced (0, 2));
    }

private:
    juce::Label      title;
    juce::TextButton btnExportAll;
};

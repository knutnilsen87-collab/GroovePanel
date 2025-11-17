#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

// Enkel, visuell timeline-stub: tegner grid og placeholder-tekst.
// Ingen kobling til TimelineModel / TimelineClip her.

class CenterTimelineComponent : public juce::Component
{
public:
    CenterTimelineComponent()
    {
        transportLabel.setText ("Transport · Timeline (MVP stub)",
                                juce::dontSendNotification);
        transportLabel.setJustificationType (juce::Justification::centredLeft);
        transportLabel.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (transportLabel);
    }

    void paint (juce::Graphics& g) override
    {
        using namespace EchoGrooveTheme::Colours;

        auto r = getLocalBounds().toFloat();
        g.setColour (panelStart);
        g.fillRoundedRectangle (r, 12.0f);

        g.setColour (border);
        g.drawRoundedRectangle (r.reduced (1.0f), 11.0f, 1.0f);

        // timeline-grid
        auto grid = r.reduced (12.0f, 32.0f);
        g.setColour (controlBg);
        g.fillRoundedRectangle (grid, 6.0f);

        int beats    = 16; // 4 bars * 4 beats
        float beatW  = grid.getWidth() / (float) beats;

        for (int i = 0; i <= beats; ++i)
        {
            float x = grid.getX() + i * beatW;
            float alpha = (i % 4 == 0 ? 0.7f : 0.3f);
            g.setColour (border.withAlpha (alpha));
            g.drawLine (x, grid.getY(), x, grid.getBottom());
        }

        // placeholder-tekst
        g.setColour (textMuted);
        g.setFont (juce::Font (14.0f));
        g.drawFittedText ("Drop or generate a chord progression here",
                          grid.toNearestInt(),
                          juce::Justification::centred, 1);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (12);
        auto top = r.removeFromTop (24);
        transportLabel.setBounds (top);
    }

private:
    juce::Label transportLabel;
};

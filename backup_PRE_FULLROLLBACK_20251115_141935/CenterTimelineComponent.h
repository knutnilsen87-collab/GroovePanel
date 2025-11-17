#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../TimelineMidiRenderer.h"
#include "Theme.h"
#include "TimelineModel.h"

/**
    CenterTimelineComponent

    - Shows Chords / Melody / Bass lanes
    - Clips drawn as gradient cards
*/
class CenterTimelineComponent : public juce::Component
{
public:
    explicit CenterTimelineComponent (TimelineModel& modelRef)
        : model (modelRef)
    {
    }

    void paint (juce::Graphics& g) override
    {
        using namespace EchoGrooveTheme::Colours;

        auto r = getLocalBounds().toFloat();
        g.setColour (panelStart);
        g.fillRoundedRectangle (r, 12.0f);

        g.setColour (border);
        g.drawRoundedRectangle (r.reduced (1.0f), 11.0f, 1.0f);

        auto laneArea = r.reduced (16.0f);
        const float laneHeight = laneArea.getHeight() / 3.0f;

        paintLane (g, laneArea.withHeight (laneHeight), "Chords", TimelineClip::Lane::Chords);
        laneArea = laneArea.withY (laneArea.getY() + laneHeight);
        paintLane (g, laneArea.withHeight (laneHeight), "Melody", TimelineClip::Lane::Melody);
        laneArea = laneArea.withY (laneArea.getY() + laneHeight);
        paintLane (g, laneArea.withHeight (laneHeight), "Bass",   TimelineClip::Lane::Bass);
    }

private:
    TimelineModel& model;

    void paintLane (juce::Graphics& g,
                    juce::Rectangle<float> area,
                    const juce::String& label,
                    TimelineClip::Lane laneToPaint)
    {
        using namespace EchoGrooveTheme::Colours;

        // Lane label
        g.setColour (textMuted);
        g.setFont (juce::Font (13.0f, juce::Font::bold));
        g.drawText (label, area.removeFromTop (18.0f).toNearestInt(),
                    juce::Justification::left);

        area.removeFromTop (4.0f);

        // Background grid
        g.setColour (controlBg);
        auto grid = area;
        g.fillRoundedRectangle (grid, 6.0f);

        const int bars  = 4;   // MVP: fixed 4 bars
        const int beats = 4;
        const int totalBeats = bars * beats;

        float beatWidth = grid.getWidth() / (float) totalBeats;

        g.setColour (border.withAlpha (0.4f));
        for (int i = 0; i <= totalBeats; ++i)
        {
            const float x = grid.getX() + i * beatWidth;
            const float alpha = (i % 4 == 0 ? 0.7f : 0.3f);
            g.setColour (border.withAlpha (alpha));
            g.drawLine (x, grid.getY(), x, grid.getBottom());
        }

        // Draw clips
        bool hasLaneClip = false;

        for (const auto& clip : model.getClips())
        {
            if (clip.lane != laneToPaint)
                continue;

            hasLaneClip = true;

            const double startBeat = clip.startBeats;
            const double endBeat   = clip.startBeats + clip.lengthBeats;

            float x  = grid.getX() + (float) startBeat * beatWidth;
            float w  = (float) (endBeat - startBeat) * beatWidth;
            auto box = juce::Rectangle<float> (x + 2.0f, grid.getY() + 4.0f,
                                               w - 4.0f, grid.getHeight() - 8.0f);

            auto grad = juce::ColourGradient (accentPrimary, box.getTopLeft(),
                                              accentSecondary, box.getBottomRight(),
                                              false);

            g.setGradientFill (grad);
            g.fillRoundedRectangle (box, 10.0f);

            g.setColour (border.withAlpha (0.8f));
            g.drawRoundedRectangle (box, 10.0f, 1.2f);

            g.setColour (textMain);
            g.setFont (juce::Font (14.0f, juce::Font::bold));
            g.drawFittedText (clip.label,
                              box.toNearestInt().reduced (6),
                              juce::Justification::centred, 1);
        }

        if (! hasLaneClip && laneToPaint == TimelineClip::Lane::Chords)
        {
            g.setColour (textMuted);
            g.setFont (juce::Font (14.0f));
            g.drawFittedText ("Drop or click a chord to start your groove",
                              grid.toNearestInt(),
                              juce::Justification::centred, 1);
        }
    }
};

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <functional>
#include "Theme.h"

// Left dock: modes + chord grid.
// On chord-click, it calls onChordSelected("I", "ii", etc.) so the center timeline
// can create chord clips.
class LeftDockComponent : public juce::Component
{
public:
    LeftDockComponent()
    {
        title.setText ("Scale & Chords", juce::dontSendNotification);
        title.setJustificationType (juce::Justification::centredLeft);
        title.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (title);

        modeLabel.setText ("Modes", juce::dontSendNotification);
        modeLabel.setJustificationType (juce::Justification::centredLeft);
        modeLabel.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (modeLabel);

        const char* modeNames[] = { "Ionian", "Dorian", "Phryg.", "Lydian", "Mixolyd.", "Aeolian", "Locrian" };
        for (auto* name : modeNames)
        {
            auto* b = modeButtons.add (new juce::TextButton (name));
            b->setClickingTogglesState (true);
            if (modeButtons.size() == 1)
                b->setToggleState (true, juce::dontSendNotification);
            addAndMakeVisible (b);
        }

        chordGridLabel.setText ("Chord Grid", juce::dontSendNotification);
        chordGridLabel.setJustificationType (juce::Justification::centredLeft);
        chordGridLabel.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (chordGridLabel);

        const char* chords[] = { "I", "ii", "iii", "IV", "V", "vi", "viio" };
        for (auto* c : chords)
        {
            auto* b = chordButtons.add (new juce::TextButton (c));

            // When clicked, send the symbol to whoever listens (DockPanelsView -> CenterTimeline)
            juce::String symbol (c);
            b->onClick = [this, symbol]()
            {
                if (onChordSelected)
                    onChordSelected (symbol);
            };

            addAndMakeVisible (b);
        }
    }

    // DockPanelsView sets this so we can notify the timeline.
    void setChordSelectedCallback (std::function<void (const juce::String&)> cb)
    {
        onChordSelected = std::move (cb);
    }

    void paint (juce::Graphics& g) override
    {
        using namespace EchoGrooveTheme::Colours;
        auto r = getLocalBounds().toFloat();

        g.setColour (background);
        g.fillRoundedRectangle (r, 12.0f);

        auto inner = r.reduced (2.0f);
        g.setColour (panelStart.withAlpha (0.9f));
        g.fillRoundedRectangle (inner, 11.0f);

        g.setColour (border);
        g.drawRoundedRectangle (inner, 11.0f, 1.0f);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (12);

        auto titleArea = r.removeFromTop (24);
        title.setBounds (titleArea);

        r.removeFromTop (8);
        auto modesLabelArea = r.removeFromTop (18);
        modeLabel.setBounds (modesLabelArea);

        auto modesRow = r.removeFromTop (28);
        int x = modesRow.getX();
        int h = modesRow.getHeight();
        const int w = 72;
        for (auto* b : modeButtons)
        {
            b->setBounds (x, modesRow.getY(), w, h);
            x += w + 4;
        }

        r.removeFromTop (12);
        auto chordLabelArea = r.removeFromTop (18);
        chordGridLabel.setBounds (chordLabelArea);

        r.removeFromTop (4);

        auto gridArea = r;
        int cols = 3;
        int rows = (int) std::ceil (chordButtons.size() / (float) cols);
        int cellW = gridArea.getWidth() / cols;
        int cellH = 26;

        int index = 0;
        for (int row = 0; row < rows; ++row)
        {
            for (int col = 0; col < cols; ++col)
            {
                if (index >= chordButtons.size())
                    break;
                auto* b = chordButtons[index++];
                int x0 = gridArea.getX() + col * cellW;
                int y0 = gridArea.getY() + row * (cellH + 4);
                b->setBounds (x0 + 2, y0, cellW - 4, cellH);
            }
        }
    }

private:
    juce::Label title;
    juce::Label modeLabel;
    juce::Label chordGridLabel;

    juce::OwnedArray<juce::TextButton> modeButtons;
    juce::OwnedArray<juce::TextButton> chordButtons;

    std::function<void (const juce::String&)> onChordSelected;
};

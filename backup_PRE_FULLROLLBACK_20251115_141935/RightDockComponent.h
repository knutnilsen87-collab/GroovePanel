#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

class RightDockComponent : public juce::Component
{
public:
    std::function<void(int)> onApplyTemplate;   // 0,1,2 for the templates
    std::function<void()>    onNewProgression;
    std::function<void()>    onGenerateBass;
    std::function<void()>    onGenerateMelody;
    std::function<void()>    onExportMidi;

    RightDockComponent()
    {
        header.setText ("AI Suggestions", juce::dontSendNotification);
        header.setJustificationType (juce::Justification::centredLeft);
        header.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (header);

        context.setText ("Genre: Deep / Tech House, Mood: Warm, Energy: 6/10",
                         juce::dontSendNotification);
        context.setJustificationType (juce::Justification::centredLeft);
        context.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (context);

        makeCard (card1, "I - vi - IV - V", 0);
        makeCard (card2, "i - VII - VI - VII", 1);
        makeCard (card3, "ii halfdim - V - i (minor cadence)", 2);

        btnNewProg.setButtonText ("New progression");
        btnNewProg.onClick = [this]
        {
            if (onNewProgression) onNewProgression();
        };
        addAndMakeVisible (btnNewProg);

        btnBass.setButtonText ("Generate bass");
        btnBass.onClick = [this]
        {
            if (onGenerateBass) onGenerateBass();
        };
        addAndMakeVisible (btnBass);

        btnMelody.setButtonText ("Generate melody");
        btnMelody.onClick = [this]
        {
            if (onGenerateMelody) onGenerateMelody();
        };
        addAndMakeVisible (btnMelody);

        btnExport.setButtonText ("Export MIDI");
        btnExport.onClick = [this]
        {
            if (onExportMidi) onExportMidi();
        };
        addAndMakeVisible (btnExport);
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

        auto top = r.removeFromTop (24);
        header.setBounds (top);

        r.removeFromTop (4);
        auto ctx = r.removeFromTop (40);
        context.setBounds (ctx);

        r.removeFromTop (8);

        int cardHeight = 32;
        card1.setBounds (r.removeFromTop (cardHeight).reduced (0, 2));
        card2.setBounds (r.removeFromTop (cardHeight).reduced (0, 2));
        card3.setBounds (r.removeFromTop (cardHeight).reduced (0, 2));

        r.removeFromTop (8);

        int btnH = 26;
        btnNewProg.setBounds (r.removeFromTop (btnH).reduced (0, 2));
        btnBass.setBounds     (r.removeFromTop (btnH).reduced (0, 2));
        btnMelody.setBounds   (r.removeFromTop (btnH).reduced (0, 2));
        btnExport.setBounds   (r.removeFromTop (btnH).reduced (0, 2));
    }

private:
    void makeCard (juce::TextButton& b, const juce::String& text, int index)
    {
        b.setButtonText (text);
        b.onClick = [this, index]
        {
            if (onApplyTemplate) onApplyTemplate (index);
        };
        addAndMakeVisible (b);
    }

    juce::Label header;
    juce::Label context;

    juce::TextButton card1, card2, card3;
    juce::TextButton btnNewProg, btnBass, btnMelody, btnExport;
};

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

class RightDockComponent : public juce::Component
{
public:
    RightDockComponent()
    {
        header.setText ("AI Suggestions", juce::dontSendNotification);
        header.setJustificationType (juce::Justification::centredLeft);
        header.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (header);

        context.setText ("Genre: Deep/Tech House · Mood: Warm · Energy: 6/10",
                         juce::dontSendNotification);
        context.setJustificationType (juce::Justification::centredLeft);
        context.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (context);

        makeCard (card1, "I – vi – IV – V");
        makeCard (card2, "i – VII – VI – VII");
        makeCard (card3, "iiø – V – i (minor cadence)");

        btnGenerate.setButtonText ("Generate Melody");
        addAndMakeVisible (btnGenerate);

        btnExport.setButtonText ("Export MIDI");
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
        auto ctx = r.removeFromTop (32);
        context.setBounds (ctx);

        r.removeFromTop (8);

        int cardHeight = 40;
        card1.setBounds (r.removeFromTop (cardHeight).reduced (0, 2));
        card2.setBounds (r.removeFromTop (cardHeight).reduced (0, 2));
        card3.setBounds (r.removeFromTop (cardHeight).reduced (0, 2));

        r.removeFromTop (8);

        int btnH = 28;
        btnGenerate.setBounds (r.removeFromTop (btnH).reduced (0, 2));
        btnExport.setBounds (r.removeFromTop (btnH).reduced (0, 2));
    }

private:
    void makeCard (juce::TextButton& b, const juce::String& text)
    {
        b.setButtonText (text);
        addAndMakeVisible (b);
    }

    juce::Label header;
    juce::Label context;

    juce::TextButton card1, card2, card3;
    juce::TextButton btnGenerate, btnExport;
};

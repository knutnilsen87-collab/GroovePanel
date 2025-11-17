#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

class TopBarComponent : public juce::Component
{
public:
    TopBarComponent()
    {
        projectName.setText ("Groove Panel MVP+", juce::dontSendNotification);
        projectName.setJustificationType (juce::Justification::centredLeft);
        projectName.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (projectName);

        hostInfo.setText ("Host: 120 BPM, 4/4, Loop 1-4", juce::dontSendNotification);
        hostInfo.setJustificationType (juce::Justification::centred);
        hostInfo.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (hostInfo);

        auto makeButton = [this] (juce::TextButton& b, const juce::String& text)
        {
            b.setButtonText (text);
            addAndMakeVisible (b);
        };

        makeButton (btnSave, "Save");
        makeButton (btnLoad, "Load");
        makeButton (btnSettings, "Settings");
        makeButton (btnHelp, "Help");
    }

    void paint (juce::Graphics& g) override
    {
        using namespace EchoGrooveTheme::Colours;
        auto r = getLocalBounds().toFloat();
        g.setGradientFill (EchoGrooveTheme::LookAndFeel::makeBackgroundGradient (r));
        g.fillRoundedRectangle (r, 10.0f);

        // liten glow-linje nederst
        g.setColour (accentWave.withAlpha (0.5f));
        g.fillRect (0.0f, (float) getHeight() - 2.0f, (float) getWidth(), 2.0f);
    }

        void resized() override
    {
        auto r = getLocalBounds().reduced (16, 8);

        auto left  = r.removeFromLeft (220);
        auto right = r.removeFromRight (260);
        auto centre = r;

        projectName.setBounds (left);
        hostInfo.setBounds (centre);

        auto buttonArea = right;
        const int w = 70;

        btnHelp.setBounds     (buttonArea.removeFromRight (w));
        btnSettings.setBounds (buttonArea.removeFromRight (w + 4).reduced (2, 0));
        btnLoad.setBounds     (buttonArea.removeFromRight (w + 4).reduced (2, 0));
        btnSave.setBounds     (buttonArea.removeFromRight (w + 4).reduced (2, 0));
    }

    // Called from AppEditor to update live host info (tempo / meter / loop)
    void setHostText (const juce::String& text)
    {
        hostInfo.setText (text, juce::dontSendNotification);
    }

private:
    juce::Label projectName;
    juce::Label hostInfo;

    juce::TextButton btnSave, btnLoad, btnSettings, btnHelp;
};



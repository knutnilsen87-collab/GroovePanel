#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

/*
 EchoGroove Theme
 Basert på spes:
 - Background: #0B061A
 - Panel gradient: #2D0B42 -> #19072E
 - Accent primary: #FF6A1A
 - Accent secondary: #B100FF
 - Wave glow: #C845F5
*/

namespace EchoGrooveTheme
{
    namespace Colours
    {
        static const juce::Colour background    { 0xff0b061a };
        static const juce::Colour panelStart    { 0xff2d0b42 };
        static const juce::Colour panelEnd      { 0xff19072e };
        static const juce::Colour border        { 0xff262840 };

        static const juce::Colour accentPrimary { 0xffff6a1a };
        static const juce::Colour accentSecondary { 0xffb100ff };
        static const juce::Colour accentWave    { 0xffc845f5 };

        static const juce::Colour textMain      { 0xfff5f5f5 };
        static const juce::Colour textMuted     { 0xffa6a3b0 };

        static const juce::Colour controlBg     { 0xff101021 };
        static const juce::Colour controlFill   { 0xff222244 };
    }

    struct LookAndFeel : public juce::LookAndFeel_V4
    {
        LookAndFeel()
        {
            using namespace Colours;
            using juce::TextButton;

            setColour (juce::ResizableWindow::backgroundColourId, background);
            setColour (juce::DocumentWindow::backgroundColourId,   background);

            setColour (juce::Label::textColourId,                  textMain);

            setColour (juce::Slider::backgroundColourId,           controlBg);
            setColour (juce::Slider::trackColourId,                accentPrimary);
            setColour (juce::Slider::thumbColourId,                accentSecondary);
            setColour (juce::Slider::textBoxBackgroundColourId,    controlBg);
            setColour (juce::Slider::textBoxTextColourId,          textMain);
            setColour (juce::Slider::textBoxOutlineColourId,       border);

            setColour (TextButton::buttonColourId,                 controlBg);
            setColour (TextButton::buttonOnColourId,               accentPrimary);
            setColour (TextButton::textColourOffId,                textMain);
            setColour (TextButton::textColourOnId,                 background);

            setColour (juce::ComboBox::backgroundColourId,         controlBg);
            setColour (juce::ComboBox::outlineColourId,            border);
            setColour (juce::PopupMenu::backgroundColourId,        panelStart);
            setColour (juce::PopupMenu::textColourId,              textMain);
        }

        static juce::ColourGradient makeBackgroundGradient (juce::Rectangle<float> bounds)
        {
            return juce::ColourGradient (Colours::panelStart,
                                         bounds.getX(), bounds.getY(),
                                         Colours::panelEnd,
                                         bounds.getX(), bounds.getBottom(),
                                         false);
        }
    };
}

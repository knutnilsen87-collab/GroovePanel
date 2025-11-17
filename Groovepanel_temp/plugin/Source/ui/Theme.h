#pragma once


#include <juce_gui_basics/juce_gui_basics.h>





namespace EchoGrooveTheme {


  using juce::Colour;





  // Color tokens


  static constexpr juce::uint32 Primary        = 0xFFFF6A1A; // #FF6A1A


  static constexpr juce::uint32 Secondary      = 0xFFB100FF; // #B100FF


  static constexpr juce::uint32 AccentWave     = 0xFFC845F5; // #C845F5


  static constexpr juce::uint32 BgBase         = 0xFF0B061A; // #0B061A


  static constexpr juce::uint32 BgPanelStart   = 0xFF2D0B42; // #2D0B42


  static constexpr juce::uint32 BgPanelEnd     = 0xFF19072E; // #19072E


  static constexpr juce::uint32 TextPrimary    = 0xFFF5F5F5; // #F5F5F5


  static constexpr juce::uint32 TextMuted      = 0xFFA6A3B0; // #A6A3B0





  // Spacing (px)


  enum Space { s0=0, s1=4, s2=8, s3=12, s4=16, s5=24, s6=32, s8=48 };


  // Radii (px)


  enum Radius { rXS=6, rSM=8, rMD=12, rLG=16 };


  // Motion (ms)


  enum Motion { fast=150, normal=300, slow=450 };





  struct LookAndFeel : public juce::LookAndFeel_V4 {


    LookAndFeel() {


      setColour (juce::ResizableWindow::backgroundColourId, Colour(BgBase));


      setColour (juce::Label::textColourId, Colour(TextPrimary));


      setColour (juce::TextButton::buttonOnColourId, Colour(Secondary));


      setColour (juce::TextButton::buttonColourId, Colour(Primary));


      setColour (juce::TextButton::textColourOnId, Colour(TextPrimary));


      setColour (juce::TextButton::textColourOffId, Colour(TextPrimary));


      setColour (juce::Slider::thumbColourId, Colour(Secondary));


      setColour (juce::Slider::trackColourId, Colour(Primary));


    }


    static juce::ColourGradient panelGradient (juce::Rectangle<float> bounds) {


      juce::ColourGradient g (Colour(BgPanelStart), bounds.getX(), bounds.getY(),


                              Colour(BgPanelEnd),   bounds.getX(), bounds.getBottom(), false);


      return g;


    }


  };


}









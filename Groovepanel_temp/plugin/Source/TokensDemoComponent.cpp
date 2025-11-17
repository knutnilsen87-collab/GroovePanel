#include "ui/Theme.h"
#include <juce_gui_basics/juce_gui_basics.h>

class TokensDemoComponent : public juce::Component {
public:
  TokensDemoComponent() {
    setLookAndFeel (&lnf);
    addAndMakeVisible (button);
    button.setButtonText ("Render Clip");
    setSize (420, 160);
  }
  ~TokensDemoComponent() override { setLookAndFeel (nullptr); }

  void paint (juce::Graphics& g) override {
    auto r = getLocalBounds().toFloat();
    g.setGradientFill (EchoGrooveTheme::LookAndFeel::panelGradient (r));
    g.fillAll();
  }
  void resized() override {
    button.setBounds (20, 60, 160, 36);
  }
private:
  EchoGrooveTheme::LookAndFeel lnf;
  juce::TextButton button;
};



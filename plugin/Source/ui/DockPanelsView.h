#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class CenterTimelineComponent;

class DockPanelsView : public juce::Component
{
public:
    DockPanelsView();
    ~DockPanelsView() override;

    void resized() override;

private:
    std::unique_ptr<CenterTimelineComponent> timelineView;
};

#include "DockPanelsView.h"
#include "CenterTimelineComponent.h"

DockPanelsView::DockPanelsView()
{
    timelineView = std::make_unique<CenterTimelineComponent>();
    addAndMakeVisible(*timelineView);
}

DockPanelsView::~DockPanelsView() {}

void DockPanelsView::resized()
{
    if (timelineView)
        timelineView->setBounds(getLocalBounds());
}

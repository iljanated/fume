#pragma once

#include "ManualViewport.h"
#include "TrackHeadersComponent.h"
#include "TrackListComponent.h"
#include "TrackListTimelineComponent.h"
#include "TrackListOptionsComponent.h"

class TrackListContainerComponent : public Component, private juce::ComponentListener
{
public:
	TrackListContainerComponent(fumeUI::UIContext& context);
	~TrackListContainerComponent() override;
	void paint(juce::Graphics& g) override;
	void resized() override;
	void focusGained(FocusChangeType cause) override { trackListComponent.grabKeyboardFocus(); }
	void focusLost(FocusChangeType cause) override {}
	bool keyPressed(const juce::KeyPress& key) override;


private:
	fumeUI::UIContext& uiContext;
	void componentMovedOrResized(juce::Component& component, bool wasMoved, bool wasResized) override;

	TrackHeadersComponent trackHeadersComponent;
	ManualViewport trackListViewport;
	TrackListComponent trackListComponent;
	TrackListTimelineComponent timelineComponent;
	TrackListOptionsComponent optionsComponent;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListContainerComponent)
};
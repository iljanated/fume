#pragma once

#include <JuceHeader.h>
#include "TrackListToolState.h"
#include "ManualLassoComponent.h"

namespace te = tracktion;

class TrackListComponent;

class TrackListLassoingToolState : public TrackListToolState, private juce::Timer, public LassoSource<te::Clip*>
{
public:
	TrackListLassoingToolState(TrackListComponent* component, const juce::Identifier identifier, const juce::Identifier category = FumeIDs::DefaultToolStateCategory);

	~TrackListLassoingToolState() override;

	void findLassoItemsInArea(Array<te::Clip*>& itemsFound, const Rectangle<int>& area) override;

	SelectedItemSet<te::Clip*>& getLassoSelection() override { return selectedItemSet; }
protected:
	SelectedItemSet<te::Clip*> selectedItemSet;

	bool handleToolKeyPress(juce::ModifierKeys modifiers);
	bool handleToolArrowPress(juce::Point<int> delta, juce::ModifierKeys modifiers);
	bool handleToolKeyUp();
	juce::Rectangle<int> getSelectionRectangle() const { return lassoComponent.getSelectionRectangle(); }

private:
	bool isTrackingLongPress = false;
	bool isLassoActive = false;
	juce::Point<double> dragPosition;
	ManualLassoComponent<te::Clip*> lassoComponent;
	juce::ModifierKeys initialModifiers;

	void beginLasso(juce::ModifierKeys modifiers);
	void dragLasso(juce::Point<int> delta, juce::ModifierKeys modifiers);

	void timerCallback() override;
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListLassoingToolState)
};
#pragma once

#include <JuceHeader.h>
#include "ToolState.h"

class TrackListComponent;

class TrackListToolState : public ToolState
{
public:
	TrackListToolState(TrackListComponent* component, const juce::Identifier identifier, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(identifier, category), component(component) {
	}

	~TrackListToolState() override = default;


protected:
	TrackListComponent* component;
};
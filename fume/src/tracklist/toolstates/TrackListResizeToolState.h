#pragma once

#include <JuceHeader.h>
#include "ResizeToolState.h"

class TrackListComponent;

namespace te = tracktion;

class TrackListResizeToolState : public ResizeToolState
{
public:
	TrackListResizeToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ResizeToolState(toolable, category)
	{
	}

	~TrackListResizeToolState() override = default;

protected:
	void resize(const juce::Point<int>& delta) override;

private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListResizeToolState)
};
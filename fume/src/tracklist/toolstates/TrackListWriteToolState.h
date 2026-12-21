#pragma once

#include <JuceHeader.h>
#include "WriteToolState.h"

class TrackListComponent;

namespace te = tracktion;

class TrackListWriteToolState : public WriteToolState
{
public:
	TrackListWriteToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: WriteToolState(toolable, category)
	{
	}

	~TrackListWriteToolState() override = default;

protected:
	void write() override;
	void resize(const juce::Point<int>& delta) override;
	void endWrite() override;
private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListWriteToolState)
};
#pragma once

#include <JuceHeader.h>
#include "SliceToolState.h"

namespace te = tracktion;

class TrackListSliceToolState : public SliceToolState<te::Clip*>
{
public:
	TrackListSliceToolState(LassoToolable<te::Clip*>* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: SliceToolState<te::Clip*>(toolable, category)
	{
	}

	~TrackListSliceToolState() override = default;

protected:
	void slice() override;

private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListSliceToolState)
};


#pragma once

#include <JuceHeader.h>
#include "DeleteToolState.h"

namespace te = tracktion;

class MidiClipDeleteToolState : public DeleteToolState
{
public:
	MidiClipDeleteToolState(MidiClipToolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: DeleteToolState(toolable, category)
	{
	}

	~MidiClipDeleteToolState() override = default;

protected:
	void doDelete() override;
private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiClipDeleteToolState)
};
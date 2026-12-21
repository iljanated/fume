#pragma once

#include <JuceHeader.h>
#include "MoveToolState.h"

namespace te = tracktion;

class MidiClipMoveToolState : public MoveToolState
{
public:
	MidiClipMoveToolState(MidiClipToolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: MoveToolState(toolable, category)
	{
	}

	~MidiClipMoveToolState() override = default;

protected:

	void move(juce::Point<int> delta) override;
private:

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiClipMoveToolState)
};
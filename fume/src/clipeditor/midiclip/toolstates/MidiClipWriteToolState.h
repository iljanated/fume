#pragma once

#include <JuceHeader.h>
#include "WriteToolState.h"

namespace te = tracktion;

class MidiClipWriteToolState : public WriteToolState
{
public:
	MidiClipWriteToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: WriteToolState(toolable, category)
	{
	}

	~MidiClipWriteToolState() override = default;

protected:
	void write() override;
	void resize(const juce::Point<int>& delta) override;
	void endWrite() override;
private:
	double lengthSnappingInterval = 0.0625;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiClipWriteToolState)
};
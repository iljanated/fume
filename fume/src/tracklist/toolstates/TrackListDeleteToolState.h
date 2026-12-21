#pragma once

#include <JuceHeader.h>
#include "DeleteToolState.h"

class TrackListComponent;

namespace te = tracktion;

class TrackListDeleteToolState : public DeleteToolState
{
public:
	TrackListDeleteToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: DeleteToolState(toolable, category)
	{
	}

	~TrackListDeleteToolState() override = default;

protected:
	void doDelete() override
	{
		auto& uiContext = toolable->getUIContext();
		auto& selectionManager = uiContext.selectionManager;
		selectionManager.deleteSelected();
	}
private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListDeleteToolState)
};
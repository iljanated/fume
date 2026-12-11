#pragma once

#include <JuceHeader.h>
#include "TrackListLassoingToolState.h"

namespace te = tracktion;

class TrackListGlueToolState : public TrackListLassoingToolState, public juce::ChangeListener
{
public:
	TrackListGlueToolState(TrackListComponent* component);

	~TrackListGlueToolState() override;

	void changeListenerCallback(ChangeBroadcaster* broadcaster) override;

	void onEnterState() override {}

	void onExitState() override {}

	bool canHandle(const juce::KeyPress& key) override;

	bool keyPressed(const juce::KeyPress& key) override;

	bool keyStateChanged(bool isKeyDown) override;

private:
	void glue();

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListGlueToolState)
};


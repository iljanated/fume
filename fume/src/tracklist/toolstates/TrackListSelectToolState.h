#pragma once

#include <JuceHeader.h>
#include "TrackListLassoingToolState.h"

namespace te = tracktion;

class TrackListSelectToolState : public TrackListLassoingToolState, public juce::ChangeListener
{
public:
	TrackListSelectToolState(TrackListComponent* component);

	~TrackListSelectToolState() override;

	void changeListenerCallback(ChangeBroadcaster* broadcaster) override;

	void onEnterState() override {}

	void onExitState() override {}

	bool canHandle(const juce::KeyPress& key) override;

	bool keyPressed(const juce::KeyPress& key) override;

	bool keyStateChanged(bool isKeyDown) override;

private:

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListSelectToolState)
};


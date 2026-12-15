#pragma once

#include <JuceHeader.h>
#include "TrackListToolState.h"

class TrackListComponent;

namespace te = tracktion;

class TrackListResizeToolState : public TrackListToolState
{
public:
	TrackListResizeToolState(TrackListComponent* component);

	~TrackListResizeToolState() override = default;

	void onEnterState() override;

	void onExitState() override;

	bool canHandle(const juce::KeyPress& key) override;

	bool keyPressed(const juce::KeyPress& key) override;

	bool keyStateChanged(bool isKeyDown) override;

private:

	void resizeClips(juce::Point<int> delta);

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListResizeToolState)
};
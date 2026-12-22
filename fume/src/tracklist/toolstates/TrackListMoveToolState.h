#pragma once

#include <JuceHeader.h>
#include "MoveToolState.h"

class TrackListComponent;

namespace te = tracktion;

class TrackListMoveToolState : public MoveToolState
{
public:
	TrackListMoveToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: MoveToolState(toolable, category)
	{

	}

	~TrackListMoveToolState() override = default;

protected:
	void move(juce::Point<int> delta) override
	{
		auto uiContext = toolable->getUIContext();
		auto& undoManager = uiContext.extendedEdit.getUndoManager();

		auto& edit = uiContext.extendedEdit.getEdit();
		auto& selectionManager = uiContext.selectionManager;
		auto selectedClips = selectionManager.getItemsOfType<te::Clip>();

		if (selectedClips.isEmpty())
		{
			return;
		}

		for (auto* clip : selectedClips)
		{
			if (delta.getX() != 0)
			{
				auto range = clip->getEditTimeRange();

				auto timeOffset = te::TimeDuration::fromSeconds(0.0001);

				auto const snapType = toolable->getCursorSnapType();
				auto& tempoSequence = uiContext.extendedEdit.getTempoSequence();

				if (delta.getX() > 0)
				{

					auto newStart = snapType.roundTimeUp(range.getStart() + timeOffset, tempoSequence, false);
					clip->setStart(newStart, false, true);
				}
				else
				{
					auto newStart = snapType.roundTimeDown(range.getStart() - timeOffset, tempoSequence, false);
					clip->setStart(newStart, false, true);
				}
			}

			if (delta.getY() != 0)
			{
				auto clipTracks = te::getClipTracks(edit);

				auto clipTrackIndex = std::distance(clipTracks.begin(), std::find(clipTracks.begin(), clipTracks.end(), clip->getTrack()));

				// > 3 avoids arrangetrack etc
				if ((delta.getY() < 0 && clipTrackIndex > 3) || (delta.getY() > 0 && clipTrackIndex < clipTracks.size() - 1))
				{
					auto targetTrack = clipTracks[clipTrackIndex + delta.getY()];
					clip->moveTo(*targetTrack);
				}
			}
		}
	}

private:

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListMoveToolState)
};
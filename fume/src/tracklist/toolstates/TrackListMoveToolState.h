#pragma once

#include <JuceHeader.h>
#include "MoveToolState.h"

class TrackListComponent;

namespace te = tracktion;

class TrackListMoveToolState : public MoveToolState<te::Clip*>
{
public:
	TrackListMoveToolState(TrackListComponent* component)
		: MoveToolState(component, FumeIDs::TrackListMoveToolState)
	{

	}

	~TrackListMoveToolState() override = default;

protected:
	void move(juce::Point<int> delta) override
	{
		auto component = dynamic_cast<TrackListComponent*>(toolable);

		if (component == nullptr)
		{
			return;
		}

		auto uiContext = component->getUIContext();
		auto& undoManager = uiContext.extendedEdit.getUndoManager();

		auto& edit = uiContext.extendedEdit.getEdit();
		auto& selectionManager = component->getUIContext().selectionManager;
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

				auto& snapType = component->getSnapType();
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
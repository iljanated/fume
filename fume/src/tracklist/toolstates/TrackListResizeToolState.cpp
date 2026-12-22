#include "TrackListResizeToolState.h"

void TrackListResizeToolState::resize(const juce::Point<int>& delta)
{
	auto uiContext = toolable->getUIContext();
	auto& undoManager = uiContext.extendedEdit.getUndoManager();
	auto& edit = uiContext.extendedEdit.getEdit();
	auto& selectionManager = uiContext.selectionManager;
	auto selectedClips = selectionManager.getItemsOfType<te::Clip>();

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

				auto newEnd = snapType.roundTimeUp(range.getEnd() + timeOffset, tempoSequence, false);
				clip->setEnd(newEnd, true);
			}
			else
			{
				auto newEnd = snapType.roundTimeDown(range.getEnd() - timeOffset, tempoSequence, false);
				if (newEnd > range.getStart() + timeOffset)
				{
					clip->setEnd(newEnd, true);
				}
			}
		}
	}
}

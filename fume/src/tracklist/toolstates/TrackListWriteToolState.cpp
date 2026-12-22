#include "TrackListWriteToolState.h"

void TrackListWriteToolState::write()
{
	auto trackListToolable = static_cast<TrackListToolable*>(toolable);
	auto uiContext = toolable->getUIContext();
	auto& extendedEdit = uiContext.extendedEdit;
	auto& tempoSequence = extendedEdit.getTempoSequence();

	auto startBeat = tempoSequence.timeToBeats(te::TimePosition::fromSeconds(extendedEdit.getCursorX()));
	auto endBeat = te::BeatPosition::fromBeats(startBeat.inBeats() + 4.0);

	auto trackIndex = (int)extendedEdit.getCursorY();
	auto track = trackListToolable->getTrackAt(trackIndex);
	auto& selectionManager = uiContext.selectionManager;

	auto midiClip = track->insertMIDIClip(tempoSequence.toTime({ startBeat, endBeat }), &selectionManager);

	extendedEdit.setCursorX(tempoSequence.beatsToTime(endBeat).inSeconds());
}

void TrackListWriteToolState::resize(const juce::Point<int>& delta)
{
	if (delta.getX() < 0)
	{
		auto uiContext = toolable->getUIContext();
		auto& extendedEdit = uiContext.extendedEdit;
		auto& tempoSequence = extendedEdit.getTempoSequence();
		auto const snapType = toolable->getCursorSnapType();

		auto& selectionManager = uiContext.selectionManager;

		for (auto* selectable : selectionManager.getSelectedObjects())
		{
			if (auto* midiClip = dynamic_cast<tracktion_engine::MidiClip*> (selectable))
			{
				auto startTime = tempoSequence.beatsToTime(midiClip->getStartBeat());
				auto endTime = tempoSequence.beatsToTime(midiClip->getEndBeat());

				auto newEndTime = snapType.roundTimeDown(endTime - te::TimeDuration::fromSeconds(0.0001), tempoSequence);

				if (newEndTime <= startTime)
				{
					DBG("Cannot shrink clip below snapping interval");
					continue;
				}

				midiClip->setEnd(newEndTime,false);

				extendedEdit.setCursorX(newEndTime.inSeconds());
			}
		}
	}
	else if (delta.getX() > 0)
	{
		auto uiContext = toolable->getUIContext();
		auto& extendedEdit = uiContext.extendedEdit;
		auto& tempoSequence = extendedEdit.getTempoSequence();
		auto const snapType = toolable->getCursorSnapType();


		auto& selectionManager = uiContext.selectionManager;

		for (auto* selectable : selectionManager.getSelectedObjects())
		{
			if (auto* midiClip = dynamic_cast<tracktion_engine::MidiClip*> (selectable))
			{
				auto endTime = tempoSequence.beatsToTime(midiClip->getEndBeat());

				auto newEndTime = snapType.roundTimeUp(endTime + te::TimeDuration::fromSeconds(0.0001), tempoSequence);

				midiClip->setEnd(newEndTime, false);

				extendedEdit.setCursorX(newEndTime.inSeconds());
			}
		}
	}
}

void TrackListWriteToolState::endWrite()
{
	auto uiContext = toolable->getUIContext();
	auto& extendedEdit = uiContext.extendedEdit;

	double endBeat = -1.0;

	auto& selectionManager = uiContext.selectionManager;
	for (auto* selectable : selectionManager.getSelectedObjects())
	{
		if (auto* midiClip = dynamic_cast<tracktion_engine::MidiClip*> (selectable))
		{
			endBeat = midiClip->getEndBeat().inBeats();
			break;
		}
	}

	if (endBeat >= 0.0)
	{
		auto& tempoSequence = extendedEdit.getTempoSequence();
		auto const snapType = toolable->getCursorSnapType();

		auto endTimePosition = tempoSequence.toTime(te::BeatPosition::fromBeats(endBeat));
		auto nextTimePosition = snapType.roundTimeUp(endTimePosition, tempoSequence);

		extendedEdit.setCursorX(nextTimePosition.inSeconds());
	}
}
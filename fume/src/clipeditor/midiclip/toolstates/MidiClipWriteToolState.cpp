#include "MidiClipWriteToolState.h"

void MidiClipWriteToolState::write()
{
	auto midiClipToolable = static_cast<MidiClipToolable*>(toolable);
	auto& extendedMidiClip = midiClipToolable->getUIMidiClipContext().extendedMidiClip;

	auto& uiContext = toolable->getUIContext();
	auto& undoManager = uiContext.extendedEdit.getUndoManager();
	auto clipStartBeat = extendedMidiClip.getClip().getStartBeat();
	auto& tempoSequence = uiContext.extendedEdit.getTempoSequence();

	auto startBeat = te::BeatPosition::fromBeats(tempoSequence.timeToBeats(te::TimePosition::fromSeconds(extendedMidiClip.getCursorX())).inBeats() - clipStartBeat.inBeats());

	if (startBeat.inBeats() < 0 || startBeat.inBeats() > extendedMidiClip.getClip().getLengthInBeats().inBeats())
	{
		DBG("Cannot write note before start of clip");
		return;
	}
	
	auto duration = te::BeatDuration::fromBeats(extendedMidiClip.getNoteLength());
	auto noteNumber = 127 - static_cast<int>(extendedMidiClip.getCursorY());
	int velocity = extendedMidiClip.getNoteVelocity();

	auto& sequence = extendedMidiClip.getClip().getSequence();

	auto* note = sequence.addNote(noteNumber, startBeat, duration, velocity, 0, &undoManager);

	auto& selectedEvents = midiClipToolable->clearSelectedEvents();
	selectedEvents.addSelectedEvent(note, true);
}

void MidiClipWriteToolState::resize(const juce::Point<int>& delta)
{
	auto midiClipToolable = static_cast<MidiClipToolable*>(toolable);
	auto& extendedMidiClip = midiClipToolable->getUIMidiClipContext().extendedMidiClip;
	auto& uiContext = toolable->getUIContext();
	auto& undoManager = uiContext.extendedEdit.getUndoManager();

	auto selectedNotes = midiClipToolable->getSelectedEvents().getSelectedNotes();

	if(delta.getX() < 0){
		
		for (auto* note : selectedNotes)
		{
			auto startBeat = note->getStartBeat();
			auto endBeat = note->getEndBeat();
			if (note->getLengthBeats().inBeats() <= lengthSnappingInterval)
			{
				DBG("Cannot shrink note below snapping interval");
				continue;
			}
			auto newEndBeat = te::BeatPosition::fromBeats(endBeat.inBeats() - lengthSnappingInterval);
			auto newLength = newEndBeat - startBeat;
			note->setStartAndLength(startBeat, newLength, &undoManager);
			extendedMidiClip.setNoteLength(newLength.inBeats());
			
		}
	}else if (delta.getX() > 0)
	{
		for (auto* note : selectedNotes)
		{
			auto startBeat = note->getStartBeat();
			auto endBeat = note->getEndBeat();
			auto newEndBeat = te::BeatPosition::fromBeats(endBeat.inBeats() + lengthSnappingInterval);
			auto newLength = newEndBeat - startBeat;
			note->setStartAndLength(startBeat, newLength, &undoManager);
			extendedMidiClip.setNoteLength(newLength.inBeats());
		}
	}
}

void MidiClipWriteToolState::endWrite()
{
	auto midiClipToolable = static_cast<MidiClipToolable*>(toolable);
	auto& extendedMidiClip = midiClipToolable->getUIMidiClipContext().extendedMidiClip;
	auto& uiContext = toolable->getUIContext();
	auto& undoManager = uiContext.extendedEdit.getUndoManager();

	auto selectedNotes = midiClipToolable->getSelectedEvents().getSelectedNotes();

	if (selectedNotes.size() > 0)
	{
		auto* note = selectedNotes.getFirst();
			
		// move cursor

		auto timePosition = note->getEditEndTime(extendedMidiClip.getClip());

		auto& tempoSequence = uiContext.extendedEdit.getTempoSequence();
		auto snapType = te::TimecodeSnapType(te::TimecodeType::barsBeats, extendedMidiClip.getNextSnapLevel());
			
		auto timeOffset = te::TimeDuration::fromSeconds(0.0001);

		auto nextTime = snapType.roundTimeUp(timePosition + timeOffset, tempoSequence, extendedMidiClip.getCursorSnapUseTriplet());
		extendedMidiClip.setCursorX(nextTime.inSeconds());
	}
}
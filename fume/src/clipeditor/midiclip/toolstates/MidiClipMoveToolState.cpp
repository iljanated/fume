#include "MidiClipMoveToolState.h"

void MidiClipMoveToolState::move(juce::Point<int> delta)
{
	auto midiClipToolable = static_cast<MidiClipToolable*>(toolable);
	auto uiContext = midiClipToolable->getUIContext();
	auto uiMidiClipContext = midiClipToolable->getUIMidiClipContext();
	auto& undoManager = uiContext.extendedEdit.getUndoManager();
	auto& selectedNotes = midiClipToolable->getSelectedEvents().getSelectedNotes();
	for (auto* note : selectedNotes)
	{
		if (delta.x != 0)
		{
			auto length = note->getLengthBeats();
			auto newStart = note->getStartBeat() + te::BeatDuration::fromBeats(delta.getX() * 0.125);

			auto& clip = uiMidiClipContext.extendedMidiClip.getClip();
			if (newStart.inBeats() >= 0)
			{
				note->setStartAndLength(newStart, length, &undoManager);
			}
		}

		if (delta.getY() != 0)
		{
			auto newPitch = note->getNoteNumber() + delta.getY();
			if (newPitch >= 0 && newPitch <= 127)
			{
				note->setNoteNumber(newPitch, &undoManager);
			}
		}
	}
}

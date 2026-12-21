#include "MidiClipDeleteToolState.h"

void MidiClipDeleteToolState::doDelete()
{
	auto midiClipToolable = static_cast<MidiClipToolable*>(toolable);
	auto uiMidiClipContext = midiClipToolable->getUIMidiClipContext();
	
	auto& selectedEvents = midiClipToolable->getSelectedEvents();

	auto& uiContext = midiClipToolable->getUIContext();
	auto& undoManager = uiContext.extendedEdit.getUndoManager();

	auto& clip = uiMidiClipContext.extendedMidiClip.getClip();

	auto notesToDelete = selectedEvents.getSelectedNotes();

	for (auto* note : notesToDelete)
	{
		clip.getSequence().removeNote(*note, &undoManager);
	}

	midiClipToolable->clearSelectedEvents();
}

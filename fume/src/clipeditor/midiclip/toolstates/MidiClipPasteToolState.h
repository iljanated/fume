#pragma once

#include <JuceHeader.h>
#include "PasteToolState.h"

namespace te = tracktion;

class MidiClipPasteToolState : public PasteToolState
{
public:
	MidiClipPasteToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: PasteToolState(toolable, category)
	{
	}

	~MidiClipPasteToolState() override = default;

protected:
	void paste() override
	{
		auto* clipboard = te::Clipboard::getInstance();
		if (clipboard == nullptr || clipboard->isEmpty())
		{
			DBG("Clipboard is empty, nothing to paste");
			return;
		}

		auto* notesContent = clipboard->getContentWithType<te::Clipboard::MIDIEvents>();

		if (notesContent->notes.empty())
		{
			DBG("Clipboard has no notes to paste");
			return;
		}

		
		auto midiClipToolable = static_cast<MidiClipToolable*>(toolable);
		auto uiMidiClipContext = midiClipToolable->getUIMidiClipContext();
		auto& extendedMidiClip = uiMidiClipContext.extendedMidiClip;
		auto undoManager = extendedMidiClip.getUndoManager();
		
		auto cursorPosition = toolable->getCursorPosition();
		auto timePosition = te::TimePosition::fromSeconds(cursorPosition.x);
		
		auto& clip = extendedMidiClip.getClip();

		auto snap = [](te::BeatPosition beats) { return beats; }; // replace with your grid-snap lambda

		auto [pastedNotes, pastedControllers] = notesContent->pasteIntoClip(
			clip,
			{},
			{},
			timePosition,
			snap,
			0);

		auto firstNote = pastedNotes[0];
		int pitchOffset = firstNote->getNoteNumber() - (127 - cursorPosition.y);

		for (auto& note : pastedNotes)
		{
			note->setNoteNumber(note->getNoteNumber() - pitchOffset, undoManager);
		}

		auto& selectedEvents = midiClipToolable->clearSelectedEvents();
		for (auto* note : pastedNotes)
		{
			DBG("Pasted note: " << note->getNoteNumber() << " at beat: " << note->getStartBeat().inBeats());
			selectedEvents.addSelectedEvent(note, true);
		}
		uiMidiClipContext.selectionManager.selectOnly(&selectedEvents);
	}
private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiClipPasteToolState)
};
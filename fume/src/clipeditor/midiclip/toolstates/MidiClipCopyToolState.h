#pragma once

#include <JuceHeader.h>
#include "CopyToolState.h"

namespace te = tracktion;

class MidiClipCopyToolState : public CopyToolState
{
public:
	MidiClipCopyToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: CopyToolState(toolable, category)
	{
	}

	~MidiClipCopyToolState() override = default;

protected:
	void copy() override
	{
		auto midiClipToolable = static_cast<MidiClipToolable*>(toolable);
		auto uiContext = midiClipToolable->getUIContext();
		auto uiMidiClipContext = midiClipToolable->getUIMidiClipContext();
		auto& selectedNotes = midiClipToolable->getSelectedEvents().getSelectedNotes();

		auto notesContent = std::make_unique<te::Clipboard::MIDIEvents>();

		for (auto* note : selectedNotes)
		{
			notesContent->notes.emplace_back(note->state.createCopy());
		}

		if (auto* clipboard = te::Clipboard::getInstance())
		{
			clipboard->setContent(std::move(notesContent));
			DBG("Copied selected notes");
		}
		else
		{
			DBG("Failed to access clipboard");
		}
		
	}
private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiClipCopyToolState)
};
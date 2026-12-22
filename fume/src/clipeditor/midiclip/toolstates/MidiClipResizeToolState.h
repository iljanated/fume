#pragma once

#include <JuceHeader.h>
#include "ResizeToolState.h"
namespace te = tracktion;

class MidiClipResizeToolState : public ResizeToolState
{
public:
	MidiClipResizeToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ResizeToolState(toolable, category)
	{
	}

	~MidiClipResizeToolState() override = default;

protected:
	void resize(const juce::Point<int>& delta)
	{
		auto midiClipToolable = static_cast<MidiClipToolable*>(toolable);
		auto uiContext = midiClipToolable->getUIContext();
		auto uiMidiClipContext = midiClipToolable->getUIMidiClipContext();
		auto& undoManager = uiContext.extendedEdit.getUndoManager();
		auto& selectedNotes = midiClipToolable->getSelectedEvents().getSelectedNotes();
		
		for (auto* note : selectedNotes)
		{
			if (delta.getX()!= 0)
			{
				auto length = note->getLengthBeats();
				auto newLength = length + te::BeatDuration::fromBeats(delta.getX() * 0.125);

				if (newLength.inBeats() >= 0)
				{
					note->setStartAndLength(note->getStartBeat(), newLength, &undoManager);
				}
			}

			if (delta.getY() != 0)
			{
				auto velocity = note->getVelocity() + delta.getY();
				if (velocity >= 0 && velocity <= 127)
				{
					note->setVelocity(velocity, &undoManager);
				}
			}
		}
	}


private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiClipResizeToolState)
};
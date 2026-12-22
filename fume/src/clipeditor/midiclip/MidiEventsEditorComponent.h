#pragma once

#include <JuceHeader.h>
#include "UIMidiClipContext.h"
#include "ToolState.h"
#include "MidiEventsEditorCursorComponent.h"

class MidiEventsEditorComponent
    : public juce::Component,
    private juce::ValueTree::Listener,
    public juce::ChangeListener,
	private juce::Timer,
	public MidiClipToolable
{
public:
    MidiEventsEditorComponent(fumeUI::UIMidiClipContext& context, juce::Viewport& v);
    ~MidiEventsEditorComponent();

	enum ColourIds
	{
		gridColourId = 0x2001001,
		blackNoteGridColourId = 0x2001002,
		outsideGridColourId = 0x2001003,
		gridlineColourId = 0x2001004,
		whiteNoteColourId = 0x2001005,
		blackNoteColourId = 0x2001006
	};

    void paint(juce::Graphics& g) override;
    void resized() override;

	void changeListenerCallback(juce::ChangeBroadcaster* source) override;

	bool keyPressed(const juce::KeyPress& key) override
	{
		if (toolStateManager.keyPressed(key))
		{
			return true;
		}

		if (cursorComponent.keyPressed(key))
		{
			return true;
		}
		return false;
	}

	bool keyStateChanged(bool isKeyDown) override
	{
		if (toolStateManager.keyStateChanged(isKeyDown))
		{
			return true;
		}
		return false;
	}


	juce::Point<float> getZoom() const override
	{
		auto& extendedMidiClip = uiContext.extendedMidiClip;
		return juce::Point<float>(extendedMidiClip.getZoomX(), extendedMidiClip.getZoomY());
	}

	void setZoom(const juce::Point<float>& zoom) override
	{
		auto& extendedMidiClip = uiContext.extendedMidiClip;
		extendedMidiClip.setZoomX(zoom.getX());
		extendedMidiClip.setZoomY(zoom.getY());
	}

	juce::Point<double> getCursorPosition() const override
	{
		auto& extendedMidiClip = uiContext.extendedMidiClip;
		return juce::Point<double>(extendedMidiClip.getCursorX(), extendedMidiClip.getCursorY());
	}

	te::engine::TimecodeSnapType getCursorSnapType() const override
	{
		auto& extendedMidiClip = uiContext.extendedMidiClip;
		auto const snapType = te::TimecodeSnapType(te::TimecodeType::barsBeats, extendedMidiClip.getCursorSnapLevel());
		return snapType;
	}

	juce::Point<int> cursorToPixelPosition(juce::Point<double>& cursorPosition) override
	{
		auto& extendedMidiClip = uiContext.extendedMidiClip;
		auto secondsPerPixel = extendedMidiClip.getSecondsPerPixel();
		auto noteHeight = extendedMidiClip.getNoteHeight();
		return juce::Point<int>(static_cast<int>(cursorPosition.getX() / secondsPerPixel), static_cast<int>(cursorPosition.getY() * noteHeight));
	}

	void moveLassoPosition(juce::Point<double>& cursorPosition, juce::Point<int> delta) override
	{
		auto deltaX = delta.getX();

		if (deltaX != 0)
		{
			auto& extendedEdit = uiContext.extendedEdit;
			auto& extendedMidiClip = uiContext.extendedMidiClip;


			auto timePosition = te::TimePosition::fromSeconds(cursorPosition.getX());
			auto timeOffset = te::TimeDuration::fromSeconds(0.0001);

			auto const snapType = getCursorSnapType();
			auto& tempoSequence = extendedEdit.getTempoSequence();

			auto newX = cursorPosition.getX();

			if (deltaX > 0)
			{
				newX = snapType.roundTimeUp(timePosition + timeOffset, tempoSequence).inSeconds();
			}
			else
			{
				newX = snapType.roundTimeDown(timePosition - timeOffset, tempoSequence).inSeconds();
			}

			cursorPosition.setX(std::clamp(newX, 0.0, extendedEdit.getEdit().getMaximumLength().inSeconds()));

			extendedEdit.setCursorX(cursorPosition.getX());
		}

		cursorPosition.setY(std::clamp(cursorPosition.getY() + delta.getY(), 0.0, 127.0));
	}

	juce::Component* getLassoParentComponent() override
	{
		return this;
	}

	int getRowHeight() const override
	{
		return uiContext.extendedMidiClip.getNoteHeight();
	}

	te::MidiNote* findItemAtCursorPosition() override
	{
		auto& extendedMidiClip = uiContext.extendedMidiClip;
		auto& clip = extendedMidiClip.getClip();
		auto& sequence = clip.getSequence();
		auto& tempoSequence = uiContext.extendedEdit.getTempoSequence();

		auto range = clip.getEditTimeRange();

		for (auto* note : sequence.getNotes())
		{
			if (note->getNoteNumber() == 127.0 - static_cast<int>(extendedMidiClip.getCursorY()))
			{
				auto noteStart = range.getStart().inSeconds() + tempoSequence.beatsToTime(note->getStartBeat()).inSeconds();
				auto noteEnd = range.getStart().inSeconds() + tempoSequence.beatsToTime(note->getEndBeat()).inSeconds();
				if (extendedMidiClip.getCursorX() >= noteStart && extendedMidiClip.getCursorX() <= noteEnd)
				{
					return note;
				}
			}
		}
		return nullptr;
	}

	fumeUI::UIMidiClipContext& getUIMidiClipContext() override
	{
		return uiContext;
	}


	te::SelectedMidiEvents& getSelectedEvents() { return *selectedEvents; }
	
	void findLassoItemsInArea(Array<te::MidiNote*>& itemsFound, const Rectangle<int>& area);
	void lassoSelectionChanged(SelectedItemSet<te::MidiNote*>& newSelection);

	fumeUI::UIMidiClipContext& getUIContext() { return uiContext; }
	void showCursor(bool visible) { cursorComponent.setVisible(visible); }

	te::SelectedMidiEvents& clearSelectedEvents();
    
private:
	juce::Viewport& viewport;
	Helpers::AsyncResizer asyncResizer{ *this };
	fumeUI::UIMidiClipContext& uiContext;
	juce::ValueTree state;
	te::TimePosition transportPosition;
	ToolStateManager toolStateManager;
	std::unique_ptr<te::SelectedMidiEvents> selectedEvents;
	MidiEventsEditorCursorComponent cursorComponent{ uiContext };
	
    void valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged, const juce::Identifier& property) override;
    void valueTreeChildAdded(juce::ValueTree& parentTree, juce::ValueTree& childWhichHasBeenAdded) override;
    void valueTreeChildRemoved(juce::ValueTree& parentTree, juce::ValueTree& childWhichHasBeenRemoved, int index) override;
    void valueTreeChildOrderChanged(juce::ValueTree& parentTree, int oldIndex, int newIndex) override;
    void valueTreeParentChanged(juce::ValueTree& treeWhoseParentHasChanged) override;

	void timerCallback() override;
	void updateCurrentPositionMarker();
	
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiEventsEditorComponent)
};

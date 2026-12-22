#pragma once

#include <JuceHeader.h>
#include "Utilities.h"

class ExtendedMidiClip
{
public:
	ExtendedMidiClip(te::MidiClip* c);

	te::MidiClip& getClip() const { return *clip; }

	juce::ValueTree getState() const { return clip->state; }

	juce::UndoManager* getUndoManager() noexcept
	{
		return clip->getUndoManager();
	}

	float getZoomX() const { return zoomX; }
	void setZoomX(float newZoomX) {
		secondsPerPixel = fumeUI::midiEditorSecondsPerPixel / newZoomX;
		calculateGridSnapType();
		zoomX.setValue(newZoomX, nullptr);
	}

	float getZoomY() const { return zoomY; }
	void setZoomY(float newZoomY) {
		noteHeight = static_cast<int>(fumeUI::midiEditorNoteHeight * newZoomY);
		zoomY.setValue(newZoomY, nullptr);
	}

	float getScrollX() const { return scrollX; }
	void setScrollX(float newScrollX) { scrollX.setValue(newScrollX, nullptr); }

	float getScrollY() const { return scrollY; }
	void setScrollY(float newScrollY) { scrollY.setValue(newScrollY, nullptr); }

	double getCursorX() const { return cursorX; }
	void setCursorX(double newCursorX) { cursorX.setValue(newCursorX, nullptr); }

	double getCursorY() const { return cursorY; }
	void setCursorY(double newCursorY) { cursorY.setValue(newCursorY, nullptr); }

	double getNoteLength() const { return noteLength; }
	void setNoteLength(double newNoteLength) { noteLength.setValue(newNoteLength, nullptr); }

	int getNoteVelocity() const { return noteVelocity; }
	void setNoteVelocity(int newNoteVelocity) { noteVelocity.setValue(newNoteVelocity, nullptr); }

	int getCursorSnapLevel() const { return cursorSnapLevel; }
	void setCursorSnapLevel(int newCursorSnapLevel) { cursorSnapLevel.setValue(newCursorSnapLevel, nullptr); }

	bool getCursorSnapUseTriplet() const { return cursorSnapUseTriplet; }
	void setCursorSnapUseTriplet(bool newCursorSnapUseTriplet) { cursorSnapUseTriplet.setValue(newCursorSnapUseTriplet, nullptr); }

	int getNextSnapLevel() const { return nextSnapLevel; }
	void setNextSnapLevel(int newNextSnapLevel) { nextSnapLevel.setValue(newNextSnapLevel, nullptr); }

	bool  getNextSnapUseTriplet() const { return nextSnapUseTriplet; }
	void setNextSnapUseTriplet(bool newNextSnapUseTriplet) { nextSnapUseTriplet.setValue(newNextSnapUseTriplet, nullptr); }

	double getSecondsPerPixel() const { return secondsPerPixel; }
	int getNoteHeight() const { return noteHeight; }

	te::engine::TimecodeSnapType getGridSnapType() const { return gridSnapType; }

private:
	te::MidiClip::Ptr clip;
	
	juce::CachedValue<float> zoomX;
	juce::CachedValue<float> zoomY;
	juce::CachedValue<float> scrollX;
	juce::CachedValue<float> scrollY;
	juce::CachedValue<double> cursorX;
	juce::CachedValue<double> cursorY;
	juce::CachedValue<double> noteLength;
	juce::CachedValue<int> noteVelocity;
	juce::CachedValue<int> cursorSnapLevel;
	juce::CachedValue<bool> cursorSnapUseTriplet;
	juce::CachedValue<int> nextSnapLevel;
	juce::CachedValue<bool> nextSnapUseTriplet;

	double secondsPerPixel = fumeUI::midiEditorSecondsPerPixel;
	int noteHeight = static_cast<int>(fumeUI::midiEditorNoteHeight);
	te::engine::TimecodeSnapType gridSnapType{ te::engine::TimecodeType::barsBeats, 1 };

	void calculateGridSnapType();

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ExtendedMidiClip)
};
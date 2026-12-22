#pragma once

#include <JuceHeader.h>
#include "UIMidiClipContext.h"

namespace te = tracktion;

class VelocitiesComponent : public juce::Component, public juce::ChangeListener, public juce::ValueTree::Listener
{
public:
	VelocitiesComponent(fumeUI::UIMidiClipContext& context) : uiContext(context), state(uiContext.extendedMidiClip.getState())
	{
        setColour(gridColourId, juce::Colours::lightgrey);
        setColour(blackNoteGridColourId, juce::Colours::lightgrey.darker(0.1));
        setColour(outsideGridColourId, juce::Colours::darkgrey.withAlpha(0.2f));
        setColour(gridlineColourId, juce::Colours::lightgrey.darker(0.2));
        setColour(whiteNoteColourId, juce::Colours::white);
        setColour(blackNoteColourId, juce::Colours::black);


		uiContext.selectionManager.addChangeListener(this);

        state.addListener(this);
	}
	
    ~VelocitiesComponent() override
    {
		state.removeListener(this);
		uiContext.selectionManager.removeChangeListener(this);
        if (selectedEvents != nullptr)
        {
            selectedEvents->removeChangeListener(this);
        }
    }
	
    enum ColourIds
    {
        gridColourId = 0x2001001,
        blackNoteGridColourId = 0x2001002,
        outsideGridColourId = 0x2001003,
        gridlineColourId = 0x2001004,
        whiteNoteColourId = 0x2001005,
        blackNoteColourId = 0x2001006
    };

	void valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged, const juce::Identifier& property) override
	{
        repaint();
	}

	void valueTreeChildAdded(juce::ValueTree& parentTree, juce::ValueTree& childWhichHasBeenAdded) override
	{
		repaint();
	}

	void valueTreeChildRemoved(juce::ValueTree& parentTree, juce::ValueTree& childWhichHasBeenRemoved, int index) override
	{
		repaint();
	}

	void changeListenerCallback(juce::ChangeBroadcaster* source) override
	{
		DBG("VelocitiesComponent::changeListenerCallback");
		if (source == &uiContext.selectionManager)
		{
            auto newSelectedEvents = uiContext.selectionManager.getFirstItemOfType<te::SelectedMidiEvents>();
			if (newSelectedEvents != selectedEvents)
			{
				if (selectedEvents != nullptr)
				{
					selectedEvents->removeChangeListener(this);
				}
				selectedEvents = newSelectedEvents;
				if (selectedEvents != nullptr)
				{
					selectedEvents->addChangeListener(this);
				}
				repaint();
			}
		}
		else if (source == selectedEvents)
		{
			repaint();
		}
	}

    void paint(juce::Graphics& g) override
	{
        auto& extendedMidiClip = uiContext.extendedMidiClip;
        auto& clip = extendedMidiClip.getClip();
        auto gridSnapType = extendedMidiClip.getGridSnapType();

        auto secondsPerPixel = extendedMidiClip.getSecondsPerPixel();
        
        auto clipTimeRange = clip.getEditTimeRange();
        auto clipStart = clipTimeRange.getStart().inSeconds();
        auto clipEnd = clipTimeRange.getEnd().inSeconds();

		auto localBounds = getLocalBounds();

        // boundaries

        auto minX = 0;
        auto maxX = localBounds.getWidth();
        auto minY = 0;
        auto maxY = localBounds.getHeight();

        // draw background

        g.fillAll(findColour(gridColourId));

        // draw grid

        juce::Path gridPath;
        juce::Path beatGridPath;
        juce::Path barPath;

        auto& tempoSequence = uiContext.extendedEdit.getTempoSequence();
        bool useTriplets = false;

        auto gridStartTime = gridSnapType.roundTimeUp(te::TimePosition::fromSeconds(offset * secondsPerPixel), tempoSequence);
        auto gridEndTime = te::TimePosition::fromSeconds((offset + maxX) * secondsPerPixel);

        auto time = gridStartTime;
        auto timeOffset = te::TimeDuration::fromSeconds(0.0001);
        auto fractionalMargin = 0.001;
        while (time < gridEndTime)
        {
            auto x = time.inSeconds() / secondsPerPixel - offset;
            gridPath.startNewSubPath(x, minY);
            gridPath.lineTo(x, maxY);

            auto barsAndBeats = tempoSequence.timeToBarsBeats(time);
            auto fractionalBeats = barsAndBeats.getFractionalBeats().inBeats();

            if (fractionalBeats < fractionalMargin || fractionalBeats > 1.0 - fractionalMargin)
            {
                beatGridPath.startNewSubPath(x, minY);
                beatGridPath.lineTo(x, maxY);

                if (barsAndBeats.getWholeBeats() == 0)
                {
                    barPath.startNewSubPath(x, minY);
                    barPath.lineTo(x, maxY);
                }
            }

            time = gridSnapType.roundTimeUp(time + timeOffset, tempoSequence);
        }

        // draw notes

        juce::Path velocitiesPath;
		juce::Path selectedVelocitiesPath;

        auto& sequence = clip.getSequence();

		auto selectedEvents = uiContext.selectionManager.getFirstItemOfType<te::SelectedMidiEvents>();

        for (auto* note : sequence.getNotes())
        {
            if (note == nullptr) continue;

            auto noteStart = static_cast<float>(clipStart + tempoSequence.beatsToTime(note->getStartBeat()).inSeconds());
			auto velocity = static_cast<float>(note->getVelocity()) / 127.0f * maxY;

            const float x = noteStart / secondsPerPixel - offset;
            
            if (x >= maxX || x < minX)
            {
                continue; // Skip rendering notes outside the visible area
            }
            if(selectedEvents != nullptr && selectedEvents->getSelectedNotes().contains(note))
            {
                selectedVelocitiesPath.startNewSubPath(x, maxY);
                selectedVelocitiesPath.lineTo(x, maxY - velocity);
            }
            else
            {
                velocitiesPath.startNewSubPath(x, maxY);
                velocitiesPath.lineTo(x, maxY - velocity);
            }
        }

        // draw strokes

        g.setColour(juce::Colours::lightgrey.darker(0.2));
        g.strokePath(gridPath, juce::PathStrokeType(1.0f));

        g.setColour(juce::Colours::lightgrey.darker(0.3));
        g.strokePath(beatGridPath, juce::PathStrokeType(1.0f));

        g.setColour(juce::Colours::lightgrey.darker(0.6));
        g.strokePath(barPath, juce::PathStrokeType(1.0f));

        g.setColour(juce::Colours::orange);
        g.strokePath(velocitiesPath, juce::PathStrokeType(2.0f));

        g.setColour(juce::Colours::aqua);
        g.strokePath(selectedVelocitiesPath, juce::PathStrokeType(2.0f));

        // shade outside of clip bounds

        auto clipPixelStart = clipStart / secondsPerPixel - offset;
        auto clipPixelEnd = clipEnd / secondsPerPixel - offset;

        if (clipPixelStart > minX)
        {
            g.setColour(findColour(outsideGridColourId));
            g.fillRect(minX, minY, clipPixelStart - minX, maxY - minY);
        }

        if (clipPixelEnd < maxX)
        {
            g.setColour(findColour(outsideGridColourId));
            g.fillRect(clipPixelEnd, minY, maxX - clipPixelEnd, maxY - minY);
        }
	}

	void setOffset(int newOffset) {
		offset = newOffset;
		repaint();
	}
private:
	fumeUI::UIMidiClipContext& uiContext;
    juce::ValueTree state;
    int offset = 0;
    te::SelectedMidiEvents* selectedEvents = nullptr;
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VelocitiesComponent)
};
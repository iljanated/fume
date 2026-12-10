#pragma once
#include "MidiClipComponent.h"
#include "TrackListComponent.h"

namespace te = tracktion;

MidiClipComponent::MidiClipComponent(te::MidiClip& c, fumeUI::UIContext& context)
	: clip(c), uiContext(context)
{
}

MidiClipComponent::~MidiClipComponent()
{}

te::Clip& MidiClipComponent::getClip()
{
	return clip;
}

void MidiClipComponent::paint(juce::Graphics& g)
{
	bool isSelected = uiContext.selectionManager.isSelected(clip);

    auto localBounds = getLocalBounds();
	auto clipBounds = g.getClipBounds();

    if(isSelected)
	{
		g.setColour(clip.getColour().withMultipliedAlpha(0.5f));
		g.fillRect(localBounds);
		g.setColour(juce::Colours::black);
		g.drawRect(localBounds, 2);
	}
	else
	{
		g.setColour(clip.getColour().withMultipliedAlpha(0.3f));
		g.fillRect(localBounds);
		g.setColour(juce::Colours::black);
		g.drawRect(localBounds);
	}

	float notesMargin = 3.0f;
	float notesHeight = static_cast<float>(localBounds.getHeight()) - 2.0f * notesMargin;

	auto& sequence = clip.getSequence();
	auto noteRange = sequence.getNoteNumberRange();
	// minimum range of 12 notes to avoid too big note height
	noteRange.setEnd(std::max(noteRange.getEnd(), noteRange.getStart() + 12));
	auto noteHeight = notesHeight / (noteRange.getLength() + 1);

	auto beatLength = static_cast<float>(localBounds.getWidth()) / clip.getLengthInBeats().inBeats();
	g.setColour(juce::Colours::black);

	for (auto* note : sequence.getNotes())
	{
		if (note == nullptr) continue;

		const float x = note->getBeatPosition().inBeats() * beatLength;
		const float width = note->getLengthBeats().inBeats() * beatLength;
		const float y = notesMargin + (noteRange.getLength() - (note->getNoteNumber() - noteRange.getStart())) * noteHeight;

		if (x >= clipBounds.getX() + clipBounds.getWidth() || x + width <= clipBounds.getX() || y >= clipBounds.getY() + clipBounds.getHeight() || y + noteHeight <= clipBounds.getY())
		{
			continue; // Skip rendering notes outside the visible area
		}
		
		g.fillRect(static_cast<int>(x), static_cast<int>(y), static_cast<int>(width), static_cast<int>(noteHeight));
	}
}

void MidiClipComponent::resized()
{
}

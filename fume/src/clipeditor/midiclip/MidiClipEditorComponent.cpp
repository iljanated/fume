#pragma once

#include "MidiClipEditorComponent.h"

MidiClipEditorComponent::MidiClipEditorComponent(te::MidiClip* clip, fumeUI::UIContext& context)
	: midiClip(clip),
	uiContext(context, midiClip),
	midiEventsEditorComponent(uiContext, midiEventsViewport),
	pianoRollComponent(uiContext),
	midiClipTimelineComponent(uiContext),
	midiClipOptionsComponent(uiContext),
	velocitiesComponent(uiContext)
{
	setWantsKeyboardFocus(true);
	addAndMakeVisible(pianoRollComponent);
	addAndMakeVisible(midiClipTimelineComponent);
	addAndMakeVisible(midiClipOptionsComponent);
	addAndMakeVisible(velocitiesComponent);
	
	midiEventsEditorComponent.setSize(2024, 1600);
	midiEventsEditorComponent.addComponentListener(this);

	midiEventsViewport.setViewedComponent(&midiEventsEditorComponent, false);
	midiEventsViewport.setViewPosition(midiClip.getScrollX(), midiClip.getScrollY());
	addAndMakeVisible(midiEventsViewport);
}

MidiClipEditorComponent::~MidiClipEditorComponent()
{
}

void MidiClipEditorComponent::resized()
{
	auto localBounds = getLocalBounds();
	midiClipOptionsComponent.setBounds(localBounds.removeFromTop(30));
	auto timelineBounds = localBounds.removeFromTop(fumeUI::midiEditorTimelineHeight);
	timelineBounds.removeFromLeft(fumeUI::midiEditorPianoRollWidth);
	midiClipTimelineComponent.setBounds(timelineBounds);
	pianoRollComponent.setBounds(localBounds.removeFromLeft(fumeUI::midiEditorPianoRollWidth));
	velocitiesComponent.setBounds(localBounds.removeFromBottom(127));
    midiEventsViewport.setBounds(localBounds);
}

void MidiClipEditorComponent::focusGained(FocusChangeType cause) {
	if (midiEventsEditorComponent.getParentComponent() != nullptr && midiEventsEditorComponent.isShowing())
	{
		midiEventsEditorComponent.grabKeyboardFocus();
	}
}

bool MidiClipEditorComponent::keyPressed(const juce::KeyPress& key)
{
	auto keyCode = key.getKeyCode();
	auto modifiers = key.getModifiers();
	auto& inputManager = uiContext.inputManager;

	if (inputManager.validate(keyCode, modifiers, InputAction::NextUp))
	{
		midiClipOptionsComponent.grabKeyboardFocus();
		return true;
	}
	else if (inputManager.validate(keyCode, modifiers, InputAction::NextDown))
	{
		if (midiClipOptionsComponent.hasKeyboardFocus(true))
		{
			midiEventsEditorComponent.grabKeyboardFocus();
			return true;
		}
	}
	return false;
}

te::Clip* MidiClipEditorComponent::getClip()
{
    return &midiClip.getClip();
}

void MidiClipEditorComponent::componentMovedOrResized(juce::Component& component, bool wasMoved, bool wasResized)
{
	if (&component == &midiEventsEditorComponent)
	{
		midiClip.setScrollX(-component.getX());
		midiClip.setScrollY(-component.getY());
		pianoRollComponent.setScrollOffset(-component.getY());
		midiClipTimelineComponent.setOffset(-component.getX());
		velocitiesComponent.setOffset(-component.getX());
	}
}

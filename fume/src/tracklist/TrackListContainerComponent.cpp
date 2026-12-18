#include "TrackListContainerComponent.h"
#pragma once

TrackListContainerComponent::TrackListContainerComponent(fumeUI::UIContext& context)
	: uiContext(context), trackListComponent(context, trackListViewport), trackHeadersComponent(context), timelineComponent(context), optionsComponent(context)
{
	setWantsKeyboardFocus(true);

	addAndMakeVisible(timelineComponent);
	addAndMakeVisible(trackHeadersComponent);
	addAndMakeVisible(optionsComponent);

	trackListComponent.addComponentListener(this);

	trackListViewport.setViewedComponent(&trackListComponent, false);
	addAndMakeVisible(trackListViewport);
}

TrackListContainerComponent::~TrackListContainerComponent()
{
}

void TrackListContainerComponent::paint(juce::Graphics& g)
{
}

void TrackListContainerComponent::resized()
{
	auto localBounds = getLocalBounds();
	optionsComponent.setBounds(localBounds.removeFromTop(30));
	auto timelineBounds = localBounds.removeFromTop(fumeUI::timelineTimelineHeight);
	timelineBounds.removeFromLeft(fumeUI::timelineTrackHeadWidth);
	timelineComponent.setBounds(timelineBounds);
	trackHeadersComponent.setBounds(localBounds.removeFromLeft(fumeUI::timelineTrackHeadWidth));
	trackListViewport.setBounds(localBounds);
}

bool TrackListContainerComponent::keyPressed(const juce::KeyPress& key)
{
	auto keyCode = key.getKeyCode();
	auto modifiers = key.getModifiers();
	auto& inputManager = uiContext.inputManager;

	if (inputManager.validate(keyCode, modifiers, InputAction::NextLeft))
	{
		trackHeadersComponent.grabKeyboardFocus();
		return true;
	}

	if (inputManager.validate(keyCode, modifiers, InputAction::NextRight))
	{
		trackListComponent.grabKeyboardFocus();
		return true;
	}

	if (inputManager.validate(keyCode, modifiers, InputAction::NextUp))
	{
		optionsComponent.grabKeyboardFocus();
		return true;
	}

	if (inputManager.validate(keyCode, modifiers, InputAction::NextDown))
	{
		if (optionsComponent.hasKeyboardFocus(true))
		{
			trackListComponent.grabKeyboardFocus();
			return true;
		}
	}

	return false;
}

void TrackListContainerComponent::componentMovedOrResized(juce::Component& component, bool wasMoved, bool wasResized)
{
	if (&component == &trackListComponent)
	{
		trackHeadersComponent.setTrackOffset(trackListComponent.getY());
		timelineComponent.setOffset(-trackListComponent.getX());
	}
}

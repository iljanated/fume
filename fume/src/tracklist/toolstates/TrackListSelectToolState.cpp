#include "TrackListSelectToolState.h"
#include "Utilities.h"
#include "TrackListComponent.h"

TrackListSelectToolState::TrackListSelectToolState(TrackListComponent* component)
	: TrackListLassoingToolState(component, FumeIDs::TrackListSelectToolState)
{
	selectedItemSet.addChangeListener(this);
}

TrackListSelectToolState::~TrackListSelectToolState()
{
	selectedItemSet.removeChangeListener(this);
}

void TrackListSelectToolState::changeListenerCallback(ChangeBroadcaster* broadcaster)
{
	if (broadcaster == &selectedItemSet)
	{
		if (component != nullptr)
		{
			component->lassoSelectionChanged(selectedItemSet);
		}
	}
}

bool TrackListSelectToolState::canHandle(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;
	return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Select);
}

bool TrackListSelectToolState::keyPressed(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& uiContext = component->getUIContext();
	auto& inputManager = uiContext.inputManager;
	auto& extendedEdit = uiContext.extendedEdit;

	auto modifiers = key.getModifiers();
	auto keyCode = key.getKeyCode();

	if (inputManager.validate(keyCode, modifiers, InputAction::Select))
	{
		return handleToolKeyPress(modifiers);
	}
	else if (inputManager.validate(keyCode, InputAction::Left))
	{
		return handleToolArrowPress(juce::Point<int>(-1, 0), modifiers);
	}
	else if (inputManager.validate(keyCode, InputAction::Right))
	{
		return handleToolArrowPress(juce::Point<int>(1, 0), modifiers);
	}
	else if (inputManager.validate(keyCode, InputAction::Up))
	{
		return handleToolArrowPress(juce::Point<int>(0, -1), modifiers);
	}
	else if (inputManager.validate(keyCode, InputAction::Down))
	{
		return handleToolArrowPress(juce::Point<int>(0, 1), modifiers);
	}
	return false;
}

bool TrackListSelectToolState::keyStateChanged(bool isKeyDown)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;

	if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Select))
	{
		if(handleToolKeyUp())
		{
			notifyToolFinished();
			return true;
		}
	}
	return false;
}
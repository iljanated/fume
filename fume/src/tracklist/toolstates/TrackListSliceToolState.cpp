#include "TrackListSliceToolState.h"
#include "Utilities.h"
#include "TrackListComponent.h"

TrackListSliceToolState::TrackListSliceToolState(TrackListComponent* component)
	: TrackListLassoingToolState(component, FumeIDs::TrackListSliceToolState, FumeIDs::TrackListToolWriteToolStateCategory)
{
}

TrackListSliceToolState::~TrackListSliceToolState()
{
}

bool TrackListSliceToolState::canHandle(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;
	return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::ToolWrite);
}

bool TrackListSliceToolState::keyPressed(const juce::KeyPress& key)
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

	if (inputManager.validate(keyCode, modifiers, InputAction::ToolWrite))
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

bool TrackListSliceToolState::keyStateChanged(bool isKeyDown)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;

	if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::ToolWrite))
	{
		if (handleToolKeyUp())
		{
			slice();
			notifyToolFinished();
			return true;
		}
	}
	return false;
}

void TrackListSliceToolState::slice()
{
	auto& extendedEdit = component->getUIContext().extendedEdit;
	auto selectionRectangle = getSelectionRectangle();

	auto rect = extendedEdit.pixelRectToTimeTrackRect(selectionRectangle);

	for (auto* clip : selectedItemSet)
	{
		if (clip == nullptr || ! te::Selectable::isSelectableValid (clip))
		{
			continue;
		}

		auto* track = clip->getClipTrack();
		if (track != nullptr)
		{
			track->splitClip(*clip, te::TimePosition::fromSeconds(rect.getX()));
			if (rect.getWidth() > 0.0001)
			{
				track->splitClip(*clip, te::TimePosition::fromSeconds(rect.getRight()));
			}
		}
	}

	
	DBG("Slice tool finished, selection rectangle: " << selectionRectangle.toString());
}

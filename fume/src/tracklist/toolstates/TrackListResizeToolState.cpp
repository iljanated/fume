#include "TrackListResizeToolState.h"
#include "TrackListComponent.h"

TrackListResizeToolState::TrackListResizeToolState(TrackListComponent* component)
	: TrackListToolState(component, FumeIDs::TrackListResizeToolState)
{
}

void TrackListResizeToolState::onEnterState()
{
	if (component)
	{
		auto uiContext = component->getUIContext();
		auto& undoManager = uiContext.extendedEdit.getUndoManager();
		undoManager.beginNewTransaction("Resize Clip");
	}
}

void TrackListResizeToolState::onExitState()
{
}

bool TrackListResizeToolState::canHandle(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;
	if (inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Resize))
	{
		return true;
	}
	return false;
}

bool TrackListResizeToolState::keyPressed(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& selectionManager = component->getUIContext().selectionManager;
	auto selectedClips = selectionManager.getItemsOfType<te::Clip>();

	if (selectedClips.isEmpty())
	{
		return false;
	}

	auto keyCode = key.getKeyCode();
	auto modifiers = key.getModifiers();

	auto& uiContext = component->getUIContext();
	auto& inputManager = uiContext.inputManager;

	if (inputManager.validate(keyCode, modifiers, InputAction::MoveLeft))
	{
		resizeClips(juce::Point<int>(-1, 0));
		return true;
	}
	else if (inputManager.validate(keyCode, modifiers, InputAction::MoveRight))
	{
		resizeClips(juce::Point<int>(1, 0));
		return true;
	}

	return false;
}

bool TrackListResizeToolState::keyStateChanged(bool isKeyDown)
{
	auto& inputManager = component->getUIContext().inputManager;

	if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Resize))
	{
		notifyToolFinished();
		return true;
	}
	return false;
}

void TrackListResizeToolState::resizeClips(juce::Point<int> delta)
{
	auto uiContext = component->getUIContext();
	auto& undoManager = uiContext.extendedEdit.getUndoManager();
	auto& edit = uiContext.extendedEdit.getEdit();
	auto& selectionManager = component->getUIContext().selectionManager;
	auto selectedClips = selectionManager.getItemsOfType<te::Clip>();

	for (auto* clip : selectedClips)
	{
		if (delta.getX() != 0)
		{
			auto range = clip->getEditTimeRange();

			auto timeOffset = te::TimeDuration::fromSeconds(0.0001);

			auto& snapType = component->getSnapType();
			auto& tempoSequence = uiContext.extendedEdit.getTempoSequence();

			if (delta.getX() > 0)
			{

				auto newEnd = snapType.roundTimeUp(range.getEnd() + timeOffset, tempoSequence, false);
				clip->setEnd(newEnd, true);
			}
			else
			{
				auto newEnd = snapType.roundTimeDown(range.getEnd() - timeOffset, tempoSequence, false);
				if (newEnd > range.getStart() + timeOffset)
				{
					clip->setEnd(newEnd, true);
				}
			}
		}
	}
}

#include "TrackListMoveToolState.h"
#include "TrackListComponent.h"

TrackListMoveToolState::TrackListMoveToolState(TrackListComponent* component)
	: TrackListToolState(component, FumeIDs::TrackListMoveToolState)
{
}

void TrackListMoveToolState::onEnterState()
{
	if (component)
	{
		auto uiContext = component->getUIContext();
		auto& undoManager = uiContext.extendedEdit.getUndoManager();
		undoManager.beginNewTransaction("Move Clip");
	}
}

void TrackListMoveToolState::onExitState()
{
}

bool TrackListMoveToolState::canHandle(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;
	if (inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::MoveLeft) ||
		inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::MoveRight) ||
		inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::MoveUp) ||
		inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::MoveDown))
	{
		return true;
	}
	return false;
}

bool TrackListMoveToolState::keyPressed(const juce::KeyPress& key)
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
		moveClips(juce::Point<int>(-1, 0));
		return true;
	}
	else if (inputManager.validate(keyCode, modifiers, InputAction::MoveRight))
	{
		moveClips(juce::Point<int>(1, 0));
		return true;
	}
	else if (inputManager.validate(keyCode, modifiers, InputAction::MoveUp))
	{
		moveClips(juce::Point<int>(0, -1));
		return true;
	}
	else if (inputManager.validate(keyCode, modifiers, InputAction::MoveDown))
	{
		moveClips(juce::Point<int>(0, 1));
		return true;
	}

	return false;
}

bool TrackListMoveToolState::keyStateChanged(bool isKeyDown)
{
	auto& inputManager = component->getUIContext().inputManager;

	if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::MoveLeft) &&
		!inputManager.isCurrentlyPressed(InputAction::MoveRight) &&
		!inputManager.isCurrentlyPressed(InputAction::MoveUp) &&
		!inputManager.isCurrentlyPressed(InputAction::MoveDown))
	{
		notifyToolFinished();
		return true;
	}
	return false;
}

void TrackListMoveToolState::moveClips(juce::Point<int> delta)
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

				auto newStart = snapType.roundTimeUp(range.getStart() + timeOffset, tempoSequence, false);
				clip->setStart(newStart, false, true);
			}
			else
			{
				auto newStart = snapType.roundTimeDown(range.getStart() - timeOffset, tempoSequence, false);
				clip->setStart(newStart, false, true);
			}
		}

		if (delta.getY() != 0)
		{
			auto clipTracks = te::getClipTracks(edit);

			auto clipTrackIndex = std::distance(clipTracks.begin(), std::find(clipTracks.begin(), clipTracks.end(), clip->getTrack()));

			// > 3 avoids arrangetrack etc
			if ((delta.getY() < 0 && clipTrackIndex > 3) || (delta.getY() > 0 && clipTrackIndex < clipTracks.size() - 1))
			{
				auto targetTrack = clipTracks[clipTrackIndex + delta.getY()];
				clip->moveTo(*targetTrack);
			}
		}
	}
}

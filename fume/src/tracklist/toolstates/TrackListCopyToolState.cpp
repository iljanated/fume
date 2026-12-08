#include "TrackListCopyToolState.h"
#include "TrackListComponent.h"

TrackListCopyToolState::TrackListCopyToolState(TrackListComponent* component)
	: TrackListToolState(component, FumeIDs::TrackListCopyToolState)
{
}

void TrackListCopyToolState::onEnterState()
{
}

void TrackListCopyToolState::onExitState()
{
}

bool TrackListCopyToolState::canHandle(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;
	return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Copy);
}

bool TrackListCopyToolState::keyPressed(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;
	return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Copy);
}

bool TrackListCopyToolState::keyStateChanged(bool isKeyDown)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;

	if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Copy))
	{
		auto& uiContext = component->getUIContext();
		auto& edit = uiContext.extendedEdit.getEdit();
		auto& selectionManager = uiContext.selectionManager;
		if (!selectionManager.containsType<te::Clip>())
		{
			DBG("No clips selected to copy");
		}
		else
		{
			//
			auto selectedClips = selectionManager.getItemsOfType<te::Clip>();
			
			auto clipTracks = te::getClipTracks(edit);

			// Find the topmost track index among selected clips so trackOffset is relative
			int minTrackIndex = std::numeric_limits<int>::max();
			for (auto* clip : selectedClips)
			{
				if (auto* track = clip->getClipTrack())
				{
					int idx = clipTracks.indexOf(track);
					if (idx >= 0)
					{
						minTrackIndex = std::min(minTrackIndex, idx);
					}
				}
			}

			if (minTrackIndex == std::numeric_limits<int>::max())
			{
				minTrackIndex = 0;
			}
			auto clipContent = std::make_unique<te::Clipboard::Clips>();

			for (auto* clip : selectedClips)
			{
				// Ensure the ValueTree state is flushed/up-to-date before copying
				clip->flushStateToValueTree();

				int trackOffset = 0;
				if (auto* track = clip->getClipTrack())
				{
					int idx = clipTracks.indexOf(track);
					if (idx >= 0)
						trackOffset = idx - minTrackIndex;
				}

				clipContent->addClip(trackOffset, clip->state.createCopy());
			}

			if (auto* clipboard = te::Clipboard::getInstance())
			{
				clipboard->setContent(std::move(clipContent));
			}

			//selectionManager.copySelected();
			DBG("Copied selected clips");
		}
		notifyToolFinished();
		return true;
	}
	return false;
}

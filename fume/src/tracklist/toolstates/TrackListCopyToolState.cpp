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

			for (auto* track : clipTracks)
			{
				DBG("Track: " << track->getName());
			}

			// Find the topmost track index among selected clips so trackOffset is relative
			int minClipTrackIndex = std::numeric_limits<int>::max();
			
			double maxEndTime = 0.0;
			
			for (auto* clip : selectedClips)
			{
				if (auto* track = clip->getClipTrack())
				{
					int idx = clipTracks.indexOf(track);
					if (idx >= 0)
					{
						minClipTrackIndex = std::min(minClipTrackIndex, idx);
					}
				}
				maxEndTime = std::max(maxEndTime, clip->getEditTimeRange().getEnd().inSeconds());
			}

			if (minClipTrackIndex == std::numeric_limits<int>::max())
			{
				minClipTrackIndex = 0;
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
					{
						trackOffset = idx - minClipTrackIndex;
					}
				}

				clipContent->addClip(trackOffset, clip->state.createCopy());
			}

			if (auto* clipboard = te::Clipboard::getInstance())
			{
				clipboard->setContent(std::move(clipContent));
				DBG("Copied selected clips");
				uiContext.extendedEdit.setCursorX(maxEndTime);

				// we are skipping:
				// Track: Arranger
				// Track : Chord
				// Track : Marker
				uiContext.extendedEdit.setCursorY(minClipTrackIndex - 3);	
			}
			else
			{
				DBG("Failed to access clipboard");
			}
		}
		notifyToolFinished();
		return true;
	}
	return false;
}

#include "TrackListPasteToolState.h"
#include "TrackListComponent.h"

TrackListPasteToolState::TrackListPasteToolState(TrackListComponent* component)
	: TrackListToolState(component, FumeIDs::TrackListPasteToolState)
{
}

void TrackListPasteToolState::onEnterState()
{
}

void TrackListPasteToolState::onExitState()
{
}

bool TrackListPasteToolState::canHandle(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;
	return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Paste);
}

bool TrackListPasteToolState::keyPressed(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;
	return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Paste);
}

bool TrackListPasteToolState::keyStateChanged(bool isKeyDown)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;

	if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Paste))
	{
		auto* clipboard = te::Clipboard::getInstance();
		if (clipboard == nullptr || clipboard->isEmpty())
		{
			DBG("Clipboard is empty, nothing to paste");
			notifyToolFinished();
			return true;
		}

		auto* clipContent = clipboard->getContentWithType<te::Clipboard::Clips>();

		if (clipContent->clips.empty())
		{
			DBG("Clipboard has no clips to paste");
			notifyToolFinished();
			return true;
		}


		auto& uiContext = component->getUIContext();
		auto& extendedEdit = uiContext.extendedEdit;
		auto& selectionManager = uiContext.selectionManager;
		auto& edit = extendedEdit.getEdit();

		auto targetTime = te::TimePosition::fromSeconds(extendedEdit.getCursorX());

		auto targetTrack = component->getTrackAt(extendedEdit.getCursorY());

		te::EditInsertPoint insertPoint(edit);
		insertPoint.setNextInsertPoint(targetTrack, targetTime);
		int maxTrackOffset = 0;

		// 2. Calculate the earliest clip start time to preserve multi-clip spacing
			
		double earliestStart = std::numeric_limits<double>::max();

		for (const auto& clipInfo : clipContent->clips)
		{
			double clipStart = clipInfo.hasBeatTimes
				? edit.tempoSequence.toTime(clipInfo.startBeats).inSeconds()
				: static_cast<double> (clipInfo.state.getProperty(te::IDs::start));

			earliestStart = std::min(earliestStart, clipStart);
			maxTrackOffset = std::max (maxTrackOffset, clipInfo.trackOffset);
		}

		// 3. Calculate how many total clip tracks are needed from targetTrack downward
		auto clipTracks = te::getClipTracks(edit);
		int targetTrackIndex = clipTracks.indexOf(targetTrack);

		if (targetTrackIndex >= 0)
		{
			int requiredTrackCount = targetTrackIndex + maxTrackOffset + 1;

			while (te::getClipTracks(edit).size() < requiredTrackCount)
			{
				auto lastTrack = te::getTopLevelTracks(edit).getLast();
				edit.insertNewAudioTrack(te::TrackInsertPoint(nullptr, lastTrack), nullptr);
			}
		}

		// 4. Configure options with the offset startTime and paste
		te::Clipboard::ContentType::EditPastingOptions options(edit, insertPoint);
		options.selectionManager = &selectionManager;
		options.startTime = te::TimePosition::fromSeconds(targetTime.inSeconds() - earliestStart);

		clipContent->pasteIntoEdit(options);
		
		DBG("Pasted " << clipContent->clips.size() << " clips at time: " << targetTime.inSeconds());
		
		notifyToolFinished();
		return true;
	}
	return false;
}

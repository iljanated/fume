#pragma once

#include <JuceHeader.h>
#include "PasteToolState.h"

class TrackListComponent;

namespace te = tracktion;

class TrackListPasteToolState : public PasteToolState<te::Clip*>
{
public:
	TrackListPasteToolState(Toolable<te::Clip*>* toolable, juce::Identifier identifier, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: PasteToolState<te::Clip*>(toolable, identifier, category)
	{
	}

	~TrackListPasteToolState() override = default;

protected:
	void paste() override
	{
		auto* clipboard = te::Clipboard::getInstance();
		if (clipboard == nullptr || clipboard->isEmpty())
		{
			DBG("Clipboard is empty, nothing to paste");
			return;
		}

		auto* clipContent = clipboard->getContentWithType<te::Clipboard::Clips>();

		if (clipContent->clips.empty())
		{
			DBG("Clipboard has no clips to paste");
			return;
		}

		auto component = dynamic_cast<TrackListComponent*>(toolable);
		if (component == nullptr)
		{
			DBG("Toolable is not a TrackListComponent");
			return;
		}

		auto& uiContext = toolable->getUIContext();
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
			maxTrackOffset = std::max(maxTrackOffset, clipInfo.trackOffset);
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

		return;
	}
private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListPasteToolState)
};
#include "TrackListGlueToolState.h"
#include "Utilities.h"
#include "TrackListComponent.h"

TrackListGlueToolState::TrackListGlueToolState(TrackListComponent* component)
	: TrackListLassoingToolState(component, FumeIDs::TrackListGlueToolState, FumeIDs::TrackListToolWriteToolStateCategory)
{
	selectedItemSet.addChangeListener(this);
}

TrackListGlueToolState::~TrackListGlueToolState()
{
	selectedItemSet.removeChangeListener(this);
}

void TrackListGlueToolState::changeListenerCallback(ChangeBroadcaster* broadcaster)
{
    if (broadcaster == &selectedItemSet)
    {
        if (component != nullptr)
        {
            component->lassoSelectionChanged(selectedItemSet);
        }
    }
}

bool TrackListGlueToolState::canHandle(const juce::KeyPress& key)
{
	if (!component)
	{
		return false;
	}
	auto& inputManager = component->getUIContext().inputManager;
	return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::ToolWrite);
}

bool TrackListGlueToolState::keyPressed(const juce::KeyPress& key)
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

bool TrackListGlueToolState::keyStateChanged(bool isKeyDown)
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
			glue();
			notifyToolFinished();
			return true;
		}
	}
	return false;
}

void TrackListGlueToolState::glue()
{
    // Group MIDI and Audio clips by their parent ClipTrack
    std::map<te::ClipTrack*, juce::Array<te::MidiClip*>> midiClipsByTrack;
    std::map<te::ClipTrack*, juce::Array<te::AudioClipBase*>> audioClipsByTrack;

    for (auto* clip : selectedItemSet)
    {
        if (clip == nullptr || ! te::Selectable::isSelectableValid (clip))
        {
            continue;
        }

        if (auto* track = clip->getClipTrack())
        {
            if (auto* midiClip = dynamic_cast<te::MidiClip*> (clip))
            {
                midiClipsByTrack[track].add(midiClip);
            }
            else if (auto* audioClip = dynamic_cast<te::AudioClipBase*> (clip))
            {
                audioClipsByTrack[track].add(audioClip);
            }
        }
    }

    // 1. Merge MIDI clips per track
    for (auto& [track, clips] : midiClipsByTrack)
    {
        if (clips.size() > 1)
        {
            // Sort by start time to ensure proper ordering before merging
            std::sort(clips.begin(), clips.end(), [](const te::MidiClip* a, const te::MidiClip* b)
                {
                    return a->getPosition().getStart() < b->getPosition().getStart();
                });

            auto result = te::mergeMidiClips(clips);
			DBG("Merged " << clips.size() << " MIDI clips into one on track: " << track->getName());
        }
    }

    /*
    // 2. Merge Audio clips per track (requires rendering)
    for (auto& [track, clips] : audioClipsByTrack)
    {
        if (clips.size() > 1)
        {
            auto& edit = track->edit;

            // Determine the combined time range of the clips on this track
            te::TimeRange totalRange;
            juce::Array<te::Clip*> baseClips;

            for (auto* c : clips)
            {
                totalRange = totalRange.getUnionWith(c->getPosition().time);
                baseClips.add(c);
            }

            // Configure render parameters to bounce the selected clips into one file
            te::Renderer::Parameters r(edit);
            r.destFile = te::ProjectItem::getDefaultAudioFile(edit, track->getName() + "_merged");
            r.audioFormat = edit.engine.getAudioFileFormatManager().getDefaultFormat();
            r.time = totalRange;
            r.tracksToDo = te::toBitSet(edit.getAllTracks().indexOf(track));
            r.allowedClips = baseClips;
            r.usePlugins = false; // Set true if you want track FX baked in
            r.useMasterPlugins = false;

            if (te::Renderer::renderToFile("Merging Audio Clips", r))
            {
                // Remove old clips and insert the newly rendered clip
                for (auto* c : clips)
                    c->removeFromParentTrack();

                if (auto* newClip = track->insertWaveClip(r.destFile.getFileNameWithoutExtension(),
                    r.destFile,
                    { totalRange,{} },
                    false))
                {
                    selection.addToSelection(newClip);
                }
            }
        }
    }
	*/


    DBG("Glue tool finished");
}

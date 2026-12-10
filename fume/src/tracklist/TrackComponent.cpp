#pragma once
#include "TrackComponent.h"
#include "MidiClipComponent.h"
#include "AudioClipComponent.h"

namespace te = tracktion;

TrackComponent::TrackComponent(te::AudioTrack& t, fumeUI::UIContext& context)
    : te::ValueTreeObjectList<Helpers::AsyncValueTreeItem<ClipComponent>>(t.state),
    state(t.state),
    track(t),
    uiContext(context)
{
	tempoSequenceState = uiContext.extendedEdit.getTempoSequence().getState();
	tempoSequenceState.addListener(this);
	rebuildObjects();
}

TrackComponent::~TrackComponent()
{
	tempoSequenceState.removeListener(this);
	freeObjects();
}

te::AudioTrack& TrackComponent::getTrack()
{
	return track;
}

void TrackComponent::paint(juce::Graphics& g)
{
    bool isSelected = uiContext.selectionManager.isSelected(track);

    if (isSelected)
    {
		g.fillAll(track.getColour().withMultipliedAlpha(0.1f));
    }
}

void TrackComponent::resized()
{
	auto localBounds = getLocalBounds();
	auto& extendedEdit = uiContext.extendedEdit;
	auto secondsPerPixel = extendedEdit.getSecondsPerPixel();
	
    for (auto objectWrapper : objects)
    {
        if (auto object = objectWrapper->getObject())
        {
            te::Clip& clip = object->getClip();
			
            if (auto* midiClip = dynamic_cast<tracktion_engine::MidiClip*> (&clip))
            {
                auto timeRange = clip.getEditTimeRange();
                auto start = timeRange.getStart().inSeconds() / secondsPerPixel;
                auto length = timeRange.getLength().inSeconds() / secondsPerPixel;
				object->setBounds(static_cast<int>(start), 0, static_cast<int>(length), localBounds.getHeight());

            }
        }
    }
}

bool TrackComponent::isSuitableType(const juce::ValueTree& v) const
{
    return v.hasType(te::IDs::MIDICLIP)
        || v.hasType(te::IDs::AUDIOCLIP);
}

Helpers::AsyncValueTreeItem<ClipComponent>* TrackComponent::createNewObject(const juce::ValueTree& v)
{
    if (v.hasType(te::IDs::MIDICLIP)) 
    {
        return new Helpers::AsyncValueTreeItem<ClipComponent>(v,
            [this](auto state)
            {
                auto t = static_cast<te::MidiClip*>(Helpers::findObjectForState(track.getClips(), state));
                assert(t);
                auto tc = std::make_unique<MidiClipComponent>(*t, uiContext);
                addAndMakeVisible(*tc);
                asyncResizer.resizeAsync();
                return tc;
            });
    }
    else
    {
        return new Helpers::AsyncValueTreeItem<ClipComponent>(v,
            [this](auto state)
            {
                auto t = static_cast<te::WaveAudioClip*>(Helpers::findObjectForState(track.getClips(), state));
                assert(t);
                auto tc = std::make_unique<AudioClipComponent>(*t);
                addAndMakeVisible(*tc);
                asyncResizer.resizeAsync();
                return tc;
            });
    }
}

void TrackComponent::deleteObject(Helpers::AsyncValueTreeItem<ClipComponent>* obj)
{
	delete obj;
}

void TrackComponent::newObjectAdded(Helpers::AsyncValueTreeItem<ClipComponent>*)
{
	asyncResizer.resizeAsync();
}

void TrackComponent::objectRemoved(Helpers::AsyncValueTreeItem<ClipComponent>*)

{
	asyncResizer.resizeAsync();
}

void TrackComponent::objectOrderChanged()
{
	asyncResizer.resizeAsync();
}

void TrackComponent::valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged, const juce::Identifier& property)
{
	// call super class implementation to handle property changes
    te::ValueTreeObjectList<Helpers::AsyncValueTreeItem<ClipComponent>>::valueTreePropertyChanged(treeWhosePropertyHasChanged, property);

	if(treeWhosePropertyHasChanged.hasType(te::IDs::MIDICLIP) && property == te::IDs::length)
    {
		asyncResizer.resizeAsync();
    }
    else if (property == te::IDs::bpm)
	{
		asyncResizer.resizeAsync();
	}

    else if (property == te::IDs::start)
    {
        asyncResizer.resizeAsync();
    }
}

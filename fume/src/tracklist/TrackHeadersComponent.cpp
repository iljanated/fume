#pragma once
#include "TrackHeadersComponent.h"

TrackHeadersComponent::TrackHeadersComponent(fumeUI::UIContext& context)
	: te::ValueTreeObjectList<Helpers::AsyncValueTreeItem<TrackHeaderComponent>>(context.extendedEdit.getState()), uiContext(context), focusTraverser{ uiContext, this }
{
	rebuildObjects();
}

TrackHeadersComponent::~TrackHeadersComponent()
{
	freeObjects();
}

void TrackHeadersComponent::paint(juce::Graphics& g)
{
	g.fillAll(juce::Colours::darkgrey);
}

void TrackHeadersComponent::resized()
{
	auto localBounds = getLocalBounds();
	auto trackHeight = uiContext.extendedEdit.getTrackHeight();
	auto rect = juce::Rectangle{ 0, trackOffset, localBounds.getWidth(), static_cast<int>(objects.size() * trackHeight) };
	for (auto objectWrapper : objects)
	{
		if (auto object = objectWrapper->getObject())
		{
			object->setBounds(rect.removeFromTop(static_cast<int>(trackHeight)));
		}
	}
}

bool TrackHeadersComponent::keyPressed(const juce::KeyPress& key)
{
	if (focusTraverser.keyPressed(key))
	{
		return true;
	}
	return false;
}

void TrackHeadersComponent::focusGained(FocusChangeType cause)
{
	juce::ignoreUnused(cause);
	juce::MessageManager::callAsync([safeThis = juce::Component::SafePointer<TrackHeadersComponent>(this)]
		{
			if (safeThis == nullptr)
				return;
			if (auto* defaultComponent = safeThis->focusTraverser.getDefaultComponent(safeThis.getComponent()))
				defaultComponent->grabKeyboardFocus();
		});
}

void TrackHeadersComponent::setTrackOffset(int offset) { 
	trackOffset = offset; 
	resized(); 
}

bool TrackHeadersComponent::isSuitableType(const juce::ValueTree& v) const
{
	return v.hasType(te::IDs::TRACK);
}

Helpers::AsyncValueTreeItem<TrackHeaderComponent>* TrackHeadersComponent::createNewObject(const juce::ValueTree& v)
{
	return new Helpers::AsyncValueTreeItem<TrackHeaderComponent>(v,
		[this](auto state)
		{
			auto t = Helpers::findObjectForState(te::getAudioTracks(uiContext.extendedEdit.getEdit()), state);
			assert(t);
			auto tc = std::make_unique<TrackHeaderComponent>(*t, uiContext);
			addAndMakeVisible(*tc);
			asyncResizer.resizeAsync();
			return tc;
		});
}

void TrackHeadersComponent::deleteObject(Helpers::AsyncValueTreeItem<TrackHeaderComponent>* obj)
{
	delete obj;
}

void TrackHeadersComponent::newObjectAdded(Helpers::AsyncValueTreeItem<TrackHeaderComponent>*)
{
	asyncResizer.resizeAsync();
}

void TrackHeadersComponent::objectRemoved(Helpers::AsyncValueTreeItem<TrackHeaderComponent>*)
{
	asyncResizer.resizeAsync();
}

void TrackHeadersComponent::objectOrderChanged()
{
	asyncResizer.resizeAsync();
}

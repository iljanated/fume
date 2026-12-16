#pragma once

#include <JuceHeader.h>
#include "UIContext.h"
#include "CardinalFocusTraverser.h"
#include "Utilities.h"
#include "ManualViewport.h"
#include "PluginSelectorModal.h"

namespace te = tracktion;

class PlusComponent : public fumeUI::FlexibleComponent, public juce::Button::Listener
{
public:
	PlusComponent(fumeUI::UIContext& context, te::Track *track, juce::Component* modalParent);

	~PlusComponent() override = default;

	void resized() override;

	void buttonClicked(juce::Button* button) override;

	int getMinimumWidth() const override
	{
		return 100;
	}

	int getMinimumHeight() const override
	{
		return 100;
	}

private:
	fumeUI::UIContext& uiContext;
	juce::TextButton addButton{ "+" };
	te::Track* track;
	juce::Component* modalParent;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlusComponent)
};

class PluginChainComponent : public juce::Component, public juce::ChangeListener, public juce::ValueTree::Listener, private juce::FocusChangeListener
{
public:
	PluginChainComponent(fumeUI::UIContext& uiContext);
	~PluginChainComponent() override;
	void paint(juce::Graphics& g) override;
	void resized() override;

	void focusGained(FocusChangeType cause) override;
	bool keyPressed(const juce::KeyPress& key) override;

	void valueTreeParentChanged(juce::ValueTree& treeWhoseParentHasChanged) override;
	void valueTreeChildAdded(juce::ValueTree& parentTree, juce::ValueTree& childWhichHasBeenAdded) override;
	void valueTreeChildRemoved(juce::ValueTree& parentTree, juce::ValueTree& childWhichHasBeenRemoved, int indexFromWhichChildWasRemoved) override;
	void changeListenerCallback(juce::ChangeBroadcaster* source) override;

private:
	fumeUI::UIContext& uiContext;
	juce::ValueTree currentTrackState;
	ManualViewport viewport;
	juce::Component containerComponent;
	std::vector<std::unique_ptr<fumeUI::FlexibleComponent>> pluginComponents;
	fumeUI::CardinalFocusTraverser focusTraverser;

	void clearPluginComponents();

	void populatePluginComponentsForTrack(te::Track* track);

	void addPlusComponent(te::Track* track);

	void globalFocusChanged(juce::Component* focusedComponent) override;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginChainComponent)
};
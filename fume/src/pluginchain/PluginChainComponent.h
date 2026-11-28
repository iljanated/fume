#pragma once

#include <JuceHeader.h>
#include "UIContext.h"
#include "CardinalFocusTraverser.h"
#include "Utilities.h"
#include "ManualViewport.h"

namespace te = tracktion;

class SimpleListComponent : public juce::Component,
	public juce::ListBoxModel
{
public:
	SimpleListComponent()
	{
		items = { "Kick", "Snare", "Hi-Hat", "Clap", "Crash", "Tom" };

		listBox.setModel(this);
		listBox.setRowHeight(30);
		addAndMakeVisible(listBox);
	}

	~SimpleListComponent() override
	{
		// Always clear the model before the model is destroyed
		listBox.setModel(nullptr);
	}

	void resized() override
	{
		listBox.setBounds(getLocalBounds());
	}

	//==========================================================================
	// ListBoxModel overrides
	int getNumRows() override
	{
		return items.size();
	}

	void paintListBoxItem(int rowNumber, juce::Graphics& g,
		int width, int height, bool rowIsSelected) override
	{
		if (rowIsSelected)
			g.fillAll(juce::Colours::lightblue);

		g.setColour(rowIsSelected ? juce::Colours::black : juce::Colours::white);
		g.setFont(16.0f);

		if (juce::isPositiveAndBelow(rowNumber, items.size()))
			g.drawText(items[rowNumber], 8, 0, width - 16, height,
				juce::Justification::centredLeft, true);
	}

	void listBoxItemClicked(int row, const juce::MouseEvent&) override
	{
		DBG("Clicked row: " << row << " (" << items[row] << ")");
	}

private:
	juce::ListBox listBox;
	juce::StringArray items;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SimpleListComponent)
};

class PluginSelectionComponent : public fumeUI::FlexibleComponent, public juce::Button::Listener
{
public:
	PluginSelectionComponent()
	{
		addAndMakeVisible(listComponent);
		listComponent.setHasFocusOutline(true);
		addAndMakeVisible(okButton);
		okButton.setHasFocusOutline(true);
		okButton.addListener(this);
	}
	~PluginSelectionComponent() override
	{
		okButton.removeListener(this);
	}
	void paint(juce::Graphics& g) override
	{
		g.fillAll(juce::Colours::blue);
	}
	void resized() override
	{
		auto localBounds = getLocalBounds().reduced(10);
		listComponent.setBounds(localBounds.removeFromTop(localBounds.getHeight() - 50));
		okButton.setBounds(localBounds);
	}
	int getMinimumWidth() const override
	{
		return 100;
	}
	int getMinimumHeight() const override
	{
		return 100;
	}

	void buttonClicked(juce::Button* button) override
	{
		exitModalState(1);
	}

private:
	SimpleListComponent listComponent;
	juce::TextButton okButton{ "OK" };

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginSelectionComponent)
};

class PlusComponent : public fumeUI::FlexibleComponent, public juce::Button::Listener
{
public:
	PlusComponent(fumeUI::UIContext& context, te::Track *track, juce::Component* modalParent)
		: uiContext(context), track(track), modalParent(modalParent)
	{
		addButton.setHasFocusOutline(true);
		addAndMakeVisible(addButton);
		addButton.addListener(this);
	}

	~PlusComponent() override = default;

	void resized() override
	{
		addButton.setBounds(getLocalBounds().reduced(10));
	}

	void buttonClicked(juce::Button* button) override
	{
		if (button == &addButton)
		{
			if (track != nullptr && modalParent != nullptr)
			{
				auto* pluginSelectionComponent = new PluginSelectionComponent();
				pluginSelectionComponent->centreWithSize(300, 200);
				modalParent->addAndMakeVisible(pluginSelectionComponent);

				juce::Component::SafePointer<PlusComponent> safeThis(this);
				auto callback = juce::ModalCallbackFunction::create([safeThis, pluginSelectionComponent](int returnValue)
					{
						if (safeThis != nullptr && returnValue == 1)
						{
							// read result from modal
							// 
							//UserSettings data = pluginSelectionComponent->getSettings(); // <-- Retrieve your custom type
							//safeThis->applySettings(data);
						}
					});

				pluginSelectionComponent->enterModalState(true, callback, true);

				/*auto& edit = uiContext.extendedEdit.getEdit();
				auto synthPlugin = dynamic_cast<te::FourOscPlugin*> (edit.getPluginCache().createNewPlugin(te::FourOscPlugin::xmlTypeName, {}).get());
				auto track = te::getAudioTracks(edit)[4];
				track->pluginList.insertPlugin(synthPlugin, 0, nullptr);*/
			}
		}
	}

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
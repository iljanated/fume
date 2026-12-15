#pragma once

#include <JuceHeader.h>
#include "Utilities.h"
#include "UIContext.h"
#include "CardinalFocusTraverser.h"
#include "DrumSamplerPlugin.h"

namespace te = tracktion;

class StringListBoxComponent : public juce::Component, public juce::ListBoxModel
{
public:
	StringListBoxComponent()
	{
		listBox.setModel(this);
		listBox.setRowHeight(30);
		listBox.setHasFocusOutline(true);
		addAndMakeVisible(listBox);
	}
	~StringListBoxComponent() override
	{
		listBox.setModel(nullptr);
	}
	
	void resized() override
	{
		listBox.setBounds(getLocalBounds());
	}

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
	juce::StringArray items{ "All", "Midi", "Instrument", "Effect", "Utility" };
	
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StringListBoxComponent)
};

class PluginSelectorModal : public juce::ListBoxModel, public fumeUI::FlexibleComponent
{
public:
	struct PluginItem{
		juce::StringArray Tags;
		juce::String Name;
		juce::String xmlTypeName;
		int Id;
	};

	PluginSelectorModal	(fumeUI::UIContext& context)
		: uiContext(context), focusTraverser{ uiContext, this }
	{
		items = {
			{ { "Midi" }, "MIDI Modifer", te::MidiModifierPlugin::xmlTypeName, 0 },
			{ { "Instrument" }, "4OSC", te::FourOscPlugin::xmlTypeName, 1 },
			{ { "Instrument" }, "DrumSampler", DrumSamplerPlugin::xmlTypeName, 2 },
			{ { "Instrument" }, "Sampler", te::SamplerPlugin::xmlTypeName, 2 },
			{ { "Effect" }, "Chorus", te::ChorusPlugin::xmlTypeName, 2 },
			{ { "Effect" }, "Compressor", te::CompressorPlugin::xmlTypeName, 2 },
			{ { "Effect" }, "Delay", te::DelayPlugin::xmlTypeName, 2 },
			{ { "Effect" }, "4-band EQ", te::EqualiserPlugin::xmlTypeName, 2 },
			{ { "Effect" }, "Impulse response", te::ImpulseResponsePlugin::xmlTypeName, 2 },
			{ { "Effect" }, "Low pass filter", te::LowPassPlugin::xmlTypeName, 2 },
			{ { "Effect" }, "Phaser", te::PhaserPlugin::xmlTypeName, 2 },
			{ { "Effect" }, "Tone generator", te::ToneGeneratorPlugin::xmlTypeName, 2 },
			{ { "Effect" }, "Pitch shifter", te::PitchShiftPlugin::xmlTypeName, 2 },
			{ { "Utility" }, "Aux send", te::AuxSendPlugin::xmlTypeName, 2 },
			{ { "Utility" }, "Aux return", te::AuxReturnPlugin::xmlTypeName, 2 }
		};

		addAndMakeVisible(tagsBox);

		listBox.setModel(this);
		listBox.setRowHeight(30);
		listBox.setHasFocusOutline(true);
		addAndMakeVisible(listBox);
	}

	~PluginSelectorModal() override
	{
		listBox.setModel(nullptr);
	}

	void paint(juce::Graphics& g) override
	{
		g.fillAll(juce::Colours::black);
		g.setColour(juce::Colours::white);
		g.drawRect(getLocalBounds(), 1);
	}

	void resized() override
	{
		auto localBounds = getLocalBounds().reduced(8);

		tagsBox.setBounds(localBounds.removeFromLeft(60));
		listBox.setBounds(localBounds);
	}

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
			g.drawText(items[rowNumber].Name, 8, 0, width - 16, height,
				juce::Justification::centredLeft, true);
	}

	void listBoxItemClicked(int row, const juce::MouseEvent&) override
	{
		itemSelected(row);
	}

	int getMinimumWidth() const override
	{
		return 100;
	}
	int getMinimumHeight() const override
	{
		return 100;
	}
	void focusGained(FocusChangeType cause) override
	{
		juce::ignoreUnused(cause);

		juce::MessageManager::callAsync([safeThis = juce::Component::SafePointer<PluginSelectorModal>(this)]
			{
				if (safeThis == nullptr)
					return;

				if (auto* defaultComponent = safeThis->focusTraverser.getDefaultComponent(safeThis.getComponent()))
					defaultComponent->grabKeyboardFocus();
			});
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		auto keyCode = key.getKeyCode();
		auto modifiers = key.getModifiers();
		auto& inputManager = uiContext.inputManager;

		if (inputManager.validate(keyCode, modifiers, InputAction::Write))
		{
			auto* currentlyFocusedComponent = focusTraverser.getCurrentComponent();
			if (currentlyFocusedComponent == &listBox)
			{
				auto selectedRow = listBox.getSelectedRow();
				itemSelected(selectedRow);
			}

			if (currentlyFocusedComponent == &tagsBox)
			{
				// Handle tag selection
			}
			return true;
		}

		if (focusTraverser.keyPressed(key))
		{
			return true;
		}
		return false;
	}

	PluginItem* getSelectedItem()
	{
		if (juce::isPositiveAndBelow(selectedItemIndex, items.size()))
		{
			return &items[selectedItemIndex];
		}
		return nullptr;
	}

private:
	fumeUI::UIContext& uiContext;
	juce::String tagFilter = "All";
	std::vector<PluginItem> items;
	juce::ListBox listBox;
	StringListBoxComponent tagsBox;
	fumeUI::CardinalFocusTraverser focusTraverser;
	int selectedItemIndex = -1;

	void itemSelected(int row)
	{
		if (juce::isPositiveAndBelow(row, items.size()))
		{
			selectedItemIndex = row;
			exitModalState(1);
		}
	}
	
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginSelectorModal)
};
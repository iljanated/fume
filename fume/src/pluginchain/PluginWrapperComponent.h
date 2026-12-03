#pragma once

#include <JuceHeader.h>
#include "UIContext.h"
#include "Utilities.h"

namespace te = tracktion;

class PluginComponent : public juce::Component
{
public:
	PluginComponent(te::Plugin* plugin, fumeUI::UIContext& context, int minimumWidth)
		: plugin(plugin), uiContext(context), minimumWidth(minimumWidth)
	{
	}

	~PluginComponent() override = default;

	te::Plugin* getBasePlugin() const { return plugin; }
	fumeUI::UIContext& getUIContext() const { return uiContext; }

	int getMinimumWidth() const { return minimumWidth; }
	
private:
	te::Plugin* plugin;
	fumeUI::UIContext& uiContext;
	int minimumWidth;
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginComponent)
};

template <typename PluginType>
requires std::derived_from<PluginType, te::Plugin>
class TypedPluginComponent : public PluginComponent
{
public:
	explicit TypedPluginComponent(PluginType* plugin, fumeUI::UIContext& context, int desiredWidth)
		: PluginComponent(plugin, context, desiredWidth)
	{
	}

	~TypedPluginComponent() override = default;

	PluginType* getPlugin() const { return static_cast<PluginType*>(getBasePlugin()); }

private:

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TypedPluginComponent)
};

class PluginWrapperComponent : public fumeUI::FlexibleComponent, public juce::Button::Listener
{
public:
	PluginWrapperComponent(std::unique_ptr<PluginComponent> pluginComponent)
		: pluginComponent(std::move(pluginComponent))
	{
		removeButton.addListener(this);

		addAndMakeVisible(*this->pluginComponent);
		addAndMakeVisible(removeButton);
	}

	~PluginWrapperComponent() override
	{
		removeButton.removeListener(this);
	}

	void paint(juce::Graphics& g) override
	{
		g.setColour(juce::Colours::darkgrey);
		g.fillRoundedRectangle(getLocalBounds().toFloat(), 10.0f);
		g.setColour(juce::Colours::white);
		g.drawRoundedRectangle(getLocalBounds().toFloat(), 10.0f, 2.0f);
	}

	void resized() override {
		auto localBounds = getLocalBounds();
		auto topRow = localBounds.removeFromTop(20);
		removeButton.setBounds(topRow.removeFromRight(20));
		if (pluginComponent)
		{
			pluginComponent->setBounds(localBounds.reduced(10));
		}
	}

	int getMinimumWidth() const override
	{
		return pluginComponent ? pluginComponent->getMinimumWidth() : 0;
	}

	int getMinimumHeight() const override
	{
		return pluginComponent ? pluginComponent->getHeight() : 0;
	}

	void buttonClicked(juce::Button* button) override
	{
		if (button == &removeButton)
		{
			auto* plugin = pluginComponent->getBasePlugin();
			if(plugin != nullptr)
			{
				plugin->deleteFromParent();
			}
		}
	}

private:
	std::unique_ptr<PluginComponent> pluginComponent;
	juce::TextButton removeButton{ "X" };
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginWrapperComponent)
};
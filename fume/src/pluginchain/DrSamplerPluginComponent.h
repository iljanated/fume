#pragma once

#include <JuceHeader.h>
#include "PluginWrapperComponent.h"
#include "UIContext.h"
#include "InputComponents.h"
#include "DrSamplerPlugin.h"

namespace te = tracktion;

class DrSamplerSoundComponent : public juce::Component, public juce::Button::Listener
{
public:
	DrSamplerSoundComponent(DrSamplerPlugin* plugin, int soundIndex, fumeUI::UIContext& context);

	~DrSamplerSoundComponent() override;
	
	void resized() override;

	void buttonClicked(juce::Button* button) override;

private:
	DrSamplerPlugin* plugin;
	int soundIndex;
	fumeUI::UIContext& uiContext;

	fumeUI::KeyboardSlider gainSlider{ "Gain", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider panSlider{ "Pan", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider tuneSlider{ "Tune", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider decaySlider{ "Decay", &uiContext.extendedEdit.getUndoManager() };


	fumeUI::LabeledSliderContainer gainLabel{ gainSlider, "Gain" };
	fumeUI::LabeledSliderContainer panLabel{ panSlider, "Pan" };
	fumeUI::LabeledSliderContainer tuneLabel{ tuneSlider, "Tune" };
	fumeUI::LabeledSliderContainer decayLabel{ decaySlider, "Decay" };

	fumeUI::ParameterSliderAttachment gainSliderAttachment{ plugin->getSoundGainParameter(soundIndex), gainSlider};
	fumeUI::ParameterSliderAttachment panSliderAttachment{ plugin->getSoundPanParameter(soundIndex), panSlider};
	fumeUI::ParameterSliderAttachment tuneSliderAttachment{ plugin->getSoundTuneParameter(soundIndex), tuneSlider};
	fumeUI::ParameterSliderAttachment decaySliderAttachment{ plugin->getSoundDecayParameter(soundIndex), decaySlider};

	juce::TextButton loadSampleButton{ "Load" };
	juce::Label soundLabel{ "Sound", "Sound" };

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DrSamplerSoundComponent)
};

class DrSamplerPluginComponent : public TypedPluginComponent<DrSamplerPlugin>
{
public:
	DrSamplerPluginComponent(DrSamplerPlugin* plugin, fumeUI::UIContext& context);

	~DrSamplerPluginComponent() override = default;

	void resized() override;

private:
	std::vector<std::unique_ptr<DrSamplerSoundComponent>> soundComponents;
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DrSamplerPluginComponent)
};
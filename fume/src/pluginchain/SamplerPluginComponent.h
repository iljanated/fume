#pragma once

#include <JuceHeader.h>
#include "PluginWrapperComponent.h"
#include "UIContext.h"

namespace te = tracktion;

class SamplerPluginComponent : public TypedPluginComponent<te::SamplerPlugin>, public juce::Button::Listener
{
public:
	SamplerPluginComponent(te::SamplerPlugin* plugin, fumeUI::UIContext& context)
		: TypedPluginComponent(plugin, context, 500)
	{
		if (plugin != nullptr)
		{
			auto count = plugin->getNumSounds();

			if (count < 1)
			{
				juce::File sampleFile("C:\\Data\\Samples\\909\\909_bd\\909_bd.wav");

				int midiNote = 60;

				auto errorString = plugin->addSound(sampleFile.getFullPathName(),
					sampleFile.getFileNameWithoutExtension(),
					0.0,
					0.0,
					1.0f);

				jassert(errorString.isEmpty());

				plugin->setSoundParams(plugin->getNumSounds() - 1, midiNote, 0, 127);
			}
		}
	}

	~SamplerPluginComponent() override = default;

	void buttonClicked(juce::Button* button) override
	{
		
	}

private:

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SamplerPluginComponent)
};
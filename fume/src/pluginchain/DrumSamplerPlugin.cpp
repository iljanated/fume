#include "DrumSamplerPlugin.h"

DrumSamplerPlugin::DrumSamplerPlugin(te::PluginCreationInfo info)
	: te::SamplerPlugin(info)
{
	auto count = getNumSounds();

	if (count < soundCount)
	{
		for (int i = count; i < soundCount; ++i)
		{
			auto midiNote = midiStartNote + i;
			//juce::File sampleFile("C:\\Data\\Samples\\909\\909_bd\\909_bd.wav");
			auto errorString = addSound("",
				"",
				0.0,
				0.0,
				1.0f);
			jassert(errorString.isEmpty());
			setSoundParams(i, midiNote, midiNote, midiNote);
		}
	}
}

const char* DrumSamplerPlugin::xmlTypeName = "drumSampler";

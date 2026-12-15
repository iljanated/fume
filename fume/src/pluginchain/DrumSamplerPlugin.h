#pragma once

#include <JuceHeader.h>

namespace te = tracktion;

class DrumSamplerPlugin : public te::SamplerPlugin
{
public:
	DrumSamplerPlugin(te::PluginCreationInfo info);

	static const int soundCount = 10;
	static const int midiStartNote = 36;
    static const char* getPluginName() { return NEEDS_TRANS("DrumSampler"); }
    static const char* xmlTypeName;

    juce::String getName() const override { return TRANS("DrumSampler"); }
    juce::String getPluginType() override { return xmlTypeName; }
    juce::String getShortName(int) override { return "DrmSmplr"; }
    juce::String getSelectableDescription() override { return TRANS("DrumSampler"); }
    bool isSynth() override { return true; }

    int getNumOutputChannelsGivenInputs(int) override { return 2; }
    BusLayout getBusses() const override { return BusLayout::singleStereoInOut(); }
private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DrumSamplerPlugin)
};
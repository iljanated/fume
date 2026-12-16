#pragma once

#include <JuceHeader.h>

namespace te = tracktion;

class DrSamplerPlugin : public te::Plugin,
    private AsyncUpdater
{
public:
    DrSamplerPlugin(te::PluginCreationInfo);
    ~DrSamplerPlugin() override;

    //==============================================================================
    int getNumSounds() const;
    juce::String getSoundName(int index) const;
    void setSoundName(int index, const juce::String& name);
    te::AudioFile getSoundFile(int index) const;
    juce::String getSoundMedia(int index) const;
    int getKeyNote(int index) const;
    int getMinKey(int index) const;
    int getMaxKey(int index) const;
    float getSoundGainDb(int index) const;
    float getSoundPan(int index) const;
    float getSoundTune(int index) const;
    bool isSoundOpenEnded(int index) const;
    double getSoundStartTime(int index) const;
    double getSoundLength(int index) const;
    void setSoundExcerpt(int index, double start, double length);

    // returns an error
    juce::String addSound(const juce::String& sourcePathOrProjectID, const juce::String& name,
        double startTime, double length);
    void removeSound(int index);
    void setSoundParams(int index, int keyNote, int minNote, int maxNote);

    /// Automatable parameters of the first soundCount sounds, nullptr for other indices
    te::AutomatableParameter* getSoundGainParameter(int index) const;
    te::AutomatableParameter* getSoundPanParameter(int index) const;
    te::AutomatableParameter* getSoundTuneParameter(int index) const;
    te::AutomatableParameter* getSoundDecayParameter(int index) const;
    void setSoundOpenEnded(int index, bool isOpenEnded);
    void setSoundMedia(int index, const juce::String& sourcePathOrProjectID);

    void playNotes(const juce::BigInteger& keysDown);
    void allNotesOff();

    /// If the state has changed and an update is pending, do it synchronously now
    void flushPendingUpdates();

    static const int soundCount = 10;
    static const int midiStartNote = 36;

    //==============================================================================
    static const char* getPluginName() { return NEEDS_TRANS("DrSampler"); }
    static const char* xmlTypeName;

    juce::String getName() const override { return TRANS("DrSampler"); }
    juce::String getPluginType() override { return xmlTypeName; }
    juce::String getShortName(int) override { return "DrSmplr"; }
    juce::String getSelectableDescription() override { return TRANS("DrSampler"); }
    bool isSynth() override { return true; }

    int getNumOutputChannelsGivenInputs(int) override { return 2; }
    BusLayout getBusses() const override { return BusLayout::singleStereoInOut(); }
    void initialise(const te::PluginInitialisationInfo&) override;
    void deinitialise() override;
    void applyToBuffer(const te::PluginRenderContext&) override;

    //==============================================================================
    bool takesMidiInput() override { return true; }
    bool takesAudioInput() override { return true; }
    bool producesAudioWhenNoAudioInput() override { return true; }
    bool hasNameForMidiNoteNumber(int note, int midiChannel, juce::String& name) override;

    juce::Array<ReferencedItem> getReferencedItems() override;
    void reassignReferencedItem(const ReferencedItem&, te::ProjectItemRef newRef, double newStartTime) override;
    void sourceMediaChanged() override;

    void restorePluginStateFromValueTree(const juce::ValueTree&) override;

    //==============================================================================
    struct DrSamplerSound
    {
        DrSamplerSound(DrSamplerPlugin&, const juce::String& sourcePathOrProjectID, const juce::String& name,
            double startTime, double length);

        void setExcerpt(double startTime, double length);
        void refreshFile();

        DrSamplerPlugin& owner;
        juce::String source;
        juce::String name;
        int keyNote = -1, minNote = 0, maxNote = 0;
        int fileStartSample = 0, fileLengthSamples = 0;
        bool openEnded = false;
        double startTime = 0, length = 0;
        te::AudioFile audioFile;
        juce::AudioBuffer<float> audioData{ 2, 64 };

    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DrSamplerSound)
    };

private:
    //==============================================================================
    struct SampledNote;

    juce::Colour colour;
    juce::CriticalSection lock;
    juce::ReferenceCountedArray<SampledNote> playingNotes;
    juce::OwnedArray<DrSamplerSound> soundList;
    juce::BigInteger highlightedNotes;

    te::AutomatableParameter::Ptr gainParams[soundCount], panParams[soundCount], tuneParams[soundCount], decayParams[soundCount];
    juce::CachedValue<float> gainValues[soundCount], panValues[soundCount], tuneValues[soundCount], decayValues[soundCount];

    juce::ValueTree getSound(int index) const;
    void bindSoundValuesToState();
    float getLiveGainDb(int soundIndex) const;
    float getLivePan(int soundIndex) const;
    float getLiveTune(int soundIndex) const;
    float getLiveDecay(int soundIndex) const;

    void valueTreeChanged() override;
    void valueTreePropertyChanged(juce::ValueTree&, const juce::Identifier&) override;
    void handleAsyncUpdate() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DrSamplerPlugin)
};
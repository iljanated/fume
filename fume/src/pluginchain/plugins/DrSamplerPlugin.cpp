#include "DrSamplerPlugin.h"

// this must be high enough for low freq sounds not to click
static constexpr int minimumSamplesToPlayWhenStopping = 8;
static constexpr int maximumSimultaneousNotes = 32;
static constexpr int sampleFadeOutLength = 100;


struct DrSamplerPlugin::SampledNote : public ReferenceCountedObject
{
public:
    SampledNote(int midiNote, int keyNote_,
        float velocity,
        const te::AudioFile& file,
        double sampleRate,
        int sampleDelayFromBufferStart,
        const juce::AudioBuffer<float>& data,
        int lengthInSamples,
        bool openEnded_,
        int soundIndex_,
        float gainDb,
        float pan,
        float tune,
        float decay_)
        : note(midiNote),
        keyNote(keyNote_),
        offset(-sampleDelayFromBufferStart),
        sampleLengthInSamples(lengthInSamples),
        audioData(data),
        openEnded(openEnded_),
        soundIndex(soundIndex_),
        noteVelocity(velocity)
    {
        resampler[0].reset();
        resampler[1].reset();

		filePlaybackRatio = file.getSampleRate() / sampleRate;

		setGainAndPan(gainDb, pan);
		setTune(tune);
		setDecay(decay_);
    }

    void setGainAndPan(float gainDb, float pan)
    {
        const float volumeSliderPos = te::decibelsToVolumeFaderPosition(gainDb - (20.0f * (1.0f - noteVelocity)));
        getGainsFromVolumeFaderPositionAndPan(volumeSliderPos, pan, te::getDefaultPanLaw(), gains[0], gains[1]);
    }

	void setTune(float tune)
	{
        const double hz = juce::MidiMessage::getMidiNoteInHertz(note + tune);
        playbackRatio = hz / juce::MidiMessage::getMidiNoteInHertz(keyNote);
        playbackRatio *= filePlaybackRatio;
	}

	void setDecay(float decayAmount)
	{
		decay = juce::jlimit(0.0f, 1.0f, decayAmount);
		const int totalSamples = playbackRatio > 0.0
			? 1 + static_cast<int>(sampleLengthInSamples / playbackRatio)
			: 0;
		const int decaySamples = juce::roundToInt(totalSamples * decay);
		const int fadeSamples = std::min(sampleFadeOutLength, decaySamples);
		samplesLeftToPlay = decaySamples - fadeSamples;
		isFinished = decaySamples == 0;
	}

    void addNextBlock(juce::AudioBuffer<float>& outBuffer, int startSamp, int numSamples)
    {
        if (isFinished)
        {
            return;
        }

        if (offset < 0)
        {
            const int num = std::min(-offset, numSamples);
            startSamp += num;
            numSamples -= num;
            offset += num;
        }

        auto numSamps = std::min(numSamples, samplesLeftToPlay);

        if (numSamps > 0)
        {
            int numUsed = 0;

            for (int i = std::min(2, outBuffer.getNumChannels()); --i >= 0;)
            {
                numUsed = resampler[i]
                    .processAdding(playbackRatio,
                        audioData.getReadPointer(std::min(i, audioData.getNumChannels() - 1), offset),
                        outBuffer.getWritePointer(i, startSamp),
                        numSamps,
                        gains[i]);
            }

            offset += numUsed;
            samplesLeftToPlay -= numSamps;

            jassert(offset <= audioData.getNumSamples());
        }

        if (numSamples > numSamps && startFade > 0.0f)
        {
            startSamp += numSamps;
            numSamps = numSamples - numSamps;
            float endFade;

            if (numSamps > sampleFadeOutLength)
            {
                endFade = 0.0f;
                numSamps = sampleFadeOutLength;
            }
            else
            {
                endFade = std::max(0.0f, startFade - float(numSamps) / sampleFadeOutLength);
            }

            const int numSampsNeeded = 2 + juce::roundToInt((numSamps + 2) * playbackRatio);
            te::AudioScratchBuffer scratch(audioData.getNumChannels(), numSampsNeeded + 8);
            scratch.buffer.clear();
            const int availableSamples = std::max(0, std::min(numSampsNeeded, audioData.getNumSamples() - offset));

            for (int i = scratch.buffer.getNumChannels(); --i >= 0;)
            {
                if (availableSamples > 0)
                    scratch.buffer.copyFrom(i, 0, audioData, i, offset, availableSamples);
            }

            if (numSampsNeeded > 2)
                te::AudioFadeCurve::applyCrossfadeSection(scratch.buffer, 0, numSampsNeeded - 2,
                    te::AudioFadeCurve::linear, startFade, endFade);

            startFade = endFade;

            int numUsed = 0;

            for (int i = std::min(2, outBuffer.getNumChannels()); --i >= 0;)
                numUsed = resampler[i].processAdding(playbackRatio,
                    scratch.buffer.getReadPointer(std::min(i, scratch.buffer.getNumChannels() - 1)),
                    outBuffer.getWritePointer(i, startSamp),
                    numSamps, gains[i]);

            offset += numUsed;

            if (startFade <= 0.0f)
                isFinished = true;
        }
    }

	int keyNote = 36;
    juce::LagrangeInterpolator resampler[2];
	int note;
	int offset, samplesLeftToPlay = 0;
	const int sampleLengthInSamples;
	float gains[2] = { 0.0f, 0.0f };
	float tune = 0.0f;
	double filePlaybackRatio = 1.0;
    double playbackRatio = 1.0;
    const juce::AudioBuffer<float>& audioData;
    float lastVals[4] = { 0, 0, 0, 0 };
    float startFade = 1.0f;
    float decay = 1.0f;
	bool openEnded, isFinished = false;
    int soundIndex;
    float noteVelocity;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SampledNote)
};

//==============================================================================
DrSamplerPlugin::DrSamplerPlugin(te::PluginCreationInfo info) : Plugin(info)
{
    // Sounds restored from saved state are kept; only the missing ones are created
    for (int i = getNumSounds(); i < soundCount; ++i)
    {
        auto midiNote = midiStartNote + i;
        auto errorString = addSound("",
            "",
            0.0,
            0.0);
        jassert(errorString.isEmpty());
        setSoundParams(i, midiNote, midiNote, midiNote);
    }

    for (int i = 0; i < soundCount; ++i)
    {
        const auto gainId = "gainDb" + juce::String(i + 1);
        const auto panId = "pan" + juce::String(i + 1);
        const auto tuneId = "tune" + juce::String(i + 1);
        const auto decayId = "decay" + juce::String(i + 1);
        auto soundState = getSound(i);

        gainValues[i].referTo(soundState, te::IDs::gainDb, getUndoManager(), 0.0f);
        panValues[i].referTo(soundState, te::IDs::pan, getUndoManager(), 0.0f);
        tuneValues[i].referTo(soundState, te::IDs::tune, getUndoManager(), 0.0f);
        decayValues[i].referTo(soundState, juce::Identifier("decay"), getUndoManager(), 1.0f);

        gainParams[i] = addParam(gainId, TRANS("Gain") + " " + juce::String(i + 1),
            { -48.0f, 48.0f },
            [](float value) { return juce::String(value, 1) + " dB"; },
            [](const juce::String& text) { return text.getFloatValue(); });

        panParams[i] = addParam(panId, TRANS("Pan") + " " + juce::String(i + 1),
            { -1.0f, 1.0f },
            [](float value) { return juce::String(value, 2); },
            [](const juce::String& text) { return text.getFloatValue(); });

        tuneParams[i] = addParam(tuneId, TRANS("Tune") + " " + juce::String(i + 1),
            { -12.0f, 12.0f },
            [](float value) { return juce::String(value, 1) + " semitones"; },
            [](const juce::String& text) { return text.getFloatValue(); });

        decayParams[i] = addParam(decayId, TRANS("Decay") + " " + juce::String(i + 1),
            { 0.0f, 1.0f },
            [](float value) { return juce::String(value, 2); },
            [](const juce::String& text) { return text.getFloatValue(); });

        gainParams[i]->attachToCurrentValue(gainValues[i]);
        panParams[i]->attachToCurrentValue(panValues[i]);
        tuneParams[i]->attachToCurrentValue(tuneValues[i]);
        decayParams[i]->attachToCurrentValue(decayValues[i]);
    }

    triggerAsyncUpdate();
}

DrSamplerPlugin::~DrSamplerPlugin()
{
    notifyListenersOfDeletion();

    for (int i = 0; i < soundCount; ++i)
    {
        gainParams[i]->detachFromCurrentValue();
        panParams[i]->detachFromCurrentValue();
        tuneParams[i]->detachFromCurrentValue();
        decayParams[i]->detachFromCurrentValue();
    }
}

void DrSamplerPlugin::bindSoundValuesToState()
{
    for (int i = 0; i < soundCount; ++i)
    {
        auto soundState = getSound(i);
        gainValues[i].referTo(soundState, te::IDs::gainDb, getUndoManager(), 0.0f);
        panValues[i].referTo(soundState, te::IDs::pan, getUndoManager(), 0.0f);
        tuneValues[i].referTo(soundState, te::IDs::tune, getUndoManager(), 0.0f);
        decayValues[i].referTo(soundState, juce::Identifier("decay"), getUndoManager(), 1.0f);
    }
}

const char* DrSamplerPlugin::xmlTypeName = "drsampler";

void DrSamplerPlugin::valueTreeChanged()
{
    triggerAsyncUpdate();
    Plugin::valueTreeChanged();
}

void DrSamplerPlugin::valueTreePropertyChanged(juce::ValueTree& tree, const juce::Identifier& property)
{
    // These values are read live, so changing them through automation must not stop playing notes.
    if (property == te::IDs::gainDb || property == te::IDs::pan || property == te::IDs::tune
        || property == juce::Identifier("decay"))
    {
        return;
    }
    
    // rebuilds sounds
    Plugin::valueTreePropertyChanged(tree, property);
}

void DrSamplerPlugin::flushPendingUpdates()
{
    TRACKTION_ASSERT_MESSAGE_THREAD
        handleUpdateNowIfNeeded();
}

void DrSamplerPlugin::handleAsyncUpdate()
{
    juce::OwnedArray<DrSamplerSound> newSounds;

    auto numSounds = state.getNumChildren();

    for (int i = 0; i < numSounds; ++i)
    {
        auto v = getSound(i);

        if (v.hasType(te::IDs::SOUND))
        {
            auto s = new DrSamplerSound(*this,
                v[te::IDs::source].toString(),
                v[te::IDs::name],
                v[te::IDs::startTime],
                v[te::IDs::length]);

            s->keyNote = juce::jlimit(0, 127, static_cast<int> (v[te::IDs::keyNote]));
            s->minNote = juce::jlimit(0, 127, static_cast<int> (v[te::IDs::minNote]));
            s->maxNote = juce::jlimit(0, 127, static_cast<int> (v[te::IDs::maxNote]));
            s->openEnded = v[te::IDs::openEnded];

            newSounds.add(s);
        }
    }

    for (auto newSound : newSounds)
    {
        for (auto s : soundList)
        {
            if (s->source == newSound->source
                && s->startTime == newSound->startTime
                && s->length == newSound->length)
            {
                newSound->audioFile = s->audioFile;
                newSound->fileStartSample = s->fileStartSample;
                newSound->fileLengthSamples = s->fileLengthSamples;
                newSound->audioData = s->audioData;
            }
        }
    }

    {
        const juce::ScopedLock sl(lock);
        allNotesOff();
        soundList.swapWith(newSounds);

        sourceMediaChanged();
    }

    newSounds.clear();
    changed();
}

void DrSamplerPlugin::initialise(const te::PluginInitialisationInfo&)
{
    const juce::ScopedLock sl(lock);
    allNotesOff();
}

void DrSamplerPlugin::deinitialise()
{
    allNotesOff();
}

//==============================================================================
void DrSamplerPlugin::playNotes(const juce::BigInteger& keysDown)
{
    const juce::ScopedLock sl(lock);

    if (highlightedNotes != keysDown)
    {
        for (int i = playingNotes.size(); --i >= 0;)
            if ((!keysDown[playingNotes.getUnchecked(i)->note])
                && highlightedNotes[playingNotes.getUnchecked(i)->note]
                && !playingNotes.getUnchecked(i)->openEnded)
                playingNotes.getUnchecked(i)->samplesLeftToPlay = minimumSamplesToPlayWhenStopping;

        for (int note = 128; --note >= 0;)
        {
            if (keysDown[note] && !highlightedNotes[note])
            {
                for (auto ss : soundList)
                {
                    if (ss->minNote <= note
                        && ss->maxNote >= note
                        && ss->audioData.getNumSamples() > 0
                        && (!ss->audioFile.isNull())
                        && playingNotes.size() < maximumSimultaneousNotes)
                    {
                        const int soundIndex = soundList.indexOf(ss);

                        playingNotes.add(new SampledNote(note,
                            ss->keyNote,
                            0.75f,
                            ss->audioFile,
                            sampleRate,
                            0,
                            ss->audioData,
                            ss->fileLengthSamples,
                            ss->openEnded,
                            soundIndex,
                            getLiveGainDb(soundIndex),
                            getLivePan(soundIndex),
                            getLiveTune(soundIndex),
                            getLiveDecay(soundIndex)));
                    }
                }
            }
        }

        highlightedNotes = keysDown;
    }
}

void DrSamplerPlugin::allNotesOff()
{
    const juce::ScopedLock sl(lock);
    playingNotes.clear();
    highlightedNotes.clear();
}

void DrSamplerPlugin::applyToBuffer(const te::PluginRenderContext& fc)
{
    if (fc.destBuffer != nullptr)
    {
        SCOPED_REALTIME_CHECK

            const juce::ScopedLock sl(lock);

        te::clearChannels(*fc.destBuffer, 2, -1, fc.bufferStartSample, fc.bufferNumSamples);

        if (fc.bufferForMidiMessages != nullptr)
        {
            if (fc.bufferForMidiMessages->isAllNotesOff)
            {
                playingNotes.clear();
                highlightedNotes.clear();
            }

            for (auto& m : *fc.bufferForMidiMessages)
            {
                if (m.isNoteOn())
                {
                    const int note = m.getNoteNumber();
                    const int noteTimeSample = juce::roundToInt(m.getTimeStamp() * sampleRate);

                    for (auto playingNote : playingNotes)
                    {
                        if (playingNote->note == note && !playingNote->openEnded)
                        {
                            playingNote->samplesLeftToPlay = std::min(playingNote->samplesLeftToPlay,
                                std::max(minimumSamplesToPlayWhenStopping,
                                    noteTimeSample));
                            highlightedNotes.clearBit(note);
                        }
                    }

                    for (auto ss : soundList)
                    {
                        if (ss->minNote <= note
                            && ss->maxNote >= note
                            && ss->audioData.getNumSamples() > 0
                            && playingNotes.size() < maximumSimultaneousNotes)
                        {
                            highlightedNotes.setBit(note);

                            const int soundIndex = soundList.indexOf(ss);

                            playingNotes.add(new SampledNote(note,
                                ss->keyNote,
                                m.getVelocity() / 127.0f,
                                ss->audioFile,
                                sampleRate,
                                noteTimeSample,
                                ss->audioData,
                                ss->fileLengthSamples,
                                ss->openEnded,
                                soundIndex,
                                getLiveGainDb(soundIndex),
                                getLivePan(soundIndex),
                                getLiveTune(soundIndex),
                                getLiveDecay(soundIndex)));
                        }
                    }
                }
                else if (m.isNoteOff())
                {
                    const int note = m.getNoteNumber();
                    const int noteTimeSample = juce::roundToInt(m.getTimeStamp() * sampleRate);

                    for (auto playingNote : playingNotes)
                    {
                        if (playingNote->note == note && !playingNote->openEnded)
                        {
                            playingNote->samplesLeftToPlay = std::min(playingNote->samplesLeftToPlay,
                                std::max(minimumSamplesToPlayWhenStopping,
                                    noteTimeSample));

                            highlightedNotes.clearBit(note);
                        }
                    }
                }
                else if (m.isAllNotesOff() || m.isAllSoundOff())
                {
                    playingNotes.clear();
                    highlightedNotes.clear();
                }
            }
        }

        for (int i = playingNotes.size(); --i >= 0;)
        {
            auto sn = playingNotes.getUnchecked(i);
			sn->setTune(getLiveTune(sn->soundIndex));
            sn->setGainAndPan(getLiveGainDb(sn->soundIndex), getLivePan(sn->soundIndex));
            sn->addNextBlock(*fc.destBuffer, fc.bufferStartSample, fc.bufferNumSamples);

            if (sn->isFinished)
                playingNotes.remove(i);
        }
    }
}

//==============================================================================
int DrSamplerPlugin::getNumSounds() const
{
    return std::accumulate(state.begin(), state.end(), 0,
        [](int total, auto v) { return total + (v.hasType(te::IDs::SOUND) ? 1 : 0); });
}

juce::String DrSamplerPlugin::getSoundName(int index) const
{
    return getSound(index)[te::IDs::name];
}

void DrSamplerPlugin::setSoundName(int index, const juce::String& n)
{
    getSound(index).setProperty(te::IDs::name, n, getUndoManager());
}

bool DrSamplerPlugin::hasNameForMidiNoteNumber(int note, int, juce::String& noteName)
{
    juce::String s;

    {
        const juce::ScopedLock sl(lock);

        for (auto ss : soundList)
        {
            if (ss->minNote <= note && ss->maxNote >= note)
            {
                if (s.isNotEmpty())
                    s << " + " << ss->name;
                else
                    s = ss->name;
            }
        }
    }

    noteName = s;
    return true;
}

te::AudioFile DrSamplerPlugin::getSoundFile(int index) const
{
    const juce::ScopedLock sl(lock);

    if (auto s = soundList[index])
        return s->audioFile;

    return te::AudioFile(edit.engine);
}

juce::String DrSamplerPlugin::getSoundMedia(int index) const
{
    const juce::ScopedLock sl(lock);

    if (auto s = soundList[index])
        return s->source;

    return {};
}

int DrSamplerPlugin::getKeyNote(int index) const { return getSound(index)[te::IDs::keyNote]; }
int DrSamplerPlugin::getMinKey(int index) const { return getSound(index)[te::IDs::minNote]; }
int DrSamplerPlugin::getMaxKey(int index) const { return getSound(index)[te::IDs::maxNote]; }
float DrSamplerPlugin::getSoundGainDb(int index) const
{
    if (auto param = getSoundGainParameter(index))
    {
        return param->getCurrentBaseValue();
    }

    return 0.0f;
}

float DrSamplerPlugin::getSoundPan(int index) const
{
    if (auto param = getSoundPanParameter(index))
    {
        return param->getCurrentBaseValue();
    }

    return 0.0f;
}

float DrSamplerPlugin::getSoundTune(int index) const
{
    if (auto param = getSoundTuneParameter(index))
    {
        return param->getCurrentBaseValue();
    }

    return 0.0f;
}

te::AutomatableParameter* DrSamplerPlugin::getSoundGainParameter(int index) const
{
    return juce::isPositiveAndBelow(index, soundCount) ? gainParams[index].get() : nullptr;
}

te::AutomatableParameter* DrSamplerPlugin::getSoundPanParameter(int index) const
{
    return juce::isPositiveAndBelow(index, soundCount) ? panParams[index].get() : nullptr;
}

te::AutomatableParameter* DrSamplerPlugin::getSoundTuneParameter(int index) const
{
    return juce::isPositiveAndBelow(index, soundCount) ? tuneParams[index].get() : nullptr;
}

te::AutomatableParameter* DrSamplerPlugin::getSoundDecayParameter(int index) const
{
    return juce::isPositiveAndBelow(index, soundCount) ? decayParams[index].get() : nullptr;
}

// Audio thread helpers, must be called with the lock held
float DrSamplerPlugin::getLiveGainDb(int soundIndex) const
{
    if (auto param = getSoundGainParameter(soundIndex))
    {
        return param->getCurrentValue();
    }

    return 0.0f;
}

float DrSamplerPlugin::getLivePan(int soundIndex) const
{
    if (auto param = getSoundPanParameter(soundIndex))
    {
        return param->getCurrentValue();
    }

    return 0.0f;
}

float DrSamplerPlugin::getLiveTune(int soundIndex) const
{
    if (auto param = getSoundTuneParameter(soundIndex))
    {
        return param->getCurrentValue();
    }

    return 0.0f;
}

float DrSamplerPlugin::getLiveDecay(int soundIndex) const
{
    if (auto param = getSoundDecayParameter(soundIndex))
    {
        return param->getCurrentValue();
    }

    return 1.0f;
}

double DrSamplerPlugin::getSoundStartTime(int index) const { return getSound(index)[te::IDs::startTime]; }
bool DrSamplerPlugin::isSoundOpenEnded(int index) const { return getSound(index)[te::IDs::openEnded]; }

double DrSamplerPlugin::getSoundLength(int index) const
{
    const double l = getSound(index)[te::IDs::length];

    if (l == 0.0)
    {
        const juce::ScopedLock sl(lock);

        if (auto s = soundList[index])
            return s->length;
    }

    return l;
}

juce::String DrSamplerPlugin::addSound(const juce::String& source, const juce::String& name,
    double startTime, double length)
{
    if (getNumSounds() >= soundCount)
        return TRANS("Can't load any more samples");

    auto v = te::createValueTree(te::IDs::SOUND,
        te::IDs::source, source,
        te::IDs::name, name,
        te::IDs::startTime, startTime,
        te::IDs::length, length,
        te::IDs::keyNote, 72,
        te::IDs::minNote, 72 - 24,
        te::IDs::maxNote, 72 + 24,
        te::IDs::gainDb, 0.0f,
        te::IDs::pan, 0.0f,
        te::IDs::tune, 0.0f,
        juce::Identifier("decay"), 1.0f);

    state.addChild(v, -1, getUndoManager());

    if (gainParams[0] != nullptr)
        bindSoundValuesToState();

    return {};
}

void DrSamplerPlugin::removeSound(int index)
{
    state.removeChild(index, getUndoManager());
    bindSoundValuesToState();

    const juce::ScopedLock sl(lock);
    playingNotes.clear();
    highlightedNotes.clear();
}

void DrSamplerPlugin::setSoundParams(int index, int keyNote, int minNote, int maxNote)
{
    auto um = getUndoManager();

    auto v = getSound(index);
    v.setProperty(te::IDs::keyNote, juce::jlimit(0, 127, keyNote), um);
    v.setProperty(te::IDs::minNote, juce::jlimit(0, 127, std::min(minNote, maxNote)), um);
    v.setProperty(te::IDs::maxNote, juce::jlimit(0, 127, std::max(minNote, maxNote)), um);
}

void DrSamplerPlugin::setSoundExcerpt(int index, double start, double length)
{
    auto um = getUndoManager();

    auto v = getSound(index);
    v.setProperty(te::IDs::startTime, start, um);
    v.setProperty(te::IDs::length, length, um);
}

void DrSamplerPlugin::setSoundOpenEnded(int index, bool b)
{
    auto um = getUndoManager();

    auto v = getSound(index);
    v.setProperty(te::IDs::openEnded, b, um);
}

void DrSamplerPlugin::setSoundMedia(int index, const juce::String& source)
{
    auto v = getSound(index);
    v.setProperty(te::IDs::source, source, getUndoManager());
    triggerAsyncUpdate();
}

juce::ValueTree DrSamplerPlugin::getSound(int soundIndex) const
{
    int index = 0;

    for (auto v : state)
        if (v.hasType(te::IDs::SOUND))
            if (index++ == soundIndex)
                return v;

    return {};
}

//==============================================================================
juce::Array<te::Exportable::ReferencedItem> DrSamplerPlugin::getReferencedItems()
{
    juce::Array<ReferencedItem> results;

    // must be careful to generate this list in the right order..
    for (int i = 0; i < getNumSounds(); ++i)
    {
        auto v = getSound(i);

        Exportable::ReferencedItem ref;
        ref.itemRef = te::ProjectItemID::fromProperty(v, te::IDs::source);
        ref.firstTimeUsed = v[te::IDs::startTime];
        ref.lengthUsed = v[te::IDs::length];
        results.add(ref);
    }

    return results;
}

void DrSamplerPlugin::reassignReferencedItem(const ReferencedItem& item, te::ProjectItemRef newRef, double newStartTime)
{
    auto index = getReferencedItems().indexOf(item);

    if (index >= 0)
    {
        auto um = getUndoManager();
        auto v = getSound(index);

        if (newRef.isProjectItemID())
        {
            v.setProperty(te::IDs::source, newRef.toString(), um);
            v.setProperty(te::IDs::startTime, static_cast<double> (v[te::IDs::startTime]) - newStartTime, um);
        }
        else
        {
            auto newFile = newRef.resolve(edit.engine);
            v.setProperty(te::IDs::source, newFile.getFullPathName(), um);
        }
    }
    else
    {
        jassertfalse;
    }
}

void DrSamplerPlugin::sourceMediaChanged()
{
    const juce::ScopedLock sl(lock);

    for (auto s : soundList)
        s->refreshFile();
}

void DrSamplerPlugin::restorePluginStateFromValueTree(const juce::ValueTree& v)
{
    te::copyValueTree(state, v, getUndoManager());
    bindSoundValuesToState();
}

//==============================================================================
DrSamplerPlugin::DrSamplerSound::DrSamplerSound(DrSamplerPlugin& sf,
    const juce::String& source_,
    const juce::String& name_,
    const double startTime_,
    const double length_)
    : owner(sf),
    source(source_),
    name(name_),
    startTime(startTime_),
    length(length_),
    audioFile(owner.edit.engine, te::SourceFileReference::findFileFromString(owner.edit, source))
{
    setExcerpt(startTime_, length_);

    keyNote = audioFile.getInfo().loopInfo.getRootNote();

    if (keyNote < 0)
        keyNote = 72;

    maxNote = keyNote + 24;
    minNote = keyNote - 24;
}

void DrSamplerPlugin::DrSamplerSound::setExcerpt(double startTime_, double length_)
{
    // CRASH_TRACER

        if (!audioFile.isValid())
        {
            audioFile = te::AudioFile(owner.edit.engine, te::SourceFileReference::findFileFromString(owner.edit, source));

#if JUCE_DEBUG
            if (!audioFile.isValid() && te::ProjectItemID(source).isValid())
                DBG("Failed to find media: " << source);
#endif
        }

    if (audioFile.isValid())
    {
        const double minLength = 32.0 / audioFile.getSampleRate();

        startTime = juce::jlimit(0.0, audioFile.getLength() - minLength, startTime_);

        if (length_ > 0)
            length = juce::jlimit(minLength, audioFile.getLength() - startTime, length_);
        else
            length = audioFile.getLength();

        fileStartSample = juce::roundToInt(startTime * audioFile.getSampleRate());
        fileLengthSamples = juce::roundToInt(length * audioFile.getSampleRate());

        if (auto reader = owner.engine.getAudioFileManager().cache.createReader(audioFile))
        {
            audioData.setSize(audioFile.getNumChannels(), fileLengthSamples + 32);
            audioData.clear();

            auto audioDataChannels = te::ChannelConfiguration::canonical(audioFile.getNumChannels());
            auto channelsToUse = te::ChannelConfiguration::stereo();

            int total = fileLengthSamples;
            int offset = 0;

            while (total > 0)
            {
                const int numThisTime = std::min(8192, total);
                reader->setReadPosition(fileStartSample + offset);

                if (!reader->readSamples(numThisTime, audioData, audioDataChannels, offset, channelsToUse, 2000))
                {
                    jassertfalse;
                    break;
                }

                offset += numThisTime;
                total -= numThisTime;
            }
        }
        else
        {
            audioData.clear();
        }

        // add a quick fade-in if needed..
        int fadeLen = 0;
        for (int i = audioData.getNumChannels(); --i >= 0;)
        {
            const float* d = audioData.getReadPointer(i);

            if (std::abs(*d) > 0.01f)
                fadeLen = 30;
        }

        if (fadeLen > 0)
            te::AudioFadeCurve::applyCrossfadeSection(audioData, 0, fadeLen, te::AudioFadeCurve::concave, 0.0f, 1.0f);
    }
    else
    {
        audioFile = te::AudioFile(owner.edit.engine);
    }
}

void DrSamplerPlugin::DrSamplerSound::refreshFile()
{
    audioFile = te::AudioFile(owner.edit.engine);
    setExcerpt(startTime, length);
}

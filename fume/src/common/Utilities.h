#pragma once

#include <JuceHeader.h>

#pragma once

namespace te = tracktion;
using namespace std::literals;

namespace FumeIDs
{
	static const juce::Identifier ZoomX("fume_zoomX");
	static const juce::Identifier ZoomY("fume_zoomY");
	static const juce::Identifier ScrollX("fume_scrollX");
	static const juce::Identifier ScrollY("fume_scrollY");
	static const juce::Identifier CursorX("fume_cursorX");
	static const juce::Identifier CursorY("fume_cursorY");
	static const juce::Identifier NoteLength("fume_noteLength");
	static const juce::Identifier NoteVelocity("fume_noteVelocity");
	static const juce::Identifier CursorSnapLevel("fume_cursorSnapLevel");
	static const juce::Identifier CursorSnapUseTriplet("fume_cursorSnapUseTriplet");
	static const juce::Identifier NextSnapLevel("fume_nextSnapLevel");
	static const juce::Identifier NextSnapUseTriplet("fume_nextSnapUseTriplet");
	static const juce::Identifier SongLength("fume_songLength");
	static const juce::Identifier DefaultToolStateCategory("fume_default_toolstate_category");
	static const juce::Identifier TrackListToolWriteToolStateCategory("fume_tracklist_toolwrite_toolstate_category");
	static const juce::Identifier TrackListCopyToolState("fume_tracklist_copy_toolstate");
	static const juce::Identifier TrackListGlueToolState("fume_tracklist_glue_toolstate");
	static const juce::Identifier TrackListPasteToolState("fume_tracklist_paste_toolstate");
	static const juce::Identifier TrackListResizeToolState("fume_tracklist_resize_toolstate");
	static const juce::Identifier TrackListDeleteToolState("fume_tracklist_delete_toolstate");
	static const juce::Identifier TrackListMoveToolState("fume_tracklist_move_toolstate");
	static const juce::Identifier TrackListSliceToolState("fume_tracklist_slice_toolstate");
	static const juce::Identifier TrackListWriteToolState("fume_tracklist_write_toolstate");
	static const juce::Identifier TrackListSelectToolState("fume_tracklist_select_toolstate");
	static const juce::Identifier TrackListZoomToolState("fume_tracklist_zoom_toolstate");
	static const juce::Identifier MidiClipDeleteToolState("fume_midiclip_delete_toolstate");
	static const juce::Identifier MidiClipMoveToolState("fume_midiclip_move_toolstate");
	static const juce::Identifier MidiClipSelectToolState("fume_midiclip_select_toolstate");
	static const juce::Identifier MidiClipWriteToolState("fume_midiclip_write_toolstate");
	static const juce::Identifier MidiClipZoomToolState("fume_midiclip_zoom_toolstate");
}

namespace fumeUI
{
	extern const double timelineBeatWidth;
	extern const double timelineSecondsPerPixel;
	extern const int timelineMinimumPixelsPerSnap;
	extern const int timelineHeaderMinimumPixelsPerSnap;
	extern const int timelineTrackHeight;
	extern const int timelineTrackHeadWidth;
	extern const int timelineTimelineHeight;
	extern const double midiEditorSecondsPerPixel;
	extern const int midiEditorMinimumPixelsPerSnap;
	extern const int midiEditorHeaderMinimumPixelsPerSnap;
	extern const int midiEditorNoteHeight;
	extern const int midiEditorTimelineHeight;
	extern const int midiEditorPianoRollWidth;
	extern const int scrollPadding;
	extern const int inputRefreshHz;
	extern const int inputRepeatDelayFrames;
	extern const int inputRepeatFrames;
	extern const float zoomStepSize;

	void makeComponentVisibleInViewport(juce::Viewport& viewport, juce::Component& component, int padding = fumeUI::scrollPadding);

	juce::String beatToString(te::core::tempo::BarsAndBeats barsAndBeats, bool useTriplets);

	class FlexibleComponent : public juce::Component {
	public:
		virtual ~FlexibleComponent() = default;
		virtual int getMinimumWidth() const = 0;
		virtual int getMinimumHeight() const = 0;
	};

	class WrappingFocusTraverser : public juce::KeyboardFocusTraverser
	{
	public:
		juce::Component* getNextComponent(juce::Component* current) override
		{
			// Try normal forward traversal first
			if (auto* next = juce::KeyboardFocusTraverser::getNextComponent(current))
			{
				return next;
			}
			// If nullptr (reached the end), wrap around to the first component in the container
			if (auto* container = current->findFocusContainer())
			{
				return getDefaultComponent(container);
			}
			return nullptr;
		}

		juce::Component* getPreviousComponent(juce::Component* current) override
		{
			if (auto* container = current->findFocusContainer())
			{
				auto* first = getDefaultComponent(container);
				if (first == nullptr)
					return nullptr;

				auto* last = first;
				auto* next = first;

				while ((next = juce::KeyboardFocusTraverser::getNextComponent(next)) != nullptr && next != first)
					last = next;

				// Force wrap when moving backwards from the first traversable component.
				if (current == first)
					return last;

				// Otherwise use normal backward traversal.
				if (auto* prev = juce::KeyboardFocusTraverser::getPreviousComponent(current))
					return prev;

				return last;
			}

			return juce::KeyboardFocusTraverser::getPreviousComponent(current);
		}
	};
}

namespace fumeHelpers
{
	// BpmRemapValueSource is a ValueSource that wraps a TempoSetting and remaps the edit when the bpm is changed.
	struct BpmRemapValueSource : public juce::Value::ValueSource,
		private juce::ValueTree::Listener
	{
		BpmRemapValueSource(te::Edit& e, te::TempoSetting& t)
			: edit(e), tempo(t), state(t.state)
		{
			state.addListener(this);
		}

		~BpmRemapValueSource() override { state.removeListener(this); }

		juce::var getValue() const override
		{
			return tempo.getBpm();
		}

		void setValue(const juce::var& newValue) override
		{
			double newBpm = static_cast<double> (newValue);
			if (juce::approximatelyEqual(newBpm, tempo.getBpm()))
			{
				return;
			}

			te::EditTimecodeRemapperSnapshot snap;
			snap.savePreChangeState(edit);

			tempo.setBpm(newBpm);

			snap.remapEdit(edit);
		}

		void valueTreePropertyChanged(juce::ValueTree&, const juce::Identifier& prop) override
		{
			if (prop == te::IDs::bpm)
			{
				sendChangeMessage(true);
			}
		}

		te::Edit& edit;
		te::TempoSetting& tempo;
		juce::ValueTree state;
	};

	static inline int getTrackIndex(te::Edit& edit, te::Track* track)
	{
		int audioTrackIndex = 0;

		for (auto* at : te::getAudioTracks(edit))
		{
			if (at == track)
			{
				return audioTrackIndex;
			}
			audioTrackIndex++;
		}
		return -1;
	}

	static inline te::TimecodeSnapType getBestSnapType(
		te::TimecodeDisplayFormat& displayFormat,
		int minPixels,
		te::TempoSetting& tempo,
		te::TimeDuration onScreenTimePerPixel,
		bool& isTripletOverride)
	{
		auto type = displayFormat.type;
		if (type >= te::TimecodeType::fps24 && (1.0 / displayFormat.getSubSecondDivisions()) / onScreenTimePerPixel.inSeconds() > 2)
		{
			return te::TimecodeSnapType(type, 1);
		}
		auto numSnapTypes = displayFormat.getNumSnapTypes();

		for (int i = 0; i < numSnapTypes; ++i)
		{
			te::TimecodeSnapType snap(type, i);
			auto res = snap.getApproxIntervalTime(tempo, isTripletOverride);
			auto pixels = res.inSeconds() / onScreenTimePerPixel.inSeconds();

			if (pixels >= minPixels)
			{
				return snap;
			}
		}

		return displayFormat.getSnapType(numSnapTypes - 1);
	}
}

//==============================================================================
namespace Helpers
{
	template<typename ObjectType>
	struct AsyncValueTreeItem
	{
		using InitFunctionType = std::function<std::unique_ptr<ObjectType>(const juce::ValueTree&)>;

		AsyncValueTreeItem(const juce::ValueTree& v, InitFunctionType initFunc)
			: state(v), initFunction(std::move(initFunc))
		{
			assert(initFunction);
			initialiser.setFunction([this] { object = initFunction(state); });
			initialiser.triggerAsyncUpdate();
		}

		ObjectType* getObject()
		{
			return object.get();
		}

		const juce::ValueTree state;

	private:
		InitFunctionType initFunction;
		te::AsyncCaller initialiser;
		std::unique_ptr<ObjectType> object;
	};

	template<typename ContainerType>
	auto findObjectForState(const ContainerType& container, const juce::ValueTree& state)
		-> decltype (container.getFirst())
	{
		for (auto c : container)
			if (c->state == state)
				return c;

		return {};
	}

	struct AsyncResizer
	{
		AsyncResizer(juce::Component& comp)
		{
			resizer.setFunction([c = juce::Component::SafePointer<Component>(&comp)]
				{
					if (c)
						c->resized();
				});
		}

		void resizeAsync()
		{
			resizer.triggerAsyncUpdate();
		}

	private:
		te::AsyncCaller resizer;
	};

	static inline void addAndMakeVisible(Component& parent, const Array<Component*>& children)
	{
		for (auto c : children)
			parent.addAndMakeVisible(c);
	}

	static inline String getStringOrDefault(const String& stringToTest, const String& stringToReturnIfEmpty)
	{
		return stringToTest.isEmpty() ? stringToReturnIfEmpty : stringToTest;
	}

	static inline File findRecentEdit(const File& dir)
	{
		auto files = dir.findChildFiles(File::findFiles, false, "*.tracktionedit");

		if (files.size() > 0)
		{
			files.sort();
			return files.getLast();
		}

		return {};
	}
}

//==============================================================================
namespace PlayHeadHelpers
{
	// Quick-and-dirty function to format a timecode string
	static inline String timeToTimecodeString(double seconds)
	{
		auto millisecs = roundToInt(seconds * 1000.0);
		auto absMillisecs = std::abs(millisecs);

		return String::formatted("%02d:%02d:%02d.%03d",
			millisecs / 3600000,
			(absMillisecs / 60000) % 60,
			(absMillisecs / 1000) % 60,
			absMillisecs % 1000);
	}

	// Quick-and-dirty function to format a bars/beats string
	static inline String quarterNotePositionToBarsBeatsString(double quarterNotes, int numerator, int denominator)
	{
		if (numerator == 0 || denominator == 0)
			return "1|1|000";

		auto quarterNotesPerBar = ((double)numerator * 4.0 / (double)denominator);
		auto beats = (fmod(quarterNotes, quarterNotesPerBar) / quarterNotesPerBar) * numerator;

		auto bar = ((int)quarterNotes) / quarterNotesPerBar + 1;
		auto beat = ((int)beats) + 1;
		auto ticks = ((int)(fmod(beats, 1.0) * 960.0 + 0.5));

		return String::formatted("%d|%d|%03d", bar, beat, ticks);
	}

	// Returns a textual description of a CurrentPositionInfo
	static inline String getTimecodeDisplay(const AudioPlayHead::CurrentPositionInfo& pos)
	{
		MemoryOutputStream displayText;

		displayText << String(pos.bpm, 2) << " bpm, "
			<< pos.timeSigNumerator << '/' << pos.timeSigDenominator
			<< "  -  " << timeToTimecodeString(pos.timeInSeconds)
			<< "  -  " << quarterNotePositionToBarsBeatsString(pos.ppqPosition,
				pos.timeSigNumerator,
				pos.timeSigDenominator);

		if (pos.isRecording)
			displayText << "  (recording)";
		else if (pos.isPlaying)
			displayText << "  (playing)";
		else
			displayText << "  (stopped)";

		return displayText.toString();
	}
}

//==============================================================================
namespace EngineHelpers
{
	inline te::Project::Ptr createTempProject(te::Engine& engine)
	{
		auto file = engine.getTemporaryFileManager().getTempDirectory().getChildFile("temp_project").withFileExtension(te::projectFileSuffix);
		te::ProjectManager::TempProject tempProject(engine.getProjectManager(), file, true);
		return tempProject.project;
	}

	inline void showAudioDeviceSettings(te::Engine& engine)
	{
		DialogWindow::LaunchOptions o;
		o.dialogTitle = TRANS("Audio Settings");
		o.dialogBackgroundColour = LookAndFeel::getDefaultLookAndFeel().findColour(ResizableWindow::backgroundColourId);
		o.content.setOwned(new AudioDeviceSelectorComponent(engine.getDeviceManager().deviceManager,
			0, 512, 1, 512, false, false, true, true));
		o.content->setSize(400, 600);
		o.launchAsync();
	}

	inline void browseForAudioFile(te::Engine& engine, std::function<void(const File&)> fileChosenCallback)
	{
		auto fc = std::make_shared<FileChooser>("Please select an audio file to load...",
			engine.getPropertyStorage().getDefaultLoadSaveDirectory("pitchAndTimeExample"),
			engine.getAudioFileFormatManager().readFormatManager.getWildcardForAllFormats());

		fc->launchAsync(FileBrowserComponent::openMode + FileBrowserComponent::canSelectFiles,
			[fc, &engine, callback = std::move(fileChosenCallback)](const FileChooser&)
			{
				const auto f = fc->getResult();

				if (f.existsAsFile())
					engine.getPropertyStorage().setDefaultLoadSaveDirectory("pitchAndTimeExample", f.getParentDirectory());

				callback(f);
			});
	}

	inline void removeAllClips(te::AudioTrack& track)
	{
		auto clips = track.getClips();

		for (int i = clips.size(); --i >= 0;)
			clips.getUnchecked(i)->removeFromParent();
	}

	inline te::AudioTrack* getOrInsertAudioTrackAt(te::Edit& edit, int index)
	{
		edit.ensureNumberOfAudioTracks(index + 1);
		return te::getAudioTracks(edit)[index];
	}

	inline te::WaveAudioClip::Ptr loadAudioFileAsClip(te::Edit& edit, const File& file)
	{
		// Find the first track and delete all clips from it
		if (auto track = getOrInsertAudioTrackAt(edit, 0))
		{
			removeAllClips(*track);

			// Add a new clip to this track
			te::AudioFile audioFile(edit.engine, file);

			if (audioFile.isValid())
				if (auto newClip = track->insertWaveClip(file.getFileNameWithoutExtension(), file,
					{ { {}, te::TimeDuration::fromSeconds(audioFile.getLength()) }, {} }, false))
					return newClip;
		}

		return {};
	}

	template<typename ClipType>
	typename ClipType::Ptr loopAroundClip(ClipType& clip)
	{
		auto& transport = clip.edit.getTransport();
		transport.setLoopRange(clip.getEditTimeRange());
		transport.looping = true;
		transport.setPosition(0s);
		transport.play(false);

		return clip;
	}

	enum class ReturnToStart { no, yes };

	inline void togglePlay(te::Edit& edit, ReturnToStart rts = ReturnToStart::no)
	{
		auto& transport = edit.getTransport();

		if (transport.isPlaying())
			transport.stop(false, false);
		else
		{
			if (rts == ReturnToStart::yes)
				transport.playFromStart(true);
			else
				transport.play(false);
		}
	}

	inline void toggleRecord(te::Edit& edit)
	{
		auto& transport = edit.getTransport();

		if (transport.isRecording())
			transport.stop(true, false);
		else
			transport.record(false);
	}

	inline void armTrack(te::AudioTrack& t, bool arm, int position = 0)
	{
		auto& edit = t.edit;
		for (auto instance : edit.getAllInputDevices())
			if (te::isOnTargetTrack(*instance, t, position))
				instance->setRecordingEnabled(t.itemID, arm);
	}

	inline bool isTrackArmed(te::AudioTrack& t, int position = 0)
	{
		auto& edit = t.edit;
		for (auto instance : edit.getAllInputDevices())
			if (te::isOnTargetTrack(*instance, t, position))
				return instance->isRecordingEnabled(t.itemID);

		return false;
	}

	inline bool isInputMonitoringEnabled(te::AudioTrack& t, int position = 0)
	{
		for (auto instance : t.edit.getAllInputDevices())
			if (te::isOnTargetTrack(*instance, t, position))
				return instance->isLivePlayEnabled(t);

		return false;
	}

	inline void enableInputMonitoring(te::AudioTrack& t, bool im, int position = 0)
	{
		if (isInputMonitoringEnabled(t, position) != im)
		{
			for (auto instance : t.edit.getAllInputDevices())
			{
				if (te::isOnTargetTrack(*instance, t, position))
				{
					if (auto mode = instance->getInputDevice().getMonitorMode();
						mode == te::InputDevice::MonitorMode::on || mode == te::InputDevice::MonitorMode::off)
					{
						instance->getInputDevice().setMonitorMode(mode == te::InputDevice::MonitorMode::on
							? te::InputDevice::MonitorMode::off
							: te::InputDevice::MonitorMode::on);
					}
				}
			}
		}
	}

	inline bool trackHasInput(te::AudioTrack& t, int position = 0)
	{
		auto& edit = t.edit;
		for (auto instance : edit.getAllInputDevices())
			if (te::isOnTargetTrack(*instance, t, position))
				return true;

		return false;
	}

	inline std::unique_ptr<juce::KnownPluginList::PluginTree> createPluginTree(te::Engine& engine)
	{
		auto& list = engine.getPluginManager().knownPluginList;

		if (auto tree = list.createTree(list.getTypes(), KnownPluginList::sortByManufacturer))
			return tree;

		return {};
	}

	inline void removeFXPlugins(te::AudioTrack& track)
	{
		for (auto p : track.pluginList.getPlugins())
			if (p != track.getVolumePlugin() && p != track.getLevelMeterPlugin())
				p->removeFromParent();
	}
}

//==============================================================================
class FlaggedAsyncUpdater : public AsyncUpdater
{
public:
	//==============================================================================
	void markAndUpdate(bool& flag) { flag = true; triggerAsyncUpdate(); }

	bool compareAndReset(bool& flag) noexcept
	{
		if (!flag)
			return false;

		flag = false;
		return true;
	}
};

//==============================================================================
struct Thumbnail : public Component
{
	Thumbnail(te::TransportControl& tc)
		: transport(tc)
	{
		cursorUpdater.setCallback([this]
			{
				updateCursorPosition();

				if (smartThumbnail.isGeneratingProxy() || smartThumbnail.isOutOfDate())
					repaint();
			});
		cursor.setFill(findColour(Label::textColourId));
		addAndMakeVisible(cursor);

		pendingCursorTo.setFill(juce::Colours::cyan);
		addChildComponent(pendingCursorTo);

		pendingCursorAt.setFill(juce::Colours::lightgreen);
		addChildComponent(pendingCursorAt);
	}

	void start()
	{
		cursorUpdater.startTimerHz(25);
	}

	void setFile(const te::AudioFile& file)
	{
		smartThumbnail.setNewFile(file);
		cursorUpdater.startTimerHz(25);
		repaint();
	}

	void setQuantisation(std::optional<int> numBars)
	{
		quantisationNumBars = numBars;
	}

	void paint(Graphics& g) override
	{
		auto r = getLocalBounds();
		const auto colour = findColour(Label::textColourId);

		if (smartThumbnail.isGeneratingProxy())
		{
			g.setColour(colour.withMultipliedBrightness(0.9f));
			g.drawText("Creating proxy: " + String(roundToInt(smartThumbnail.getProxyProgress() * 100.0f)) + "%",
				r, Justification::centred);

		}
		else
		{
			const float brightness = smartThumbnail.isOutOfDate() ? 0.4f : 0.66f;
			g.setColour(colour.withMultipliedBrightness(brightness));
			smartThumbnail.drawChannels(g, r, { 0s, te::TimePosition::fromSeconds(smartThumbnail.getTotalLength()) }, 1.0f);
		}
	}

	void mouseDown(const MouseEvent& e) override
	{
		positionToJumpAt = {};

		transport.setUserDragging(true);
		mouseDrag(e);
	}

	void mouseDrag(const MouseEvent& e) override
	{
		if (!e.mouseWasDraggedSinceMouseDown())
			return;

		jassert(getWidth() > 0);
		const float proportion = e.position.x / static_cast<float> (getWidth());
		transport.setPosition(toPosition(transport.getLoopRange().getLength()) * proportion);
	}

	void mouseUp(const MouseEvent& e) override
	{
		transport.setUserDragging(false);

		if (e.mouseWasDraggedSinceMouseDown())
			return;

		if (auto epc = transport.edit.getCurrentPlaybackContext())
		{
			auto& ts = transport.edit.tempoSequence;

			// Simple quantisation for demo purposes here
			//  1. Quantise the position to jump to
			//  2. Quantise the time to jump to it
			const float proportion = e.position.x / static_cast<float> (getWidth());
			auto positionToJumpTo = toPosition(transport.getLoopRange().getLength()) * proportion;

			if (quantisationNumBars)
			{
				positionToJumpTo = roundToNearest(toPosition(transport.getLoopRange().getLength()) * proportion, ts, *quantisationNumBars);
				positionToJumpAt = roundUp(epc->getPosition(), ts, *quantisationNumBars);
			}
			else
			{
				positionToJumpAt = {};
			}

			epc->postPosition(positionToJumpTo, positionToJumpAt);
		}
	}

private:
	//==============================================================================
	// In JUCE 9, Drawable is no longer a Component so DrawableRectangle can't be
	// used as a child cursor. This mimics the parts of its interface we need.
	struct CursorComponent : public Component
	{
		CursorComponent() { setInterceptsMouseClicks(false, false); }
		void setFill(Colour c) { colour = c; repaint(); }
		void setRectangle(juce::Rectangle<float> r) { setBounds(r.getSmallestIntegerContainer()); }
		void paint(Graphics& g) override { g.fillAll(colour); }

		Colour colour;
	};

	te::TransportControl& transport;
	te::SmartThumbnail smartThumbnail{ transport.engine, te::AudioFile(transport.engine), *this, nullptr };
	CursorComponent cursor, pendingCursorTo, pendingCursorAt;
	te::LambdaTimer cursorUpdater;
	std::optional<int> quantisationNumBars;
	std::optional<te::TimePosition> positionToJumpAt;

	static te::TimePosition roundTo(te::TimePosition pos, const te::TempoSequence& ts, int quantisationNumBars, double adjustment)
	{
		const auto barsBeats = ts.toBarsAndBeats(pos);
		const auto nearestBar = static_cast<int> ((barsBeats.getTotalBars() / quantisationNumBars) + adjustment)
			* quantisationNumBars;

		return ts.toTime(te::tempo::BarsAndBeats{ nearestBar });
	}

	static te::TimePosition roundToNearest(te::TimePosition pos, const te::TempoSequence& ts, int quantisationNumBars)
	{
		return roundTo(pos, ts, quantisationNumBars, 0.5 - 1.0e-10);
	}

	static te::TimePosition roundUp(te::TimePosition pos, const te::TempoSequence& ts, int quantisationNumBars)
	{
		return roundTo(pos, ts, quantisationNumBars, 1.0 - 1.0e-10);
	}

	void updateCursorPosition()
	{
		const auto loopLength = transport.getLoopRange().getLength().inSeconds();
		const auto proportion = juce::exactlyEqual(loopLength, 0.0) ? 0.0 : transport.getPosition().inSeconds() / loopLength;

		auto r = getLocalBounds().toFloat();
		const float x = r.getWidth() * float(proportion);
		cursor.setRectangle(r.withWidth(2.0f).withX(x));

		// Pending cursor
		pendingCursorTo.setVisible(false);
		pendingCursorAt.setVisible(false);

		if (quantisationNumBars)
		{
			if (auto epc = transport.edit.getCurrentPlaybackContext())
			{
				if (auto pendingChange = epc->getPendingPositionChange())
				{
					{
						const auto pendingProportion = juce::exactlyEqual(loopLength, 0.0) ? 0.0 : pendingChange->inSeconds() / loopLength;
						const float pendingX = r.getWidth() * float(pendingProportion);
						pendingCursorTo.setRectangle(r.withWidth(2.0f).withX(pendingX));
						pendingCursorTo.setVisible(true);
					}

					{
						const auto pendingAtProportion = juce::exactlyEqual(loopLength, 0.0) ? 0.0 : positionToJumpAt->inSeconds() / loopLength;
						const float pendingX = r.getWidth() * float(pendingAtProportion);
						pendingCursorAt.setRectangle(r.withWidth(2.0f).withX(pendingX));
						pendingCursorAt.setVisible(true);
					}
				}
			}
		}
	}
};
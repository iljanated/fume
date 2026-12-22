#pragma once
#include <JuceHeader.h>
#include "TrackComponent.h"
#include "UIContext.h"
#include "ToolState.h"
#include "TrackListCursorComponent.h"

namespace te = tracktion;

class TrackListComponent : public juce::Component,
    private te::ValueTreeObjectList<Helpers::AsyncValueTreeItem<TrackComponent>>,
	private juce::Timer,
    public juce::ChangeListener,
	public TrackListToolable
{
public:
    //==============================================================================
    TrackListComponent(fumeUI::UIContext& context, juce::Viewport& v);

    ~TrackListComponent() override;

    //==============================================================================
    void paint(juce::Graphics& g) override;

    // callbacks

    void resized() override;
    void changeListenerCallback(juce::ChangeBroadcaster* source) override;
    void focusGained(FocusChangeType cause) override;
    void focusLost(FocusChangeType cause) override;
	bool keyPressed(const juce::KeyPress& key) override;

	bool keyStateChanged(bool isKeyDown) override
	{
		if (toolStateManager.keyStateChanged(isKeyDown))
		{
			return true;
		}
		return false;
	}

    // tracks
	int getTrackCount() const { return objects.size(); }
	te::AudioTrack* getTrackAt(int index) const;

	void lassoSelectionChanged(SelectedItemSet<te::Clip*>& newSelection) override;

	te::engine::TimecodeSnapType getCursorSnapType() const override { return snapType; }

	// toolable

	fumeUI::UIContext& getUIContext() override
	{
		return uiContext; 
	}

	juce::Point<float> getZoom() const override
	{
		auto& extendedEdit = uiContext.extendedEdit;
		return juce::Point<float>(extendedEdit.getZoomX(), extendedEdit.getZoomY());
	}

	void setZoom(const juce::Point<float>& zoom) override
	{
		auto& extendedEdit = uiContext.extendedEdit;
		extendedEdit.setZoomX(zoom.getX());
		extendedEdit.setZoomY(zoom.getY());
	}

	void showCursor(bool visible) override
	{ 
		cursorComponent.setVisible(visible);
	}

	juce::Point<double> getCursorPosition() const override
	{
		auto& extendedEdit = uiContext.extendedEdit;
		return juce::Point<double>(extendedEdit.getCursorX(), extendedEdit.getCursorY());
	}

	juce::Point<int> cursorToPixelPosition(juce::Point<double>& cursorPosition) override
	{
		auto& extendedEdit = uiContext.extendedEdit;
		auto secondsPerPixel = extendedEdit.getSecondsPerPixel();
		auto trackHeight = extendedEdit.getTrackHeight();
		return juce::Point<int>(static_cast<int>(cursorPosition.getX() / secondsPerPixel), static_cast<int>(cursorPosition.getY() * trackHeight));
	}

	void moveLassoPosition(juce::Point<double>& cursorPosition, juce::Point<int> delta) override
	{
		auto deltaX = delta.getX();

		if (deltaX != 0)
		{
			auto& extendedEdit = uiContext.extendedEdit;

			auto timePosition = te::TimePosition::fromSeconds(cursorPosition.getX());
			auto timeOffset = te::TimeDuration::fromSeconds(0.0001);

			auto const snapType = getCursorSnapType();
			auto& tempoSequence = extendedEdit.getTempoSequence();

			auto newX = cursorPosition.getX();

			if (deltaX > 0)
			{
				newX = snapType.roundTimeUp(timePosition + timeOffset, tempoSequence).inSeconds();
			}
			else
			{
				newX = snapType.roundTimeDown(timePosition - timeOffset, tempoSequence).inSeconds();
			}

			cursorPosition.setX(std::clamp(newX, 0.0, extendedEdit.getEdit().getMaximumLength().inSeconds()));

			extendedEdit.setCursorX(cursorPosition.getX());
		}

		cursorPosition.setY(std::clamp(cursorPosition.getY() + delta.getY(), 0.0, static_cast<double>(getTrackCount())));
	}

	juce::Component* getLassoParentComponent() override
	{
		return this;
	}

	int getRowHeight() const override
	{
		auto& extendedEdit = uiContext.extendedEdit;
		return extendedEdit.getTrackHeight();
	}

	void findLassoItemsInArea(Array<te::Clip*>& itemsFound, const Rectangle<int>& area) override;
	te::Clip* findItemAtCursorPosition() override;

private:
    //==============================================================================
	juce::Viewport& viewport;
    fumeUI::UIContext& uiContext;
	te::TimePosition transportPosition;
	Helpers::AsyncResizer asyncResizer{ *this };
	te::engine::TimecodeSnapType snapType{ te::engine::TimecodeType::barsBeats, 1 };
	ToolStateManager toolStateManager;
	TrackListCursorComponent cursorComponent{ uiContext, *this };
	juce::ValueTree tempoSequenceState;

	std::map<int, juce::String> toolWriteMap {
		{ 0, FumeIDs::SliceToolState.toString() },
		{ 1, FumeIDs::GlueToolState.toString() }
		};

	void activateToolState(ToolState* newState);

    bool isSuitableType(const juce::ValueTree& v) const override;
    Helpers::AsyncValueTreeItem<TrackComponent>* createNewObject(const juce::ValueTree& v) override;
    void deleteObject(Helpers::AsyncValueTreeItem<TrackComponent>* obj) override;
    void newObjectAdded(Helpers::AsyncValueTreeItem<TrackComponent>*) override;
    void objectRemoved(Helpers::AsyncValueTreeItem<TrackComponent>*) override;
    void objectOrderChanged() override;

    void valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged, const juce::Identifier& property) override;

    void timerCallback() override;

	void updateCurrentPositionMarker();
	void updateSnapType();
	void updateBounds();

	void setToolWriteFromState();

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListComponent)
};

#pragma once

#include <JuceHeader.h>
#include "UIContext.h"
#include "InputComponents.h"
#include "CardinalFocusTraverser.h"

class TrackHeaderComponent : public juce::Component
{
public:
	TrackHeaderComponent(te::AudioTrack& track, fumeUI::UIContext& context) : track(track), uiContext(context)
	{
		auto plugins = track.pluginList.getPluginsOfType<te::VolumeAndPanPlugin>();
		jassert(plugins.size() > 0);
		volumeAndPanPlugin = plugins[plugins.size() - 1];
		volumeSliderAttachment = std::make_unique<fumeUI::ParameterSliderAttachment>(volumeAndPanPlugin->volParam, volumeSlider);
		panSliderAttachment = std::make_unique<fumeUI::ParameterSliderAttachment>(volumeAndPanPlugin->panParam, panSlider);
		muteButtonAttachment = std::make_unique<fumeUI::TrackMuteButtonAttachment>(track, muteButton);
		soloButtonAttachment = std::make_unique<fumeUI::TrackSoloButtonAttachment>(track, soloButton);
	
		addAndMakeVisible(label);

		volumeSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
		volumeSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
		addAndMakeVisible(volumeSlider);

		panSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
		panSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
		addAndMakeVisible(panSlider);

		muteButton.setHasFocusOutline(true);
		addAndMakeVisible(muteButton);
		soloButton.setHasFocusOutline(true);
		addAndMakeVisible(soloButton);

	}
	~TrackHeaderComponent() override = default;
	
	void resized() override
	{
		auto localBounds = getLocalBounds();
		auto height = localBounds.getHeight();
		soloButton.setBounds(localBounds.removeFromRight(height));
		muteButton.setBounds(localBounds.removeFromRight(height));
		volumeSlider.setBounds(localBounds.removeFromRight(height));
		panSlider.setBounds(localBounds.removeFromRight(height));
		label.setBounds(localBounds);
	}

private:
	fumeUI::UIContext& uiContext;
    te::AudioTrack& track;
	te::VolumeAndPanPlugin* volumeAndPanPlugin = nullptr;
	fumeUI::KeyboardSlider volumeSlider{ "Volume", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider panSlider{ "Pan", &uiContext.extendedEdit.getUndoManager() };
	juce::ToggleButton muteButton{ "Mute" };
	juce::ToggleButton soloButton{ "Solo" };
	std::unique_ptr<fumeUI::ParameterSliderAttachment> volumeSliderAttachment;
	std::unique_ptr<fumeUI::ParameterSliderAttachment> panSliderAttachment;
	std::unique_ptr<fumeUI::TrackMuteButtonAttachment> muteButtonAttachment;
	std::unique_ptr<fumeUI::TrackSoloButtonAttachment> soloButtonAttachment;
	juce::Label label{ {}, track.getName() };


	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackHeaderComponent)
};

class TrackHeadersComponent : public juce::Component,
    private te::ValueTreeObjectList<Helpers::AsyncValueTreeItem<TrackHeaderComponent>>
{
public:
	TrackHeadersComponent(fumeUI::UIContext& context);
    ~TrackHeadersComponent() override;

    void paint(juce::Graphics& g) override;

    void resized() override;

	bool keyPressed(const juce::KeyPress& key) override;

	void focusGained(FocusChangeType cause) override;

	void setTrackOffset(int offset);

private:
    Helpers::AsyncResizer asyncResizer{ *this };
	fumeUI::UIContext& uiContext;
    int trackOffset = 0;
	fumeUI::CardinalFocusTraverser focusTraverser;

    bool isSuitableType(const juce::ValueTree& v) const override;
    Helpers::AsyncValueTreeItem<TrackHeaderComponent>* createNewObject(const juce::ValueTree& v) override;
    void deleteObject(Helpers::AsyncValueTreeItem<TrackHeaderComponent>* obj) override;
    void newObjectAdded(Helpers::AsyncValueTreeItem<TrackHeaderComponent>*) override;
    void objectRemoved(Helpers::AsyncValueTreeItem<TrackHeaderComponent>*) override;
    void objectOrderChanged() override;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackHeadersComponent)
};
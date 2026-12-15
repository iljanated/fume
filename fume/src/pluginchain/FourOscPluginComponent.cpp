#include "FourOscPluginComponent.h"

OscComponent::OscComponent(fumeUI::UIContext& context, te::FourOscPlugin::OscParams* params)
	: uiContext(context), params(params)
{
	params->waveShapeValue = juce::jlimit(0, 5, params->waveShapeValue.get());
	waveShapeSlider.setValue(params->waveShapeValue.get(), juce::dontSendNotification);
	waveShapeSlider.getValueObject().referTo(params->waveShapeValue.getPropertyAsValue());

	waveShapeSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
	addAndMakeVisible(waveShapeLabel);

	pwmSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	pwmSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(pwmLabel);

	levelSlider.setSkewFactorFromMidPoint(-12.0f);
	levelSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	levelSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(levelLabel);

	panSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	panSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(panLabel);

	coarseTuneSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
	addAndMakeVisible(coarseTuneLabel);

	fineTuneSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	fineTuneSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(fineTuneLabel);

	unisonSlider.setRange(1.0, 8.0, 1.0);
	// force initialisation of voicesValue
	params->voicesValue = juce::jlimit(1, 8, params->voicesValue.get());
	unisonSlider.setValue(params->voicesValue.get(), juce::dontSendNotification);
	unisonSlider.getValueObject().referTo(params->voicesValue.getPropertyAsValue());

	unisonSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
	addAndMakeVisible(unisonLabel);

	detuneSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	detuneSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(detuneLabel);

	spreadSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	spreadSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(spreadLabel);
}

void OscComponent::resized()
{
	auto localBounds = getLocalBounds();

	juce::FlexBox flexBox;
	flexBox.flexDirection = juce::FlexBox::Direction::row;

	flexBox.items.add(juce::FlexItem(waveShapeLabel).withFlex(1.0f).withMargin(1.0f));
	flexBox.items.add(juce::FlexItem(pwmLabel).withFlex(1.0f).withMargin(1.0f));
	flexBox.items.add(juce::FlexItem(levelLabel).withFlex(1.0f).withMargin(1.0f));
	flexBox.items.add(juce::FlexItem(panLabel).withFlex(1.0f).withMargin(1.0f));
	flexBox.items.add(juce::FlexItem(coarseTuneLabel).withFlex(1.0f).withMargin(1.0f));
	flexBox.items.add(juce::FlexItem(fineTuneLabel).withFlex(1.0f).withMargin(1.0f));
	flexBox.items.add(juce::FlexItem(unisonLabel).withFlex(1.0f).withMargin(1.0f));
	flexBox.items.add(juce::FlexItem(detuneLabel).withFlex(1.0f).withMargin(1.0f));
	flexBox.items.add(juce::FlexItem(spreadLabel).withFlex(1.0f).withMargin(1.0f));

	flexBox.performLayout(localBounds);
}

FourOscPluginComponent::FourOscPluginComponent(te::FourOscPlugin* plugin, fumeUI::UIContext& context)
	: TypedPluginComponent(plugin, context, 500)
{
	// filter 

	filterTypeSlider.setValue(plugin->filterTypeValue, juce::dontSendNotification);
	filterTypeSlider.getValueObject().referTo(plugin->filterTypeValue.getPropertyAsValue());

	filterTypeSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
	addAndMakeVisible(filterTypeLabel);

	filterCutOffSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	filterCutOffSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(filterCutOffLabel);
	filterResonanceSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	filterResonanceSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(filterResonanceLabel);
	filterEnvAmountSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	filterEnvAmountSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(filterEnvAmountLabel);
	filterKeyTrackSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	filterKeyTrackSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(filterKeyTrackLabel);
	filterVelocityAmountSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	filterVelocityAmountSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(filterVelocityAmountLabel);
	filterSlopeSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
	addAndMakeVisible(filterSlopeLabel);
	addAndMakeVisible(filterADSRComponent);

	ampADSRComponent.getAttackSlider().setSkewFactorFromMidPoint(3.0);
	ampADSRComponent.getDecaySlider().setSkewFactorFromMidPoint(0.75);
	ampADSRComponent.getReleaseSlider().setSkewFactorFromMidPoint(0.75);

	addAndMakeVisible(osc1Component);
	addAndMakeVisible(osc2Component);
	addAndMakeVisible(osc3Component);
	addAndMakeVisible(osc4Component);


	addAndMakeVisible(env1Component);
	addAndMakeVisible(env2Component);

	addAndMakeVisible(ampADSRComponent);

	// distortion controls

	distortionToggleButton.setToggleState(plugin->distortionOnValue, juce::dontSendNotification);
	distortionToggleButton.addListener(this);
	distortionToggleButton.setHasFocusOutline(true);
	addAndMakeVisible(distortionToggleButton);

	distortionDriveSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	distortionDriveSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(distortionDriveLabel);

	// chorus controls
	chorusToggleButton.setToggleState(plugin->chorusOnValue, juce::dontSendNotification);
	chorusToggleButton.addListener(this);
	chorusToggleButton.setHasFocusOutline(true);
	addAndMakeVisible(chorusToggleButton);

	chorusSpeedSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	chorusSpeedSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(chorusSpeedLabel);

	chorusDepthSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	chorusDepthSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(chorusDepthLabel);

	chorusWidthSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	chorusWidthSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(chorusWidthLabel);

	chorusMixSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	chorusMixSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(chorusMixLabel);

	// delay controls
	delayToggleButton.setToggleState(plugin->delayOnValue, juce::dontSendNotification);
	delayToggleButton.addListener(this);
	delayToggleButton.setHasFocusOutline(true);
	addAndMakeVisible(delayToggleButton);

	// force initialisation of voicesValue
	plugin->delayValue = juce::jlimit(0.0f, 4.0f, plugin->delayValue.get());
	delayTimeSlider.setRange(0.0, 4.0, 0.01);
	delayTimeSlider.setValue(plugin->delayValue, juce::dontSendNotification);
	delayTimeSlider.getValueObject().referTo(plugin->delayValue.getPropertyAsValue());
	delayTimeSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
	addAndMakeVisible(delayTimeLabel);

	delayFeedbackSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	delayFeedbackSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(delayFeedbackLabel);

	delayCrossfeedSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	delayCrossfeedSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(delayCrossfeedLabel);

	delayMixSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	delayMixSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(delayMixLabel);

	// reverb controls
	reverbToggleButton.setToggleState(plugin->reverbOnValue, juce::dontSendNotification);
	reverbToggleButton.addListener(this);
	reverbToggleButton.setHasFocusOutline(true);
	addAndMakeVisible(reverbToggleButton);

	reverbSizeSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	reverbSizeSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(reverbSizeLabel);

	reverbDampingSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	reverbDampingSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(reverbDampingLabel);

	reverbWidthSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	reverbWidthSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(reverbWidthLabel);

	reverbMixSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	reverbMixSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(reverbMixLabel);
}

void FourOscPluginComponent::resized()
{
	auto localBounds = juce::Rectangle(0, 0, getWidth(), getHeight());

	juce::FlexBox oscFlexBox;

	oscFlexBox.flexDirection = juce::FlexBox::Direction::column;

	oscFlexBox.items.add(juce::FlexItem(osc1Component).withFlex(1.0f).withMargin(1.0f));
	oscFlexBox.items.add(juce::FlexItem(osc2Component).withFlex(1.0f).withMargin(1.0f));
	oscFlexBox.items.add(juce::FlexItem(osc3Component).withFlex(1.0f).withMargin(1.0f));
	oscFlexBox.items.add(juce::FlexItem(osc4Component).withFlex(1.0f).withMargin(1.0f));

	juce::FlexBox filterFlexBox;
	filterFlexBox.flexDirection = juce::FlexBox::Direction::row;
	filterFlexBox.flexWrap = juce::FlexBox::Wrap::wrap;
	filterFlexBox.items.add(juce::FlexItem(filterTypeLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	filterFlexBox.items.add(juce::FlexItem(filterCutOffLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	filterFlexBox.items.add(juce::FlexItem(filterResonanceLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	filterFlexBox.items.add(juce::FlexItem(filterEnvAmountLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	filterFlexBox.items.add(juce::FlexItem(filterKeyTrackLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	filterFlexBox.items.add(juce::FlexItem(filterVelocityAmountLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	filterFlexBox.items.add(juce::FlexItem(filterSlopeLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	filterFlexBox.items.add(juce::FlexItem(filterADSRComponent).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));

	juce::FlexBox topFlexBox;
	topFlexBox.flexDirection = juce::FlexBox::Direction::row;
	topFlexBox.items.add(juce::FlexItem(oscFlexBox).withFlex(3.0f).withMargin(1.0f));
	topFlexBox.items.add(juce::FlexItem(filterFlexBox).withFlex(2.0f).withMargin(1.0f));

	juce::FlexBox distortionFlexBox;
	distortionFlexBox.flexDirection = juce::FlexBox::Direction::row;
	distortionFlexBox.flexWrap = juce::FlexBox::Wrap::wrap;
	distortionFlexBox.items.add(juce::FlexItem(distortionToggleButton).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	distortionFlexBox.items.add(juce::FlexItem(distortionDriveLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));

	juce::FlexBox chorusFlexBox;
	chorusFlexBox.flexDirection = juce::FlexBox::Direction::row;
	chorusFlexBox.flexWrap = juce::FlexBox::Wrap::wrap;
	chorusFlexBox.items.add(juce::FlexItem(chorusToggleButton).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	chorusFlexBox.items.add(juce::FlexItem(chorusSpeedLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	chorusFlexBox.items.add(juce::FlexItem(chorusDepthLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	chorusFlexBox.items.add(juce::FlexItem(chorusWidthLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	chorusFlexBox.items.add(juce::FlexItem(chorusMixLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));

	juce::FlexBox delayFlexBox;
	delayFlexBox.flexDirection = juce::FlexBox::Direction::row;
	delayFlexBox.flexWrap = juce::FlexBox::Wrap::wrap;
	delayFlexBox.items.add(juce::FlexItem(delayToggleButton).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	delayFlexBox.items.add(juce::FlexItem(delayTimeLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	delayFlexBox.items.add(juce::FlexItem(delayFeedbackLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	delayFlexBox.items.add(juce::FlexItem(delayCrossfeedLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	delayFlexBox.items.add(juce::FlexItem(delayMixLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));

	juce::FlexBox reverbFlexBox;
	reverbFlexBox.flexDirection = juce::FlexBox::Direction::row;
	reverbFlexBox.flexWrap = juce::FlexBox::Wrap::wrap;
	reverbFlexBox.items.add(juce::FlexItem(reverbToggleButton).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	reverbFlexBox.items.add(juce::FlexItem(reverbSizeLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	reverbFlexBox.items.add(juce::FlexItem(reverbDampingLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	reverbFlexBox.items.add(juce::FlexItem(reverbWidthLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));
	reverbFlexBox.items.add(juce::FlexItem(reverbMixLabel).withFlex(1.0f).withMinWidth(50.0f).withMargin(1.0f));

	juce::FlexBox bottomFlexBox;
	bottomFlexBox.flexDirection = juce::FlexBox::Direction::row;
	bottomFlexBox.items.add(juce::FlexItem(ampADSRComponent).withFlex(1.0f).withMargin(1.0f));
	bottomFlexBox.items.add(juce::FlexItem(env1Component).withFlex(1.0f).withMargin(1.0f));
	bottomFlexBox.items.add(juce::FlexItem(env2Component).withFlex(1.0f).withMargin(1.0f));
	bottomFlexBox.items.add(juce::FlexItem(distortionFlexBox).withFlex(1.0f).withMargin(1.0f));
	bottomFlexBox.items.add(juce::FlexItem(chorusFlexBox).withFlex(1.0f).withMargin(1.0f));
	bottomFlexBox.items.add(juce::FlexItem(delayFlexBox).withFlex(1.0f).withMargin(1.0f));
	bottomFlexBox.items.add(juce::FlexItem(reverbFlexBox).withFlex(1.0f).withMargin(1.0f));

	juce::FlexBox vertFlexBox;
	vertFlexBox.flexDirection = juce::FlexBox::Direction::column;
	vertFlexBox.items.add(juce::FlexItem(topFlexBox).withFlex(3.0f).withMargin(1.0f));
	vertFlexBox.items.add(juce::FlexItem(bottomFlexBox).withFlex(1.0f).withMargin(1.0f));

	vertFlexBox.performLayout(localBounds);
}

void FourOscPluginComponent::buttonClicked(juce::Button* button)
{
	auto plugin = static_cast<te::FourOscPlugin*>(getPlugin());

	if (button == &distortionToggleButton)
	{
		plugin->distortionOnValue = distortionToggleButton.getToggleState();
	}
	else if (button == &chorusToggleButton)
	{
		plugin->chorusOnValue = chorusToggleButton.getToggleState();
	}
	else if (button == &delayToggleButton)
	{
		plugin->delayOnValue = delayToggleButton.getToggleState();
	}
	else if (button == &reverbToggleButton)
	{
		plugin->reverbOnValue = reverbToggleButton.getToggleState();
	}
}

#include "MidiClipOptionsComponent.h"

MidiClipOptionsComponent::MidiClipOptionsComponent(fumeUI::UIMidiClipContext& context)
	: clipContext(context), focusTraverser(context, this)
{
	setWantsKeyboardFocus(true);

	snapLevel.referTo(state, FumeIDs::CursorSnapLevel, nullptr, 7);
	nextSnapLevel.referTo(state, FumeIDs::NextSnapLevel, nullptr, 7);

	snapSlider.setValue(snapLevel.get(), juce::dontSendNotification);
	snapSlider.getValueObject().referTo(snapLevel.getPropertyAsValue());

	nextSnapSlider.setValue(nextSnapLevel.get(), juce::dontSendNotification);
	nextSnapSlider.getValueObject().referTo(nextSnapLevel.getPropertyAsValue());

	snapSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
	nextSnapSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);

	addAndMakeVisible(snapLabel);
	addAndMakeVisible(snapSlider);
	addAndMakeVisible(nextSnapLabel);
	addAndMakeVisible(nextSnapSlider);
}

void MidiClipOptionsComponent::resized()
{
	auto localBounds = getLocalBounds();

	juce::FlexBox fb;
	fb.flexDirection = juce::FlexBox::Direction::row;
	fb.items.add(juce::FlexItem(snapLabel).withFlex(1.0f));
	fb.items.add(juce::FlexItem(snapSlider).withFlex(1.0f));
	fb.items.add(juce::FlexItem(nextSnapLabel).withFlex(1.0f));
	fb.items.add(juce::FlexItem(nextSnapSlider).withFlex(1.0f));

	fb.performLayout(localBounds.toFloat());
}

void MidiClipOptionsComponent::focusGained(FocusChangeType cause)
{
	juce::ignoreUnused(cause);
	juce::MessageManager::callAsync([safeThis = juce::Component::SafePointer<MidiClipOptionsComponent>(this)]
		{
			if (safeThis == nullptr)
				return;
			if (auto* defaultComponent = safeThis->focusTraverser.getDefaultComponent(safeThis.getComponent()))
				defaultComponent->grabKeyboardFocus();
		});
}

bool MidiClipOptionsComponent::keyPressed(const juce::KeyPress& key)
{
	if (focusTraverser.keyPressed(key))
	{
		return true;
	}
	return false;
}

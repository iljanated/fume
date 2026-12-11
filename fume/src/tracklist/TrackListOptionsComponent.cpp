#include "TrackListOptionsComponent.h"

TrackListOptionsComponent::TrackListOptionsComponent(fumeUI::UIContext& context)
	: context(context), focusTraverser(context, this)
{
	setWantsKeyboardFocus(true);

	activeToolWrite.referTo(state, FumeIDs::TrackListToolWriteToolStateCategory, nullptr, 0);
	activeToolWriteSlider.setValue(activeToolWrite.get(), juce::dontSendNotification);
	activeToolWriteSlider.getValueObject().referTo(activeToolWrite.getPropertyAsValue());

	addAndMakeVisible(activeToolWriteSlider);
	activeToolWriteSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);


}

void TrackListOptionsComponent::resized()
{
	auto localBounds = getLocalBounds();

	juce::FlexBox fb;
	fb.flexDirection = juce::FlexBox::Direction::row;
	fb.items.add(juce::FlexItem(activeToolWriteSlider).withFlex(1.0f));

	fb.performLayout(localBounds.toFloat());
}

void TrackListOptionsComponent::focusGained(FocusChangeType cause)
{
	juce::ignoreUnused(cause);
	juce::MessageManager::callAsync([safeThis = juce::Component::SafePointer<TrackListOptionsComponent>(this)]
		{
			if (safeThis == nullptr)
				return;
			if (auto* defaultComponent = safeThis->focusTraverser.getDefaultComponent(safeThis.getComponent()))
				defaultComponent->grabKeyboardFocus();
		});
}

bool TrackListOptionsComponent::keyPressed(const juce::KeyPress& key)
{
	if (focusTraverser.keyPressed(key))
	{
		return true;
	}
	return false;
}

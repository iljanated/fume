#include "DrSamplerPluginComponent.h"
#include "SampleSelectorModal.h"

DrSamplerSoundComponent::DrSamplerSoundComponent(DrSamplerPlugin* plugin, int soundIndex, fumeUI::UIContext& context)
	: plugin(plugin), soundIndex(soundIndex), uiContext(context)
{
	gainSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	gainSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(gainLabel);

	panSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	panSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(panLabel);

	tuneSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	tuneSlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(tuneLabel);

	decaySlider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
	decaySlider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
	addAndMakeVisible(decayLabel);

	loadSampleButton.addListener(this);
	addAndMakeVisible(loadSampleButton);
	addAndMakeVisible(soundLabel);
}

DrSamplerSoundComponent::~DrSamplerSoundComponent()
{
	loadSampleButton.removeListener(this);
}

void DrSamplerSoundComponent::resized()
{
	auto localBounds = getLocalBounds().reduced(5);

	auto flexBox = juce::FlexBox();
	flexBox.flexDirection = juce::FlexBox::Direction::column;

	flexBox.items.add(juce::FlexItem(gainLabel).withFlex(1.0f));
	flexBox.items.add(juce::FlexItem(panLabel).withFlex(1.0f));
	flexBox.items.add(juce::FlexItem(tuneLabel).withFlex(1.0f));
	flexBox.items.add(juce::FlexItem(decayLabel).withFlex(1.0f));
	flexBox.items.add(juce::FlexItem(loadSampleButton).withFlex(1.0f));
	flexBox.items.add(juce::FlexItem(soundLabel).withFlex(1.0f));

	flexBox.performLayout(localBounds);
}

void DrSamplerSoundComponent::buttonClicked(juce::Button* button)
{
	auto modalParent = getTopLevelComponent();

	auto* sampleSelectorModal = new SampleSelectorModal(uiContext);
	sampleSelectorModal->centreWithSize(300, 200);
	modalParent->addAndMakeVisible(sampleSelectorModal);

	juce::Component::SafePointer<DrSamplerSoundComponent> safeThis(this);
	auto callback = juce::ModalCallbackFunction::create([safeThis, sampleSelectorModal](int returnValue)
		{
			if (safeThis != nullptr && returnValue == 1)
			{
				auto file = sampleSelectorModal->getSelectedFile();
				if (file.existsAsFile())
				{
					safeThis->plugin->setSoundMedia(safeThis->soundIndex, file.getFullPathName());
				}
				safeThis->grabKeyboardFocus();
			}
		});

	sampleSelectorModal->enterModalState(true, callback, true);
}

DrSamplerPluginComponent::DrSamplerPluginComponent(DrSamplerPlugin* plugin, fumeUI::UIContext& context)
	: TypedPluginComponent(plugin, context, 500)
{
	if (plugin != nullptr)
	{
		for (int i = 0; i < plugin->getNumSounds(); ++i)
		{
			auto soundComponent = std::make_unique<DrSamplerSoundComponent>(plugin, i, getUIContext());
			addAndMakeVisible(*soundComponent);
			soundComponents.push_back(std::move(soundComponent));
		}
	}
}

void DrSamplerPluginComponent::resized()
{
	auto localBounds = getLocalBounds();
	int soundWidth = 50;

	auto flexBox = juce::FlexBox();
	flexBox.flexDirection = juce::FlexBox::Direction::row;

	for (auto& soundComponent : soundComponents)
	{
		flexBox.items.add(juce::FlexItem(*soundComponent).withWidth(soundWidth).withFlex(1.0f));
	}

	flexBox.performLayout(localBounds);
}

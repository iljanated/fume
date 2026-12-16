#pragma once

#include <JuceHeader.h>
#include "PluginWrapperComponent.h"
#include "UIContext.h"
#include "InputComponents.h"
#include "DrSamplerPlugin.h"
#include "CardinalFocusTraverser.h"

namespace te = tracktion;

class SampleSelectorModal : public Component, private juce::FileBrowserListener
{
public:
	SampleSelectorModal(fumeUI::UIContext& context)
		: uiContext(context), focusTraverser{ uiContext, this }
	{
		scanThread.startThread();

		// 2. Point the contents list to a target directory
		auto docsDir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
		directoryList.setDirectory(docsDir, true, true); // include directories, include files
		fileList.setHasFocusOutline(true);
		fileList.addListener(this);
		addAndMakeVisible(fileList);
	}

	~SampleSelectorModal() override
	{
		if (previewEdit != nullptr)
		{
			auto& transport = previewEdit->getTransport();
			transport.stop(true, false);
			previewEdit.reset();
		}

		fileList.removeListener(this);
		scanThread.stopThread(1000);
	}

	void paint(juce::Graphics& g) override
	{
		g.fillAll(juce::Colours::black);
		g.setColour(juce::Colours::white);
		g.drawRect(getLocalBounds(), 1);
	}

	void resized() override
	{
		fileList.setBounds(getLocalBounds().reduced(8));
	}

	void focusGained(FocusChangeType cause) override
	{
		juce::ignoreUnused(cause);

		juce::MessageManager::callAsync([safeThis = juce::Component::SafePointer<SampleSelectorModal>(this)]
			{
				if (safeThis == nullptr)
					return;

				if (auto* defaultComponent = safeThis->focusTraverser.getDefaultComponent(safeThis.getComponent()))
					defaultComponent->grabKeyboardFocus();
			});
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		auto keyCode = key.getKeyCode();
		auto modifiers = key.getModifiers();
		auto& inputManager = uiContext.inputManager;

		if (inputManager.validate(keyCode, modifiers, InputAction::Write))
		{
			auto* currentlyFocusedComponent = focusTraverser.getCurrentComponent();

			if (currentlyFocusedComponent == &fileList)
			{
				auto file = getSelectedFile();
				if (file.exists())
				{
					if (file.isDirectory())
					{
						directoryList.setDirectory(file, true, true);
					}
					else
					{
						exitModalState(1);
					}
					return true;
				}
				return true;
			}
		}

		if (inputManager.validate(keyCode, modifiers, InputAction::Delete))
		{
			auto currentDir = directoryList.getDirectory();
			auto parentDir = currentDir.getParentDirectory();

			if (currentDir.exists() && parentDir != currentDir)
			{
				directoryList.setDirectory(parentDir, true, true); // includeDirectories, includeFiles
			}
			return true;
		}

		if (inputManager.validate(keyCode, modifiers, InputAction::Select))
		{
			auto file = getSelectedFile();
			if (file.existsAsFile())
			{
				bool couldMatchTemmpo = false;
				previewEdit = te::Edit::createEditForPreviewingFile(uiContext.engine, file, &uiContext.extendedEdit.getEdit(), false, false, &couldMatchTemmpo, {});
			
				if (previewEdit != nullptr)
				{
					auto& transport = previewEdit->getTransport();

					// 2. Attach to the audio device and configure playback
					transport.ensureContextAllocated();
					transport.setPosition(tracktion::TimePosition::fromSeconds(0.0));
					transport.looping = false; // Optional: enable looping

					// 3. Start playback
					transport.play(false);
				}
			}
			return true;
		}

		if (focusTraverser.keyPressed(key))
		{
			return true;
		}
		return false;
	}

	juce::File getSelectedFile() const
	{
		if (fileList.getNumSelectedFiles() > 0)
		{
			return fileList.getSelectedFile(0);
		}
		return juce::File();
	}

private:
	fumeUI::UIContext& uiContext;
	fumeUI::CardinalFocusTraverser focusTraverser;
	juce::TimeSliceThread scanThread{ "Directory Scanner" };
	juce::WildcardFileFilter fileFilter{ "*.wav;*.aiff", "*", "Audio Files" };
	juce::DirectoryContentsList directoryList{ &fileFilter, scanThread };
	juce::FileListComponent fileList{ directoryList };
	std::unique_ptr<te::Edit> previewEdit;



	// FileBrowserListener overrides
	void selectionChanged() override
	{
		juce::File selected = fileList.getSelectedFile(0);
		if (selected.existsAsFile())
		{
			DBG("Selected file: " << selected.getFullPathName());
		}
	}

	void fileClicked(const juce::File& file, const juce::MouseEvent& e) override
	{
		if (file.existsAsFile())
		{
			DBG("File clicked: " << file.getFullPathName());
		}
	}

	void fileDoubleClicked(const juce::File& file) override
	{
		if (file.existsAsFile())
		{
			DBG("File double-clicked: " << file.getFullPathName());
		}
	}

	void browserRootChanged(const juce::File& newRoot) override
	{
		DBG("Browser root changed: " << newRoot.getFullPathName());
	}

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SampleSelectorModal)
};

class DrSamplerSoundComponent : public juce::Component, public juce::Button::Listener
{
public:
	DrSamplerSoundComponent(DrSamplerPlugin* plugin, int soundIndex, fumeUI::UIContext& context)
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

		loadSampleButton.addListener(this);
		addAndMakeVisible(loadSampleButton);
		addAndMakeVisible(soundLabel);
	}

	~DrSamplerSoundComponent() override
	{
		loadSampleButton.removeListener(this);
	}
	
	void resized() override
	{
		auto localBounds = getLocalBounds().reduced(5);

		auto flexBox = juce::FlexBox();
		flexBox.flexDirection = juce::FlexBox::Direction::column;

		flexBox.items.add(juce::FlexItem(gainLabel).withFlex(1.0f));
		flexBox.items.add(juce::FlexItem(panLabel).withFlex(1.0f));
		flexBox.items.add(juce::FlexItem(tuneLabel).withFlex(1.0f));
		flexBox.items.add(juce::FlexItem(loadSampleButton).withFlex(1.0f));
		flexBox.items.add(juce::FlexItem(soundLabel).withFlex(1.0f));

		flexBox.performLayout(localBounds);
	}

	void buttonClicked(juce::Button* button) override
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

private:
	DrSamplerPlugin* plugin;
	int soundIndex;
	fumeUI::UIContext& uiContext;

	fumeUI::KeyboardSlider gainSlider{ "Gain", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider panSlider{ "Pan", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider tuneSlider{ "Tune", &uiContext.extendedEdit.getUndoManager() };

	fumeUI::LabeledSliderContainer gainLabel{ gainSlider, "Gain" };
	fumeUI::LabeledSliderContainer panLabel{ panSlider, "Pan" };
	fumeUI::LabeledSliderContainer tuneLabel{ tuneSlider, "Tune" };

	fumeUI::ParameterSliderAttachment gainSliderAttachment{ plugin->getSoundGainParameter(soundIndex), gainSlider};
	fumeUI::ParameterSliderAttachment panSliderAttachment{ plugin->getSoundPanParameter(soundIndex), panSlider};
	fumeUI::ParameterSliderAttachment tuneSliderAttachment{ plugin->getSoundTuneParameter(soundIndex), tuneSlider};

	juce::TextButton loadSampleButton{ "Load" };
	juce::Label soundLabel{ "Sound", "Sound" };

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DrSamplerSoundComponent)
};

class DrSamplerPluginComponent : public TypedPluginComponent<DrSamplerPlugin>
{
public:
	DrSamplerPluginComponent(DrSamplerPlugin* plugin, fumeUI::UIContext& context)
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

	~DrSamplerPluginComponent() override = default;

	void resized() override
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

private:
	std::vector<std::unique_ptr<DrSamplerSoundComponent>> soundComponents;
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DrSamplerPluginComponent)
};
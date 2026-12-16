#pragma once

#include <JuceHeader.h>
#include "UIContext.h"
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

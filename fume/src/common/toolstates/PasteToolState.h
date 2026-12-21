#pragma once

#include <JuceHeader.h>
#include "ToolState.h"

namespace te = tracktion;

class PasteToolState : public ToolState
{
public:
	PasteToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(toolable, FumeIDs::PasteToolState, category)
	{
	}

	~PasteToolState() override
	{
	}
	
	void onEnterState() override {}

	void onExitState() override {}

	bool canHandle(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Paste);
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Paste);
	}

	bool keyStateChanged(bool isKeyDown) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;

		if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Paste))
		{
			paste();
			notifyToolFinished();
			return true;
		}
		return false;
	}
protected:
	virtual void paste() = 0;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PasteToolState)
};


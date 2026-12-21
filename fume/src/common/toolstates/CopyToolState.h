#pragma once

#include <JuceHeader.h>
#include "ToolState.h"

namespace te = tracktion;

class CopyToolState : public ToolState
{
public:
	CopyToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(toolable, FumeIDs::CopyToolState, category)
	{
	}

	~CopyToolState() override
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
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Copy);
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Copy);
	}

	bool keyStateChanged(bool isKeyDown) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;

		if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Copy))
		{
			copy();
			notifyToolFinished();
			return true;
		}
		return false;
	}
protected:
	virtual void copy() = 0;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CopyToolState)
};


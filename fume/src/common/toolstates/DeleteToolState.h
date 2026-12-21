#pragma once

#include <JuceHeader.h>
#include "ToolState.h"

namespace te = tracktion;


class DeleteToolState : public ToolState
{
public:
	DeleteToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(toolable, FumeIDs::DeleteToolState, category)
	{
	}

	~DeleteToolState() override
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
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Delete);
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Delete);
	}

	bool keyStateChanged(bool isKeyDown) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;

		if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Delete))
		{
			doDelete();
			notifyToolFinished();
			return true;
		}
		return false;
	}
protected:
	virtual void doDelete() = 0;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeleteToolState)
};


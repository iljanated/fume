#pragma once

#include <JuceHeader.h>
#include "ToolState.h"

namespace te = tracktion;

class ResizeToolState : public ToolState
{
public:
	ResizeToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(toolable, FumeIDs::ResizeToolState, category)
	{
	}

	~ResizeToolState() override
	{
	}

	void onEnterState() override {
		if (toolable)
		{
			auto uiContext = toolable->getUIContext();
			auto& undoManager = uiContext.extendedEdit.getUndoManager();
			undoManager.beginNewTransaction("Resize");
		}
	}

	void onExitState() override {}

	bool canHandle(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Resize);
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;
		auto keyCode = key.getKeyCode();
		auto modifiers = key.getModifiers();
		
		if (inputManager.validate(keyCode, modifiers, InputAction::MoveLeft))
		{
			resize(juce::Point<int>(-1, 0));
			return true;
		}
		else if (inputManager.validate(keyCode, modifiers, InputAction::MoveRight))
		{
			resize(juce::Point<int>(1, 0));
			return true;
		}
		if (inputManager.validate(keyCode, modifiers, InputAction::MoveUp))
		{
			resize(juce::Point<int>(0, 1));
			return true;
		}
		else if (inputManager.validate(keyCode, modifiers, InputAction::MoveDown))
		{
			resize(juce::Point<int>(0, -1));
			return true;
		}
	}

	bool keyStateChanged(bool isKeyDown) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;

		if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Resize))
		{
			notifyToolFinished();
			return true;
		}
		return false;
	}
protected:
	virtual void resize(const juce::Point<int>& delta) = 0;

private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ResizeToolState)
};


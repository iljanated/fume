#pragma once

#include <JuceHeader.h>
#include "ToolState.h"

namespace te = tracktion;

template <typename T>
	requires std::is_pointer_v<T>
class MoveToolState : public ToolState
{
public:
	MoveToolState(Toolable<T>* toolable, const juce::Identifier identifier, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(identifier, category), toolable(toolable)
	{
	}

	~MoveToolState() override
	{
	}

	void onEnterState() override {
		if (toolable)
		{
			auto uiContext = toolable->getUIContext();
			auto& undoManager = uiContext.extendedEdit.getUndoManager();
			undoManager.beginNewTransaction("Move Clip");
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
		if (inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::MoveLeft) ||
			inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::MoveRight) ||
			inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::MoveUp) ||
			inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::MoveDown))
		{
			return true;
		}
		return false;
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}

		auto keyCode = key.getKeyCode();
		auto modifiers = key.getModifiers();

		auto& uiContext = toolable->getUIContext();
		auto& inputManager = uiContext.inputManager;

		if (inputManager.validate(keyCode, modifiers, InputAction::MoveLeft))
		{
			move(juce::Point<int>(-1, 0));
			return true;
		}
		else if (inputManager.validate(keyCode, modifiers, InputAction::MoveRight))
		{
			move(juce::Point<int>(1, 0));
			return true;
		}
		else if (inputManager.validate(keyCode, modifiers, InputAction::MoveUp))
		{
			move(juce::Point<int>(0, -1));
			return true;
		}
		else if (inputManager.validate(keyCode, modifiers, InputAction::MoveDown))
		{
			move(juce::Point<int>(0, 1));
			return true;
		}

		return false;
	}

	bool keyStateChanged(bool isKeyDown) override
	{
		auto& inputManager = toolable->getUIContext().inputManager;

		if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::MoveLeft) &&
			!inputManager.isCurrentlyPressed(InputAction::MoveRight) &&
			!inputManager.isCurrentlyPressed(InputAction::MoveUp) &&
			!inputManager.isCurrentlyPressed(InputAction::MoveDown))
		{
			notifyToolFinished();
			return true;
		}
		return false;
	}
protected:
	Toolable<T>* toolable;
	virtual void move(juce::Point<int> delta) = 0;

private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MoveToolState)
};
#pragma once

#include <JuceHeader.h>
#include "ToolState.h"

namespace te = tracktion;

class WriteToolState : public ToolState
{
public:
	WriteToolState(Toolable* toolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(toolable, FumeIDs::WriteToolState, category)
	{
	}

	~WriteToolState() override
	{
	}

	void onEnterState() override {
		if (toolable)
		{
			auto uiContext = toolable->getUIContext();
			auto& undoManager = uiContext.extendedEdit.getUndoManager();
			undoManager.beginNewTransaction("Write");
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
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Write);
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;
		auto modifiers = key.getModifiers();
		auto keyCode = key.getKeyCode();

		if (inputManager.validate(keyCode, modifiers, InputAction::Write) && !isWriting)
		{
			isWriting = true;
			toolable->showCursor(false);

			write();

			return true;
		}
		else if (isWriting && inputManager.validate(keyCode, modifiers, InputAction::Left))
		{
			resize(juce::Point<int>(-1, 0));
			return true;
		}
		else if (isWriting && inputManager.validate(keyCode, modifiers, InputAction::Right))
		{
			resize(juce::Point<int>(1, 0));
			return true;
		}
		else if (isWriting && inputManager.validate(keyCode, modifiers, InputAction::Up))
		{
			resize(juce::Point<int>(0, -1));
			return true;
		}
		else if (isWriting && inputManager.validate(keyCode, modifiers, InputAction::Down))
		{
			resize(juce::Point<int>(0, 1));
			return true;
		}

		return false;
	}

	bool keyStateChanged(bool isKeyDown) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;

		if (!isKeyDown && isWriting && !inputManager.isCurrentlyPressed(InputAction::Write))
		{
			isWriting = false;

			endWrite();
			toolable->showCursor(true);
			notifyToolFinished();
			return true;
		}
		return false;
	}
protected:
	virtual void write() = 0;
	virtual void resize(const juce::Point<int>& delta) = 0;
	virtual void endWrite() = 0;

private:
	bool isWriting = false;
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WriteToolState)
};


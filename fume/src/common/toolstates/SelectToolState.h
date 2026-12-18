#pragma once

#include <JuceHeader.h>
#include "ToolState.h"
#include "LassoBehaviour.h"

namespace te = tracktion;

template <typename T>
requires std::is_pointer_v<T>
class SelectToolState : public ToolState, public juce::ChangeListener
{
public:
	SelectToolState(Toolable<T>* toolable, const juce::Identifier identifier, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(identifier, category), toolable(toolable)
	{
		lassoBehaviour.getLassoSelection().addChangeListener(this);
	}

	~SelectToolState() override
	{
		lassoBehaviour.getLassoSelection().removeChangeListener(this);
	}

	void changeListenerCallback(ChangeBroadcaster* broadcaster) override
	{
		if (broadcaster == &lassoBehaviour.getLassoSelection())
		{
			if (toolable != nullptr)
			{
				toolable->lassoSelectionChanged(lassoBehaviour.getLassoSelection());
			}
		}
	}

	// TrackListToolState

	void onEnterState() override {}

	void onExitState() override {}

	bool canHandle(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& inputManager = toolable->getUIContext().inputManager;
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Select);
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		if (!toolable)
		{
			return false;
		}
		auto& uiContext = toolable->getUIContext();
		auto& inputManager = uiContext.inputManager;
		
		auto modifiers = key.getModifiers();
		auto keyCode = key.getKeyCode();

		if (inputManager.validate(keyCode, modifiers, InputAction::Select))
		{
			return lassoBehaviour.handleToolKeyPress(modifiers);
		}
		else if (inputManager.validate(keyCode, InputAction::Left))
		{
			return lassoBehaviour.handleToolArrowPress(juce::Point<int>(-1, 0), modifiers);
		}
		else if (inputManager.validate(keyCode, InputAction::Right))
		{
			return lassoBehaviour.handleToolArrowPress(juce::Point<int>(1, 0), modifiers);
		}
		else if (inputManager.validate(keyCode, InputAction::Up))
		{
			return lassoBehaviour.handleToolArrowPress(juce::Point<int>(0, -1), modifiers);
		}
		else if (inputManager.validate(keyCode, InputAction::Down))
		{
			return lassoBehaviour.handleToolArrowPress(juce::Point<int>(0, 1), modifiers);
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

		if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Select))
		{
			if (lassoBehaviour.handleToolKeyUp())
			{
				notifyToolFinished();
				return true;
			}
		}
		return false;
	}

	SelectedItemSet<te::Clip*>& getLassoSelection()
	{
		return lassoBehaviour.getLassoSelection();
	}
private:
	Toolable<T>* toolable;
	LassoBehaviour<T> lassoBehaviour{ toolable };

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SelectToolState)
};


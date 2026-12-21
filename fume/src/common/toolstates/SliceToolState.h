#pragma once

#include <JuceHeader.h>
#include "ToolState.h"
#include "LassoBehaviour.h"

namespace te = tracktion;

template <typename T>
	requires std::is_pointer_v<T>
class SliceToolState : public ToolState, public juce::ChangeListener
{
public:
	SliceToolState(LassoToolable<T>* lassoToolable, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(lassoToolable, FumeIDs::SliceToolState, category), lassoBehaviour(lassoToolable)
	{
		lassoBehaviour.getLassoSelection().addChangeListener(this);
	}

	~SliceToolState() override
	{
		lassoBehaviour.getLassoSelection().removeChangeListener(this);
	}

	void changeListenerCallback(ChangeBroadcaster* broadcaster) override
	{
		if (broadcaster == &lassoBehaviour.getLassoSelection())
		{
			auto lassoToolable = lassoBehaviour.getLassoToolable();
			if (lassoToolable != nullptr)
			{
				lassoToolable->lassoSelectionChanged(lassoBehaviour.getLassoSelection());
			}
		}
	}

	// TrackListToolState

	void onEnterState() override {}

	void onExitState() override {}

	bool canHandle(const juce::KeyPress& key) override
	{
		if (!this->toolable)
		{
			return false;
		}
		auto& inputManager = this->toolable->getUIContext().inputManager;
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::ToolWrite);
	}

	bool keyPressed(const juce::KeyPress& key) override
	{
		if (!this->toolable)
		{
			return false;
		}
		auto& uiContext = this->toolable->getUIContext();
		auto& inputManager = uiContext.inputManager;

		auto modifiers = key.getModifiers();
		auto keyCode = key.getKeyCode();

		if (inputManager.validate(keyCode, modifiers, InputAction::ToolWrite))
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
		if (!this->toolable)
		{
			return false;
		}
		auto& inputManager = this->toolable->getUIContext().inputManager;

		if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Select))
		{
			if (lassoBehaviour.handleToolKeyUp())
			{
				slice();
				this->notifyToolFinished();
				return true;
			}
		}
		return false;
	}

protected:
	LassoBehaviour<T> lassoBehaviour{ this->toolable };
	virtual void slice() = 0;

	juce::Rectangle<int> getSelectionRectangle()
	{
		return lassoBehaviour.getSelectionRectangle();
	}

	SelectedItemSet<te::Clip*>& getLassoSelection()
	{
		return lassoBehaviour.getLassoSelection();
	}

private:
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SliceToolState)
};


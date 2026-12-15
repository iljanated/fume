#pragma once

#include <JuceHeader.h>
#include "InputManager.h"
#include "Utilities.h"

class ToolState
{
public:
	ToolState(const juce::Identifier identifier, const juce::Identifier category = FumeIDs::DefaultToolStateCategory) :
		identifier(identifier), category(category) {
	}
	virtual ~ToolState() = default;

	class ToolStateListener
	{
	public:
		virtual ~ToolStateListener() = default;
		virtual void toolFinished(ToolState* toolState) = 0;
	};

	virtual void onEnterState() = 0;
	virtual void onExitState() = 0;



	virtual bool canHandle(const juce::KeyPress& key) = 0;
	virtual bool keyPressed(const juce::KeyPress& key) = 0;
	virtual bool keyStateChanged(bool isKeyDown) = 0;

	juce::Identifier getIdentifier() const { return identifier; }
	juce::Identifier getCategory() const { return category; }

	void addListener(ToolStateListener* newListener) { listeners.add(newListener); }
	void removeListener(ToolStateListener* listenerToRemove) { listeners.remove(listenerToRemove); }

protected:
	juce::Identifier identifier;
	juce::Identifier category;
	juce::ListenerList<ToolStateListener> listeners;

	void notifyToolFinished()
	{
		listeners.call([this](ToolStateListener& listener) { listener.toolFinished(this); });
	}

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ToolState)
};

/// <summary>
/// ToolStateManager manages toolstates.
/// </summary>
/// <typeparam name="T"></typeparam>
template <typename T>
class ToolStateManager : public ToolState::ToolStateListener
{
public:
	ToolStateManager(InputManager& inputManager, juce::Identifier defaultToolStateIdentifier) : inputManager(inputManager), defaultToolStateIdentifier(defaultToolStateIdentifier)
	{
	}

	~ToolStateManager() override = default;

	void toolFinished(ToolState* toolState) override
	{
		if (toolState == currentToolState)
		{
			DBG("ToolState finished: " << toolState->getIdentifier().toString());
			activateToolState(nullptr);
		}
	}

	void setCategoryToolState(const juce::Identifier& category, const juce::String& toolStateIdentifier)
	{
		categoryDictionary.set(category, toolStateIdentifier);
	}

	/** Handles key presses and delegates them to the current tool state if applicable */
	bool keyPressed(const juce::KeyPress& key)
	{
		auto modifiers = key.getModifiers();
		auto keyCode = key.getKeyCode();

		if (currentToolState)
		{
			DBG("ToolState handled it: " << currentToolState->getIdentifier().toString());
			return currentToolState->keyPressed(key);
		}

		for (auto& toolState : toolStates)
		{
			// if exclusive category, check if the toolstate is the active one for the category, if not, skip it
			if (const auto* val = categoryDictionary.getVarPointer(toolState->getCategory()))
			{
				if (val->toString() != toolState->getIdentifier().toString())
				{
					continue;
				}
			}

			if (toolState.get() != currentToolState && toolState->canHandle(key))
			{
				activateToolState(toolState.get());
			}
		}

		if (currentToolState && currentToolState->keyPressed(key))
		{
			DBG("ToolState handled it");
			return true;
		}

		return false;
	}
	bool keyStateChanged(bool isKeyDown)
	{
		if (currentToolState)
		{
			return currentToolState->keyStateChanged(isKeyDown);
		}
		return false;
	}

	/** Adds a new tool state to the manager */
	void addToolState(std::unique_ptr<class ToolState> toolState)
	{
		toolStates.push_back(std::move(toolState));
	}

	void activateToolStateByIdentifier(const juce::Identifier& identifier)
	{
		for (auto& toolState : toolStates)
		{
			if (toolState->getIdentifier() == identifier)
			{
				activateToolState(toolState.get());
				return;
			}
		}
	}
private:
	InputManager& inputManager;
	std::vector<std::unique_ptr<ToolState>> toolStates;
	ToolState* currentToolState{ nullptr };
	juce::Identifier defaultToolStateIdentifier;
	juce::NamedValueSet categoryDictionary;

	/** Activates the given tool state, deactivating the current one if necessary */
	void activateToolState(ToolState* newState)
	{
		if (currentToolState == newState)
		{
			return;
		}
		if (currentToolState)
		{
			currentToolState->onExitState();
			currentToolState->removeListener(this);
		}
		currentToolState = newState;
		if (currentToolState)
		{
			DBG("Activating tool state: " << currentToolState->getIdentifier().toString());
			currentToolState->addListener(this);
			currentToolState->onEnterState();
		}
		else
		{
			DBG("Nullptr tool state activated");
		}
	}

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ToolStateManager)
};

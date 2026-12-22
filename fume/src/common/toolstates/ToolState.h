#pragma once

#include <JuceHeader.h>
#include "Utilities.h"
#include "UIContext.h"
#include "UIMidiClipContext.h"

class Toolable
{
public:
	virtual ~Toolable() = default;
	virtual fumeUI::UIContext& getUIContext() = 0;
	virtual juce::Point<float> getZoom() const = 0;
	virtual void setZoom(const juce::Point<float>& zoom) = 0;
	virtual void showCursor(bool show) = 0;
	virtual juce::Point<double> getCursorPosition() const = 0;
	virtual te::engine::TimecodeSnapType getCursorSnapType() const = 0;
};


template <typename T>
class LassoToolable : public Toolable
{
public:
	~LassoToolable() = default;
	virtual juce::Point<int> cursorToPixelPosition(juce::Point<double>& cursorPosition) = 0;
	virtual void moveLassoPosition(juce::Point<double>& cursorPosition, juce::Point<int> delta) = 0;
	virtual juce::Component* getLassoParentComponent() = 0;
	virtual int getRowHeight() const = 0;
	virtual T findItemAtCursorPosition() = 0;
	virtual void findLassoItemsInArea(Array<T>& itemsFound, const Rectangle<int>& area) = 0;
	virtual void lassoSelectionChanged(SelectedItemSet<T>& newSelection) = 0;
};




class MidiClipToolable : public LassoToolable<te::MidiNote*>
{
public:
	virtual ~MidiClipToolable() = default;
	virtual fumeUI::UIMidiClipContext& getUIMidiClipContext() = 0;
	virtual te::SelectedMidiEvents& getSelectedEvents() = 0;
	virtual te::SelectedMidiEvents& clearSelectedEvents() = 0;
};

class TrackListToolable : public LassoToolable<te::Clip*>
{
public:
	virtual ~TrackListToolable() = default;
	virtual te::AudioTrack* getTrackAt(int index) const = 0;
};

class ToolState
{
public:
	ToolState(Toolable* toolable, const juce::Identifier identifier, const juce::Identifier category = FumeIDs::DefaultToolStateCategory) :
		toolable(toolable), identifier(identifier), category(category) {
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
	Toolable* toolable;
	juce::Identifier identifier;
	juce::Identifier category;
	juce::ListenerList<ToolStateListener> listeners;

	void notifyToolFinished()
	{
		listeners.call([this](ToolStateListener& listener) { listener.toolFinished(this); });
	}
private:
	
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ToolState)
};

class ToolStateManager : public ToolState::ToolStateListener
{
public:
	ToolStateManager()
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
	std::vector<std::unique_ptr<ToolState>> toolStates;
	ToolState* currentToolState{ nullptr };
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

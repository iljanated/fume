#pragma once

#include <JuceHeader.h>
#include "ToolState.h"

namespace te = tracktion;

template <typename T>
	requires std::is_pointer_v<T>
class ZoomToolState : public ToolState
{
public:
	ZoomToolState(Toolable<T>* toolable, const juce::Identifier identifier, const juce::Identifier category = FumeIDs::DefaultToolStateCategory)
		: ToolState(identifier, category), toolable(toolable)
	{
	}

	~ZoomToolState() override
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
		return inputManager.validate(key.getKeyCode(), key.getModifiers(), InputAction::Zoom);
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

		if (inputManager.validate(keyCode, modifiers, InputAction::Zoom))
		{
			isZooming = true;
			return true;
		}
		else if (isZooming && inputManager.validate(keyCode, InputAction::Left))
		{
			zoom(-1.0f, 0.0f);
			return true;
		}
		else if (isZooming && inputManager.validate(keyCode, InputAction::Right))
		{
			zoom(1.0f, 0.0f);
			return true;
		}
		else if (isZooming && inputManager.validate(keyCode, InputAction::Up))
		{
			zoom(0.0f, -1.0f);
			return true;
		}
		else if (isZooming && inputManager.validate(keyCode, InputAction::Down))
		{
			zoom(0.0f, 1.0f);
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

		if (!isKeyDown && !inputManager.isCurrentlyPressed(InputAction::Zoom))
		{
			isZooming = false;
			notifyToolFinished();
			return true;
		}
		return false;
	}
private:
	Toolable<T>* toolable;
	bool isZooming = false;

	void zoom(float x, float y)
	{
		if (toolable)
		{
			auto oldZoom = toolable->getZoom();
			toolable->setZoom(
				juce::Point<float>(
					oldZoom.getX() * std::powf(1.1f, x), 
					oldZoom.getY() * std::powf(1.1f, y)
				)
			);
		}
	}

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ZoomToolState)
};


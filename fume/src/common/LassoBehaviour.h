#pragma once

#include <JuceHeader.h>
#include "ManualLassoComponent.h"
#include "ToolState.h"

namespace te = tracktion;

template <typename T>
requires std::is_pointer_v<T>
class LassoBehaviour : private juce::Timer, public juce::LassoSource<T>
{
public:
	LassoBehaviour(LassoToolable<T>* lassoToolable_)
		: lassoToolable(lassoToolable_)
	{
	}

	~LassoBehaviour() override
	{
		stopTimer();
	}

	bool handleToolKeyPress(juce::ModifierKeys modifiers)
	{
		if (!isTrackingLongPress && !isLassoActive)
		{
			isTrackingLongPress = true;
			initialModifiers = modifiers;
			startTimer(500);
			return true;
		}
		return (isTrackingLongPress || isLassoActive);
	}

	bool handleToolArrowPress(juce::Point<int> delta, juce::ModifierKeys modifiers)
	{
		if (isTrackingLongPress)
		{
			stopTimer();
			isTrackingLongPress = false;
			beginLasso(initialModifiers);
		}
		if (isLassoActive)
		{
			dragLasso(delta, modifiers);
			return true;
		}
		return false;
	}

	bool handleToolKeyUp()
	{
		stopTimer();
		if (isTrackingLongPress)
		{
			isTrackingLongPress = false;

			T itemFound = lassoToolable->findItemAtCursorPosition();
			if (itemFound != nullptr)
			{
				selectedItemSet.selectOnly(itemFound);
			}
			else
			{
				selectedItemSet.deselectAll();
			}
			return true;
		}

		if (isLassoActive)
		{
			isLassoActive = false;
			lassoComponent.endLasso();
			lassoToolable->getLassoParentComponent()->removeChildComponent(&lassoComponent);
			lassoToolable->showCursor(true);

			return true;
		}

		return false;
	}

	juce::Rectangle<int> getSelectionRectangle() const
	{ 
		return lassoComponent.getSelectionRectangle(); 
	}

	void findLassoItemsInArea(Array<T>&itemsFound, const Rectangle<int>&area) override
	{
		lassoToolable->findLassoItemsInArea(itemsFound, area);
	}

	SelectedItemSet<T>& getLassoSelection() override {
		return selectedItemSet;
	}

	LassoToolable<T>* getLassoToolable() const
	{
		return lassoToolable;
	}

private:
	LassoToolable<T>* lassoToolable;
	SelectedItemSet<T> selectedItemSet;
	bool isTrackingLongPress = false;
	bool isLassoActive = false;
	juce::Point<double> dragPosition;
	ManualLassoComponent<T> lassoComponent;
	juce::ModifierKeys initialModifiers;

	void beginLasso(juce::ModifierKeys modifiers)
	{
		isLassoActive = true;
		lassoToolable->showCursor(false);
		lassoToolable->getLassoParentComponent()->addAndMakeVisible(lassoComponent);

		dragPosition = lassoToolable->getCursorPosition();

		auto pixelPosition = lassoToolable->cursorToPixelPosition(dragPosition);
		lassoComponent.setRowHeight(lassoToolable->getRowHeight());
		lassoComponent.setMargin(2);
		lassoComponent.beginLasso(pixelPosition, modifiers, this);
	}

	void dragLasso(juce::Point<int> delta, juce::ModifierKeys modifiers)
	{
		lassoToolable->moveLassoPosition(dragPosition, delta);
		auto pixelPosition = lassoToolable->cursorToPixelPosition(dragPosition);
		lassoComponent.dragLasso(pixelPosition, modifiers);
	}

	void timerCallback() override
	{
		stopTimer();
		if (isTrackingLongPress)
		{
			isTrackingLongPress = false;
			beginLasso(initialModifiers);
		}
	}
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LassoBehaviour)
};

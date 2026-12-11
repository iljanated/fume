#include "TrackListLassoingToolState.h"
#include "TrackListComponent.h"

TrackListLassoingToolState::TrackListLassoingToolState(TrackListComponent* component, const juce::Identifier identifier, const juce::Identifier category)
	: TrackListToolState(component, identifier, category) {
}

TrackListLassoingToolState::~TrackListLassoingToolState()
{
	stopTimer();
}

void TrackListLassoingToolState::findLassoItemsInArea(Array<te::Clip*>& itemsFound, const Rectangle<int>& area)
{
	if (component != nullptr)
	{
		component->findLassoItemsInArea(itemsFound, area);
	}
}

bool TrackListLassoingToolState::handleToolKeyPress(juce::ModifierKeys modifiers)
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

bool TrackListLassoingToolState::handleToolArrowPress(juce::Point<int> delta, juce::ModifierKeys modifiers)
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

bool TrackListLassoingToolState::handleToolKeyUp()
{
	stopTimer();
	if (isTrackingLongPress)
	{
		isTrackingLongPress = false;

		te::Clip* itemFound = component->findItemAtCursorPosition();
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
		component->removeChildComponent(&lassoComponent);
		component->showCursor(true);

		return true;
	}
	
	return false;
}

void TrackListLassoingToolState::timerCallback()
{
	stopTimer();
	if (isTrackingLongPress)
	{
		isTrackingLongPress = false;
		beginLasso(initialModifiers);
	}
}

void TrackListLassoingToolState::beginLasso(juce::ModifierKeys modifiers)
{
	isLassoActive = true;
	component->showCursor(false);
	component->addAndMakeVisible(lassoComponent);

	auto& uiContext = component->getUIContext();
	auto& extendedEdit = uiContext.extendedEdit;

	dragPosition = juce::Point<double>(extendedEdit.getCursorX(), extendedEdit.getCursorY());

	auto secondsPerPixel = extendedEdit.getSecondsPerPixel();
	auto trackHeight = extendedEdit.getTrackHeight();

	auto pixelPosition = juce::Point<int>(static_cast<int>(dragPosition.getX() / secondsPerPixel), static_cast<int>(dragPosition.getY() * trackHeight));
	lassoComponent.setRowHeight(trackHeight);
	lassoComponent.setMargin(2);
	lassoComponent.beginLasso(pixelPosition, modifiers, this);
}

void TrackListLassoingToolState::dragLasso(juce::Point<int> delta, juce::ModifierKeys modifiers)
{
	auto& uiContext = component->getUIContext();
	auto& extendedEdit = uiContext.extendedEdit;

	auto secondsPerPixel = extendedEdit.getSecondsPerPixel();
	auto trackHeight = extendedEdit.getTrackHeight();

	auto deltaX = delta.getX();

	if (deltaX != 0)
	{
		auto timePosition = te::TimePosition::fromSeconds(dragPosition.getX());
		auto timeOffset = te::TimeDuration::fromSeconds(0.0001);

		auto& snapType = component->getSnapType();
		auto& tempoSequence = extendedEdit.getTempoSequence();

		auto newX = dragPosition.getX();

		if (deltaX > 0)
		{
			newX = snapType.roundTimeUp(timePosition + timeOffset, tempoSequence).inSeconds();
		}
		else
		{
			newX = snapType.roundTimeDown(timePosition - timeOffset, tempoSequence).inSeconds();
		}

		dragPosition.setX(std::clamp(newX, 0.0, extendedEdit.getEdit().getMaximumLength().inSeconds()));

		extendedEdit.setCursorX(dragPosition.getX());
	}

	dragPosition.setY(std::clamp(dragPosition.getY() + delta.getY(), 0.0, static_cast<double>(component->getTrackCount())));

	auto pixelPosition = juce::Point<int>(static_cast<int>(dragPosition.getX() / secondsPerPixel), static_cast<int>(dragPosition.getY() * trackHeight));
	lassoComponent.dragLasso(pixelPosition, modifiers);
}


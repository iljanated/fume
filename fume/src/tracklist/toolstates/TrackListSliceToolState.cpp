#include "TrackListSliceToolState.h"
#include "Utilities.h"

void TrackListSliceToolState::slice()
{
	auto& extendedEdit = toolable->getUIContext().extendedEdit;
	auto selectionRectangle = getSelectionRectangle();

	auto rect = extendedEdit.pixelRectToTimeTrackRect(selectionRectangle);

	auto selectedItemSet = getLassoSelection();

	for (auto* clip : selectedItemSet)
	{
		if (clip == nullptr || ! te::Selectable::isSelectableValid (clip))
		{
			continue;
		}

		auto* track = clip->getClipTrack();
		if (track != nullptr)
		{
			track->splitClip(*clip, te::TimePosition::fromSeconds(rect.getX()));
			if (rect.getWidth() > 0.0001)
			{
				track->splitClip(*clip, te::TimePosition::fromSeconds(rect.getRight()));
			}
		}
	}

	
	DBG("Slice tool finished, selection rectangle: " << selectionRectangle.toString());
}

#pragma once

#include "ExtendedEdit.h"

ExtendedEdit::ExtendedEdit(te::Edit& e) : edit(e)
{
    zoomX.referTo(edit.state, FumeIDs::ZoomX, nullptr, 1.0f);
    zoomY.referTo(edit.state, FumeIDs::ZoomY, nullptr, 1.0f);
    scrollX.referTo(edit.state, FumeIDs::ScrollX, nullptr, 0);
    scrollY.referTo(edit.state, FumeIDs::ScrollY, nullptr, 0);
	cursorX.referTo(edit.state, FumeIDs::CursorX, nullptr, 0);
	cursorY.referTo(edit.state, FumeIDs::CursorY, nullptr, 0);
	activeToolWrite.referTo(edit.state, FumeIDs::TrackListToolWriteToolStateCategory, nullptr, 0);

	secondsPerPixel = fumeUI::timelineSecondsPerPixel / zoomX.get();
	trackHeight = static_cast<int>(fumeUI::timelineTrackHeight * zoomY.get());
}
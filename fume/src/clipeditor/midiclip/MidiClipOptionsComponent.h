#pragma once

#include <JuceHeader.h>
#include "UIMidiClipContext.h"
#include "CardinalFocusTraverser.h"
#include "InputComponents.h"

namespace te = tracktion;

class MidiClipOptionsComponent : public juce::Component
{
public:
	MidiClipOptionsComponent(fumeUI::UIMidiClipContext& context);

	void resized() override;

	void focusGained(FocusChangeType cause) override;

	bool keyPressed(const juce::KeyPress& key) override;


private:
	fumeUI::UIMidiClipContext& clipContext;
	fumeUI::CardinalFocusTraverser focusTraverser;
	juce::ValueTree state{ clipContext.extendedMidiClip.getState() };
	juce::CachedValue<int> snapLevel;
	juce::CachedValue<int> nextSnapLevel;

	juce::Label snapLabel{ {}, "Snap" };
	fumeUI::SnapLevelSlider snapSlider{ "Snap", &clipContext.extendedEdit.getUndoManager() };
	juce::Label nextSnapLabel{ {}, "Next" };
	fumeUI::SnapLevelSlider nextSnapSlider{ "NextSnap", &clipContext.extendedEdit.getUndoManager() };

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiClipOptionsComponent)
};
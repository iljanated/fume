#pragma once

#include <JuceHeader.h>
#include "UIContext.h"
#include "CardinalFocusTraverser.h"
#include "InputComponents.h"

namespace te = tracktion;

class TrackListOptionsComponent : public juce::Component
{
public:
	TrackListOptionsComponent(fumeUI::UIContext& context);

	void resized() override;

	void focusGained(FocusChangeType cause) override;

	bool keyPressed(const juce::KeyPress& key) override;


private:
	fumeUI::UIContext& context;
	fumeUI::CardinalFocusTraverser focusTraverser;
	juce::ValueTree state{ context.extendedEdit.getState() };
	juce::CachedValue<int> activeToolWrite;

	fumeUI::OptionsSlider activeToolWriteSlider{ "ActiveToolWrite", nullptr, { "Slice", "Glue"}};
	
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackListOptionsComponent)
};
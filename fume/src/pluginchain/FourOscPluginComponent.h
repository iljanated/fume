#pragma once

#include <JuceHeader.h>
#include "UIContext.h"
#include "InputComponents.h"
#include "PluginWrapperComponent.h"

namespace te = tracktion;

class OscComponent : public juce::Component
{
public:
	OscComponent(fumeUI::UIContext& context, te::FourOscPlugin::OscParams* params);
	
	~OscComponent() override = default;
	
	void resized() override;

private:
	fumeUI::UIContext& uiContext;
	te::FourOscPlugin::OscParams* params;
	fumeUI::OptionsSlider waveShapeSlider{ "Wave Shape", &uiContext.extendedEdit.getUndoManager(), { "None", "Sine", "Square", "Saw", "Triangle", "Noise"}};
	fumeUI::KeyboardSlider pwmSlider{ "PWM", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider levelSlider{ "Level", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider panSlider{ "Pan", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider coarseTuneSlider{ "Tune", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider fineTuneSlider{ "Fine", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider unisonSlider{ "Unison", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider detuneSlider{ "Detune", &uiContext.extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider spreadSlider{ "Spread", &uiContext.extendedEdit.getUndoManager() };

	fumeUI::LabeledSliderContainer waveShapeLabel{ waveShapeSlider, "Shape" };
	fumeUI::LabeledSliderContainer pwmLabel{ pwmSlider, "PWM" };
	fumeUI::LabeledSliderContainer levelLabel{ levelSlider, "Level" };
	fumeUI::LabeledSliderContainer panLabel{ panSlider, "Pan" };
	fumeUI::LabeledSliderContainer coarseTuneLabel{ coarseTuneSlider, "Tune" };
	fumeUI::LabeledSliderContainer fineTuneLabel{ fineTuneSlider, "Fine" };
	fumeUI::LabeledSliderContainer unisonLabel{ unisonSlider, "Unison" };
	fumeUI::LabeledSliderContainer detuneLabel{ detuneSlider, "Detune" };
	fumeUI::LabeledSliderContainer spreadLabel{ spreadSlider, "Spread" };

	fumeUI::ParameterSliderAttachment pwmAttachment{ params->pulseWidth, pwmSlider };
	fumeUI::ParameterSliderAttachment levelAttachment{ params->level, levelSlider };
	fumeUI::ParameterSliderAttachment panAttachment{ params->pan, panSlider };
	fumeUI::ParameterSliderAttachment coarseTuneAttachment{ params->tune, coarseTuneSlider };
	fumeUI::ParameterSliderAttachment fineTuneAttachment{ params->fineTune, fineTuneSlider };
	fumeUI::ParameterSliderAttachment detuneAttachment{ params->detune, detuneSlider };
	fumeUI::ParameterSliderAttachment spreadAttachment{ params->spread, spreadSlider };

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OscComponent)
};

class FourOscPluginComponent : public TypedPluginComponent<te::FourOscPlugin>, public juce::Button::Listener
{
public:
	FourOscPluginComponent(te::FourOscPlugin* plugin, fumeUI::UIContext& context);

	~FourOscPluginComponent() override
	{
	}

	void resized() override;

	void buttonClicked(juce::Button* button) override;

private:
	// osc controls
	
	OscComponent osc1Component{ getUIContext(), static_cast<te::FourOscPlugin*>(getPlugin())->oscParams[0]};
	OscComponent osc2Component{ getUIContext(), static_cast<te::FourOscPlugin*>(getPlugin())->oscParams[1]};
	OscComponent osc3Component{ getUIContext(), static_cast<te::FourOscPlugin*>(getPlugin())->oscParams[2]};
	OscComponent osc4Component{ getUIContext(), static_cast<te::FourOscPlugin*>(getPlugin())->oscParams[3]};

	// filter controls

	fumeUI::OptionsSlider filterTypeSlider{ "Filter Type", &getUIContext().extendedEdit.getUndoManager(), { "None", "Low Pass", "High Pass", "Band Pass", "Notch" } };
	fumeUI::KeyboardSlider filterCutOffSlider{ "Filter Cutoff", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider filterResonanceSlider{ "Filter Resonance", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider filterEnvAmountSlider{ "Filter Env Amount", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider filterKeyTrackSlider{ "Filter Key Track", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider filterVelocityAmountSlider{ "Filter Velocity Amount", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::OptionsSlider filterSlopeSlider{ "Filter Slope", &getUIContext().extendedEdit.getUndoManager(),{"12db", "24db"}};
	
	fumeUI::ADSRComponent filterADSRComponent{ getUIContext() };

	// filter containers

	fumeUI::LabeledSliderContainer filterTypeLabel{ filterTypeSlider, "Type" };
	fumeUI::LabeledSliderContainer filterCutOffLabel{ filterCutOffSlider, "Cut" };
	fumeUI::LabeledSliderContainer filterResonanceLabel{ filterResonanceSlider, "Res" };
	fumeUI::LabeledSliderContainer filterEnvAmountLabel{ filterEnvAmountSlider, "Env" };
	fumeUI::LabeledSliderContainer filterKeyTrackLabel{ filterKeyTrackSlider, "Key" };
	fumeUI::LabeledSliderContainer filterVelocityAmountLabel{ filterVelocityAmountSlider, "Vel" };
	fumeUI::LabeledSliderContainer filterSlopeLabel{ filterSlopeSlider, "Slope" };

	// filter attachments

	fumeUI::ParameterSliderAttachment filterCutoffSliderAttachment{ getPlugin()->filterFreq, filterCutOffSlider };
	fumeUI::ParameterSliderAttachment filterResonanceSliderAttachment{ getPlugin()->filterResonance, filterResonanceSlider };
	fumeUI::ParameterSliderAttachment filterEnvAmountSliderAttachment{ getPlugin()->filterAmount, filterEnvAmountSlider };
	fumeUI::ParameterSliderAttachment filterKeyTrackSliderAttachment{ getPlugin()->filterKey, filterKeyTrackSlider };
	fumeUI::ParameterSliderAttachment filterVelocityAmountSliderAttachment{ getPlugin()->filterVelocity, filterVelocityAmountSlider };

	fumeUI::ParameterSliderAttachment filterASliderAttachment{ getPlugin()->filterAttack, filterADSRComponent.getAttackSlider() };
	fumeUI::ParameterSliderAttachment filterDSliderAttachment{ getPlugin()->filterDecay, filterADSRComponent.getDecaySlider() };
	fumeUI::ParameterSliderAttachment filterSSliderAttachment{ getPlugin()->filterSustain, filterADSRComponent.getSustainSlider() };
	fumeUI::ParameterSliderAttachment filterRSliderAttachment{ getPlugin()->filterRelease, filterADSRComponent.getReleaseSlider() };


	// distortion controls
	juce::ToggleButton distortionToggleButton{ "Distortion" };
	fumeUI::KeyboardSlider distortionDriveSlider{ "Distortion Drive", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::LabeledSliderContainer distortionDriveLabel{ distortionDriveSlider, "Drive" };
	fumeUI::ParameterSliderAttachment distortionDriveSliderAttachment{ getPlugin()->distortion, distortionDriveSlider };

	// chorus controls
	juce::ToggleButton chorusToggleButton{ "Chorus" };
	fumeUI::KeyboardSlider chorusSpeedSlider{ "Chorus Speed", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider chorusDepthSlider{ "Chorus Depth", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider chorusWidthSlider{ "Chorus Width", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider chorusMixSlider{ "Chorus Mix", &getUIContext().extendedEdit.getUndoManager() };

	fumeUI::LabeledSliderContainer chorusSpeedLabel{ chorusSpeedSlider, "Speed" };
	fumeUI::LabeledSliderContainer chorusDepthLabel{ chorusDepthSlider, "Depth" };
	fumeUI::LabeledSliderContainer chorusWidthLabel{ chorusWidthSlider, "Width" };
	fumeUI::LabeledSliderContainer chorusMixLabel{ chorusMixSlider, "Mix" };

	fumeUI::ParameterSliderAttachment chorusSpeedSliderAttachment{ getPlugin()->chorusSpeed, chorusSpeedSlider };
	fumeUI::ParameterSliderAttachment chorusDepthSliderAttachment{ getPlugin()->chorusDepth, chorusDepthSlider };
	fumeUI::ParameterSliderAttachment chorusWidthSliderAttachment{ getPlugin()->chorusWidth, chorusWidthSlider };
	fumeUI::ParameterSliderAttachment chorusMixSliderAttachment{ getPlugin()->chorusMix, chorusMixSlider };

	// delay controls
	juce::ToggleButton delayToggleButton{ "Delay" };
	fumeUI::KeyboardSlider delayTimeSlider{ "Delay Time", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider delayFeedbackSlider{ "Delay Feedback", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider delayCrossfeedSlider{ "Delay Crossfeed Pass", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider delayMixSlider{ "Delay Mix", &getUIContext().extendedEdit.getUndoManager() };

	fumeUI::LabeledSliderContainer delayTimeLabel{ delayTimeSlider, "Time" };
	fumeUI::LabeledSliderContainer delayFeedbackLabel{ delayFeedbackSlider, "Feedback" };
	fumeUI::LabeledSliderContainer delayCrossfeedLabel{ delayCrossfeedSlider, "Crossfeed" };
	fumeUI::LabeledSliderContainer delayMixLabel{ delayMixSlider, "Mix" };

	fumeUI::ParameterSliderAttachment delayFeedbackSliderAttachment{ getPlugin()->delayFeedback, delayFeedbackSlider };
	fumeUI::ParameterSliderAttachment delayCrossfeedSliderAttachment{ getPlugin()->delayCrossfeed, delayCrossfeedSlider };
	fumeUI::ParameterSliderAttachment delayMixSliderAttachment{ getPlugin()->delayMix, delayMixSlider };

	// reverb controls
	juce::ToggleButton reverbToggleButton{ "Reverb" };
	fumeUI::KeyboardSlider reverbSizeSlider{ "Reverb Size", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider reverbDampingSlider{ "Reverb Damping", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider reverbWidthSlider{ "Reverb Width", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider reverbMixSlider{ "Reverb Mix", &getUIContext().extendedEdit.getUndoManager() };

	fumeUI::LabeledSliderContainer reverbSizeLabel{ reverbSizeSlider, "Size" };
	fumeUI::LabeledSliderContainer reverbDampingLabel{ reverbDampingSlider, "Damping" };
	fumeUI::LabeledSliderContainer reverbWidthLabel{ reverbWidthSlider, "Width" };
	fumeUI::LabeledSliderContainer reverbMixLabel{ reverbMixSlider, "Mix" };

	fumeUI::ParameterSliderAttachment reverbSizeSliderAttachment{ getPlugin()->reverbSize, reverbSizeSlider };
	fumeUI::ParameterSliderAttachment reverbDampingSliderAttachment{ getPlugin()->reverbDamping, reverbDampingSlider };
	fumeUI::ParameterSliderAttachment reverbWidthSliderAttachment{ getPlugin()->reverbWidth, reverbWidthSlider };
	fumeUI::ParameterSliderAttachment reverbMixSliderAttachment{ getPlugin()->reverbMix, reverbMixSlider };

	// modulation controls

	fumeUI::ADSRComponent env1Component{ getUIContext() };
	fumeUI::ADSRComponent env2Component{ getUIContext() };

	fumeUI::OptionsSlider lfo1WaveSlider{ "LFO1 Wave", &getUIContext().extendedEdit.getUndoManager(),{ "Sine", "Square", "Triangle", "Saw" } };
	fumeUI::KeyboardSlider lfo1RateSlider{ "LFO1 Rate", &getUIContext().extendedEdit.getUndoManager() };
	juce::ToggleButton lfo1SyncToggleButton{ "LFO1 Sync" };
	fumeUI::KeyboardSlider lfo1DepthSlider{ "LFO1 Depth", &getUIContext().extendedEdit.getUndoManager() };

	fumeUI::OptionsSlider lfo2WaveSlider{ "LFO2 Wave", &getUIContext().extendedEdit.getUndoManager(),{ "Sine", "Square", "Triangle", "Saw" } };
	fumeUI::KeyboardSlider lfo2RateSlider{ "LFO2 Rate", &getUIContext().extendedEdit.getUndoManager() };
	juce::ToggleButton lfo2SyncToggleButton{ "LFO2 Sync" };
	fumeUI::KeyboardSlider lfo2DepthSlider{ "LFO2 Depth", &getUIContext().extendedEdit.getUndoManager() };

	// global controls

	fumeUI::OptionsSlider modeSlider{ "Mode", &getUIContext().extendedEdit.getUndoManager(),{ "Mono", "Legato", "Poly" } };
	fumeUI::KeyboardSlider levelSlider{ "Level", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider legatoSlider{ "Legato", &getUIContext().extendedEdit.getUndoManager() };
	fumeUI::KeyboardSlider voicesSlider{ "Voices", &getUIContext().extendedEdit.getUndoManager() };

	fumeUI::ADSRComponent ampADSRComponent{ getUIContext() };
	juce::ToggleButton analogAmpEnvToggleButton{ "Analog Amp Env" };
	
	// modulation attachments

	fumeUI::ParameterSliderAttachment env1ASliderAttachment{ getPlugin()->modEnvParams[0]->modAttack, env1Component.getAttackSlider() };
	fumeUI::ParameterSliderAttachment env1DSliderAttachment{ getPlugin()->modEnvParams[0]->modDecay, env1Component.getDecaySlider() };
	fumeUI::ParameterSliderAttachment env1SSliderAttachment{ getPlugin()->modEnvParams[0]->modSustain, env1Component.getSustainSlider() };
	fumeUI::ParameterSliderAttachment env1RSliderAttachment{ getPlugin()->modEnvParams[0]->modRelease, env1Component.getReleaseSlider() };

	fumeUI::ParameterSliderAttachment env2ASliderAttachment{ getPlugin()->modEnvParams[1]->modAttack, env2Component.getAttackSlider() };
	fumeUI::ParameterSliderAttachment env2DSliderAttachment{ getPlugin()->modEnvParams[1]->modDecay, env2Component.getDecaySlider() };
	fumeUI::ParameterSliderAttachment env2SSliderAttachment{ getPlugin()->modEnvParams[1]->modSustain, env2Component.getSustainSlider() };
	fumeUI::ParameterSliderAttachment env2RSliderAttachment{ getPlugin()->modEnvParams[1]->modRelease, env2Component.getReleaseSlider() };

	// global attachments

	fumeUI::ParameterSliderAttachment ampASliderAttachment{ getPlugin()->ampAttack, ampADSRComponent.getAttackSlider() };
	fumeUI::ParameterSliderAttachment ampDSliderAttachment{ getPlugin()->ampDecay, ampADSRComponent.getDecaySlider() };
	fumeUI::ParameterSliderAttachment ampSSliderAttachment{ getPlugin()->ampSustain, ampADSRComponent.getSustainSlider() };
	fumeUI::ParameterSliderAttachment ampRSliderAttachment{ getPlugin()->ampRelease, ampADSRComponent.getReleaseSlider() };


	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FourOscPluginComponent)
};
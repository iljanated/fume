cmake_minimum_required(VERSION 3.22)
project(Fume VERSION 1.0.0 LANGUAGES C CXX)

# Forceer C++20 (Cruciaal voor moderne Tracktion Engine versies)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ------------------------------------------------------------------
# 1. Laad JUCE in vanuit de tracktion_engine submodule
# ------------------------------------------------------------------
# JUCE bevindt zich in modules/tracktion_engine/modules/juce
add_subdirectory(modules/tracktion_engine/modules/juce)

# ------------------------------------------------------------------
# 2. Definieer de GUI App via JUCE
# ------------------------------------------------------------------
juce_add_gui_app(Fume
    PRODUCT_NAME "Fume"
    VERSION "1.0.0"
    BUNDLE_ID "com.ig91.fume"
    IS_BACKGROUND_APP FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    NEEDS_AUDIO_INPUT TRUE
    NEEDS_AUDIO_OUTPUT TRUE
)

target_include_directories(Fume PRIVATE
    src
    src/common
    src/clipeditor
    src/clipeditor/midiclip
    src/clipeditor/midiclip/toolstates
    src/pluginchain
    src/pluginchain/plugins
    src/selectables
    src/tracklist
    src/tracklist/toolstates
)

# Bronbestanden koppelen
target_sources(Fume PRIVATE
    src/CarrouselComponent.h
    src/clipeditor/ClipEditorComponent.cpp
    src/clipeditor/ClipEditorComponent.h
    src/clipeditor/ClipEditorImplementationComponent.h
    src/clipeditor/midiclip/MidiEventsEditorComponent.cpp
    src/clipeditor/midiclip/MidiEventsEditorComponent.h
    src/clipeditor/midiclip/MidiEventsEditorCursorComponent.cpp
    src/clipeditor/midiclip/MidiEventsEditorCursorComponent.h
    src/clipeditor/midiclip/MidiClipEditorComponent.cpp
    src/clipeditor/midiclip/MidiClipEditorComponent.h
    src/clipeditor/midiclip/MidiClipOptionsComponent.cpp
    src/clipeditor/midiclip/MidiClipOptionsComponent.h
    src/clipeditor/midiclip/PianoRollComponent.h
    src/clipeditor/midiclip/MidiClipTimelineComponent.h
    src/clipeditor/midiclip/toolstates/MidiClipDeleteToolState.cpp
    src/clipeditor/midiclip/toolstates/MidiClipDeleteToolState.h
    src/clipeditor/midiclip/toolstates/MidiClipMoveToolState.cpp
    src/clipeditor/midiclip/toolstates/MidiClipMoveToolState.h
    src/clipeditor/midiclip/toolstates/MidiClipSelectToolState.cpp
    src/clipeditor/midiclip/toolstates/MidiClipSelectToolState.h
    src/clipeditor/midiclip/toolstates/MidiClipToolState.h
    src/clipeditor/midiclip/toolstates/MidiClipWriteToolState.cpp
    src/clipeditor/midiclip/toolstates/MidiClipWriteToolState.h
    src/clipeditor/midiclip/toolstates/MidiClipZoomToolState.cpp
    src/clipeditor/midiclip/toolstates/MidiClipZoomToolState.h
    src/common/CardinalFocusTraverser.cpp
    src/common/CardinalFocusTraverser.h
    src/common/ExtendedEdit.cpp
    src/common/ExtendedEdit.h
    src/common/ExtendedMidiClip.cpp
    src/common/ExtendedMidiClip.h
    src/common/InputComponents.cpp
    src/common/InputComponents.h
    src/common/InputManager.cpp
    src/common/InputManager.h
    src/common/ManualLassoComponent.h
    src/common/SampleSelectorModal.h
    src/common/ToolState.h
    src/common/UIContext.h
    src/common/UIMidiClipContext.h
    src/common/Utilities.cpp
    src/common/Utilities.h
    src/common/VarConverters.h
    src/EditContainerComponent.cpp
    src/EditContainerComponent.h
    src/EditManager.cpp
    src/EditManager.h
    src/FumeLookAndFeel.h
    src/Main.cpp
    src/MainComponent.cpp
    src/MainComponent.h
    src/ManualViewport.h
    src/OptionsComponent.cpp
    src/OptionsComponent.h
    src/pluginchain/plugins/DrSamplerPlugin.cpp
    src/pluginchain/plugins/DrSamplerPlugin.h
    src/pluginchain/DrSamplerPluginComponent.cpp
    src/pluginchain/DrSamplerPluginComponent.h
    src/pluginchain/FourOscPluginComponent.cpp
    src/pluginchain/FourOscPluginComponent.h
    src/pluginchain/LevelMeterPluginComponent.h
    src/pluginchain/PluginChainComponent.cpp
    src/pluginchain/PluginChainComponent.h
    src/pluginchain/PluginSelectorModal.h
    src/pluginchain/PluginWrapperComponent.h
    src/pluginchain/SamplerPluginComponent.h
    src/pluginchain/VolumeAndPanPluginComponent.h
    src/selectables/SelectableClipClass.cpp
    src/selectables/SelectableClipClass.h
    src/tracklist/AudioClipComponent.cpp
    src/tracklist/AudioClipComponent.h
    src/tracklist/ClipComponent.cpp
    src/tracklist/ClipComponent.h
    src/tracklist/MidiClipComponent.cpp
    src/tracklist/MidiClipComponent.h
    src/tracklist/TrackListCursorComponent.cpp
    src/tracklist/TrackListCursorComponent.h
    src/tracklist/TrackListOptionsComponent.cpp
    src/tracklist/TrackListOptionsComponent.h
    src/tracklist/TrackListTimelineComponent.h
    src/tracklist/toolstates/TrackListCopyToolState.cpp
    src/tracklist/toolstates/TrackListCopyToolState.h
    src/tracklist/toolstates/TrackListDeleteToolState.cpp
    src/tracklist/toolstates/TrackListDeleteToolState.h
    src/tracklist/toolstates/TrackListGlueToolState.cpp
    src/tracklist/toolstates/TrackListGlueToolState.h
    src/tracklist/toolstates/TrackListLassoingToolState.cpp
    src/tracklist/toolstates/TrackListLassoingToolState.h
    src/tracklist/toolstates/TrackListMoveToolState.cpp
    src/tracklist/toolstates/TrackListMoveToolState.h
    src/tracklist/toolstates/TrackListPasteToolState.cpp
    src/tracklist/toolstates/TrackListPasteToolState.h
    src/tracklist/toolstates/TrackListResizeToolState.cpp
    src/tracklist/toolstates/TrackListResizeToolState.h
    src/tracklist/toolstates/TrackListSelectToolState.cpp
    src/tracklist/toolstates/TrackListSelectToolState.h
    src/tracklist/toolstates/TrackListSliceToolState.cpp
    src/tracklist/toolstates/TrackListSliceToolState.h
    src/tracklist/toolstates/TrackListToolState.h
    src/tracklist/toolstates/TrackListWriteToolState.cpp
    src/tracklist/toolstates/TrackListWriteToolState.h
    src/tracklist/toolstates/TrackListZoomToolState.cpp
    src/tracklist/toolstates/TrackListZoomToolState.h
    src/tracklist/TrackComponent.cpp
    src/tracklist/TrackComponent.h
    src/tracklist/TrackHeadersComponent.cpp
    src/tracklist/TrackHeadersComponent.h
    src/tracklist/TrackListComponent.cpp
    src/tracklist/TrackListComponent.h
    src/tracklist/TrackListContainerComponent.cpp
    src/tracklist/TrackListContainerComponent.h
    src/TransportComponent.cpp
    "src/TransportComponent.h")

# Koppel de standaard JUCE modules
target_link_libraries(Fume PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_devices
    juce::juce_gui_extra
)

juce_generate_juce_header(Fume)

# ------------------------------------------------------------------
# 3. Voeg de Tracktion Engine modules toe
# ------------------------------------------------------------------
# Nu JUCE geladen is, kunnen we de extra Tracktion modules registreren
juce_add_modules(
    modules/tracktion_engine/modules/tracktion_engine
    modules/tracktion_engine/modules/tracktion_core
    modules/tracktion_engine/modules/tracktion_graph
    ALIAS_NAMESPACE tracktion
)

# ------------------------------------------------------------------
# SDL3 integratie
set(SDL3_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/SDL3/cmake")
find_package(SDL3 REQUIRED CONFIG)

# Koppel tracktion_engine aan je applicatie
target_link_libraries(Fume PRIVATE
    tracktion::tracktion_engine
    SDL3::SDL3
)

# OPLOSSING: Schakel VST2 hosting uit om audioeffectx.h fout te omzeilen
target_compile_definitions(Fume PRIVATE
    JUCE_PLUGINHOST_VST=0
    JUCE_PLUGINHOST_VST3=1  # Zorgt dat VST3-hosting wel aan blijft staan
)


# Extra compiler instellingen voor Visual Studio (MSVC)
if(MSVC)
    target_compile_options(Fume PRIVATE /W4 /WX-)
endif()

if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:SDL3::SDL3>"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    )
endif()
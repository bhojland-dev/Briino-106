cmake_minimum_required(VERSION 3.22)
project(Briino106 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version")
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Universal binary on macOS")

# JUCE: use a local checkout if JUCE_DIR is given, otherwise fetch it.
set(JUCE_DIR "" CACHE PATH "Path to a local JUCE checkout (optional)")
if(JUCE_DIR)
  add_subdirectory(${JUCE_DIR} JUCE EXCLUDE_FROM_ALL)
else()
  include(FetchContent)
  FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.12
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
endif()

set(BRIINO_FORMATS VST3 Standalone)
if(APPLE)
  list(APPEND BRIINO_FORMATS AU)
endif()

juce_add_plugin(Briino106
  COMPANY_NAME "Briino"
  PRODUCT_NAME "Briino-106"
  BUNDLE_ID "dk.briino106.synth"
  ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Icon/briino106-icon.png"
  PLUGIN_MANUFACTURER_CODE Bri6
  PLUGIN_CODE B106
  FORMATS ${BRIINO_FORMATS}
  IS_SYNTH TRUE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT FALSE
  IS_MIDI_EFFECT FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS FALSE
  COPY_PLUGIN_AFTER_BUILD FALSE
  VST3_CATEGORIES Instrument Synth
  AU_MAIN_TYPE kAudioUnitType_MusicDevice)

# Panel images made by tools/ui/render-assets.js.
file(GLOB BRIINO_UI_IMAGES CONFIGURE_DEPENDS Resources/UI/*.jpg Resources/UI/*.png)

juce_add_binary_data(BriinoData SOURCES
  Resources/Fonts/BarlowSemiCondensed-SemiBold.ttf
  ${BRIINO_UI_IMAGES})

target_sources(Briino106 PRIVATE
  Source/PluginProcessor.cpp
  Source/PluginEditor.cpp
  Source/Presets.cpp
  Source/PatchFile.cpp)

target_compile_definitions(Briino106 PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(Briino106
  PRIVATE BriinoData juce::juce_audio_utils
  PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)

# Offline render test: plays every patch through the engine and checks the output.
option(BRIINO_BUILD_TESTS "Build the offline render test" ON)
if(BRIINO_BUILD_TESTS)
  juce_add_console_app(BriinoRenderTest PRODUCT_NAME "BriinoRenderTest")
  target_sources(BriinoRenderTest PRIVATE Tests/RenderTest.cpp Source/Presets.cpp Source/PatchFile.cpp)
  target_include_directories(BriinoRenderTest PRIVATE Source)
  target_compile_definitions(BriinoRenderTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=1)
  target_link_libraries(BriinoRenderTest
    PRIVATE juce::juce_audio_basics juce::juce_audio_formats juce::juce_core
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
endif()

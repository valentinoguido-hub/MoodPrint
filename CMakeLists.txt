cmake_minimum_required(VERSION 3.22)
project(MoodPrint VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.8 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(MoodPrint
  COMPANY_NAME "Elaven"
  PLUGIN_MANUFACTURER_CODE Elav
  PLUGIN_CODE Mdpr
  FORMATS VST3
  PRODUCT_NAME "MoodPrint"
  NEEDS_WEB_BROWSER TRUE
  NEEDS_WEBVIEW2 TRUE)

juce_add_binary_data(Assets SOURCES Source/MoodPrint.html)
target_sources(MoodPrint PRIVATE Source/Plugin.cpp)
target_compile_definitions(MoodPrint PUBLIC
  JUCE_WEB_BROWSER=1
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1)
target_link_libraries(MoodPrint PRIVATE Assets juce::juce_audio_utils juce::juce_gui_extra
  PUBLIC juce::juce_recommended_config_flags)

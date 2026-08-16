cmake_minimum_required(VERSION 3.22)

project(LeapRibbonMidiFx VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------------------------------
# JUCE
#
# Beklenen klasör yapısı:
#
# LeapRibbonMidiFx/
# ├── CMakeLists.txt
# ├── JUCE/
# ├── Source/
# └── LeapSDK/
# --------------------------------------------------------------------------

set(
    JUCE_DIR
    "${CMAKE_SOURCE_DIR}/JUCE"
    CACHE PATH
    "Path to JUCE source directory"
)

add_subdirectory("${JUCE_DIR}" JUCE)

# --------------------------------------------------------------------------
# Ultraleap / LeapC SDK
#
# Beklenen örnek yapı:
#
# LeapSDK/
# ├── include/
# │   └── LeapC.h
# └── lib/
#     └── x64/
#         ├── LeapC.lib
#         └── LeapC.dll
# --------------------------------------------------------------------------

set(
    LEAP_SDK_DIR
    "${CMAKE_SOURCE_DIR}/LeapSDK"
    CACHE PATH
    "Path to the Ultraleap LeapC SDK root"
)

if(WIN32)
    set(LEAP_INCLUDE_DIR "${LEAP_SDK_DIR}/include")
    set(LEAP_LIBRARY     "${LEAP_SDK_DIR}/lib/x64/LeapC.lib")
    set(LEAP_RUNTIME_DLL "${LEAP_SDK_DIR}/lib/x64/LeapC.dll")
elseif(APPLE)
    set(LEAP_INCLUDE_DIR "${LEAP_SDK_DIR}/include")
    set(LEAP_LIBRARY     "${LEAP_SDK_DIR}/lib/libLeapC.dylib")
else()
    set(LEAP_INCLUDE_DIR "${LEAP_SDK_DIR}/include")
    set(LEAP_LIBRARY     "${LEAP_SDK_DIR}/lib/x64/libLeapC.so")
endif()

if(NOT EXISTS "${LEAP_INCLUDE_DIR}/LeapC.h")
    message(FATAL_ERROR
        "LeapC.h bulunamadi: ${LEAP_INCLUDE_DIR}/LeapC.h"
    )
endif()

if(NOT EXISTS "${LEAP_LIBRARY}")
    message(FATAL_ERROR
        "LeapC kutuphanesi bulunamadi: ${LEAP_LIBRARY}"
    )
endif()

if(WIN32 AND NOT EXISTS "${LEAP_RUNTIME_DLL}")
    message(FATAL_ERROR
        "LeapC.dll bulunamadi: ${LEAP_RUNTIME_DLL}"
    )
endif()

# --------------------------------------------------------------------------
# JUCE Plug-in
#
# Cubase testi için MIDI effect yerine Instrument olarak tanımlanmıştır.
# Audio çıkışı sessiz olacak, fakat MIDI event output üretmeye devam edecektir.
# --------------------------------------------------------------------------

juce_add_plugin(LeapRibbonMidiFx
    COMPANY_NAME "YourCompany"

    BUNDLE_ID "com.yourcompany.leapribbonmidifx"

    PLUGIN_MANUFACTURER_CODE Ycmp
    PLUGIN_CODE Lrmf

    FORMATS
        VST3
        Standalone

    PRODUCT_NAME "Leap Ribbon MIDI FX"

    IS_SYNTH TRUE
    IS_MIDI_EFFECT FALSE

    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE

    EDITOR_WANTS_KEYBOARD_FOCUS FALSE

    COPY_PLUGIN_AFTER_BUILD FALSE

    VST3_CATEGORIES
        Instrument
        Synth
)

# --------------------------------------------------------------------------
# Kaynak dosyalar
# --------------------------------------------------------------------------

target_sources(LeapRibbonMidiFx
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        Source/LeapInputManager.cpp
        Source/LeapInputManager.h
)

target_include_directories(LeapRibbonMidiFx
    PRIVATE
        "${LEAP_INCLUDE_DIR}"
)

# --------------------------------------------------------------------------
# Compile definitions
# --------------------------------------------------------------------------

target_compile_definitions(LeapRibbonMidiFx
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

# --------------------------------------------------------------------------
# Link libraries
# --------------------------------------------------------------------------

target_link_libraries(LeapRibbonMidiFx
    PRIVATE
        "${LEAP_LIBRARY}"

        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_audio_basics
        juce::juce_gui_extra
        juce::juce_gui_basics
        juce::juce_graphics
        juce::juce_events
        juce::juce_core

    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# --------------------------------------------------------------------------
# LeapC runtime DLL kopyalama
# --------------------------------------------------------------------------

if(WIN32)
    add_custom_command(
        TARGET LeapRibbonMidiFx
        POST_BUILD

        COMMAND
            ${CMAKE_COMMAND} -E copy_if_different
            "${LEAP_RUNTIME_DLL}"
            "$<TARGET_FILE_DIR:LeapRibbonMidiFx>"

        COMMENT
            "LeapC.dll plug-in binary klasorune kopyalaniyor"
    )

    add_custom_command(
        TARGET LeapRibbonMidiFx_Standalone
        POST_BUILD

        COMMAND
            ${CMAKE_COMMAND} -E copy_if_different
            "${LEAP_RUNTIME_DLL}"
            "$<TARGET_FILE_DIR:LeapRibbonMidiFx_Standalone>"

        COMMENT
            "LeapC.dll Standalone klasorune kopyalaniyor"
    )

    add_custom_command(
        TARGET LeapRibbonMidiFx_VST3
        POST_BUILD

        COMMAND
            ${CMAKE_COMMAND} -E copy_if_different
            "${LEAP_RUNTIME_DLL}"
            "$<TARGET_FILE_DIR:LeapRibbonMidiFx_VST3>"

        COMMENT
            "LeapC.dll VST3 binary klasorune kopyalaniyor"
    )
endif()

# --------------------------------------------------------------------------
# JUCE-generated header
# --------------------------------------------------------------------------

juce_generate_juce_header(LeapRibbonMidiFx)
/* ==================================== JUCER_BINARY_RESOURCE ====================================

   This is an auto-generated file: Any edits you make may be overwritten!

*/

#include <cstring>

namespace BinaryData
{

//================== CMakeLists.txt.txt ==================
static const unsigned char temp_binary_data_0[] =
"cmake_minimum_required(VERSION 3.22)\r\n"
"\r\n"
"project(LeapRibbonMidiFx VERSION 1.0.0)\r\n"
"\r\n"
"set(CMAKE_CXX_STANDARD 17)\r\n"
"set(CMAKE_CXX_STANDARD_REQUIRED ON)\r\n"
"set(CMAKE_CXX_EXTENSIONS OFF)\r\n"
"\r\n"
"# --------------------------------------------------------------------------\r\n"
"# JUCE\r\n"
"#\r\n"
"# Beklenen klas\xc3\xb6r yap\xc4\xb1s\xc4\xb1:\r\n"
"#\r\n"
"# LeapRibbonMidiFx/\r\n"
"# \xe2\x94\x9c\xe2\x94\x80\xe2\x94\x80 CMakeLists.txt\r\n"
"# \xe2\x94\x9c\xe2\x94\x80\xe2\x94\x80 JUCE/\r\n"
"# \xe2\x94\x9c\xe2\x94\x80\xe2\x94\x80 Source/\r\n"
"# \xe2\x94\x94\xe2\x94\x80\xe2\x94\x80 LeapSDK/\r\n"
"# --------------------------------------------------------------------------\r\n"
"\r\n"
"add_subdirectory(JUCE)\r\n"
"\r\n"
"# --------------------------------------------------------------------------\r\n"
"# Ultraleap / LeapC SDK\r\n"
"#\r\n"
"# Beklenen \xc3\xb6rnek yap\xc4\xb1:\r\n"
"#\r\n"
"# LeapSDK/\r\n"
"# \xe2\x94\x9c\xe2\x94\x80\xe2\x94\x80 include/\r\n"
"# \xe2\x94\x82   \xe2\x94\x94\xe2\x94\x80\xe2\x94\x80 LeapC.h\r\n"
"# \xe2\x94\x94\xe2\x94\x80\xe2\x94\x80 lib/\r\n"
"#     \xe2\x94\x94\xe2\x94\x80\xe2\x94\x80 x64/\r\n"
"#         \xe2\x94\x9c\xe2\x94\x80\xe2\x94\x80 LeapC.lib\r\n"
"#         \xe2\x94\x94\xe2\x94\x80\xe2\x94\x80 LeapC.dll\r\n"
"# --------------------------------------------------------------------------\r\n"
"\r\n"
"set(\r\n"
"    LEAP_SDK_DIR\r\n"
"    \"${CMAKE_SOURCE_DIR}/LeapSDK\"\r\n"
"    CACHE PATH\r\n"
"    \"Path to the Ultraleap LeapC SDK root\"\r\n"
")\r\n"
"\r\n"
"if(WIN32)\r\n"
"    set(LEAP_INCLUDE_DIR \"${LEAP_SDK_DIR}/include\")\r\n"
"    set(LEAP_LIBRARY     \"${LEAP_SDK_DIR}/lib/x64/LeapC.lib\")\r\n"
"    set(LEAP_RUNTIME_DLL \"${LEAP_SDK_DIR}/lib/x64/LeapC.dll\")\r\n"
"elseif(APPLE)\r\n"
"    set(LEAP_INCLUDE_DIR \"${LEAP_SDK_DIR}/include\")\r\n"
"    set(LEAP_LIBRARY     \"${LEAP_SDK_DIR}/lib/libLeapC.dylib\")\r\n"
"else()\r\n"
"    set(LEAP_INCLUDE_DIR \"${LEAP_SDK_DIR}/include\")\r\n"
"    set(LEAP_LIBRARY     \"${LEAP_SDK_DIR}/lib/x64/libLeapC.so\")\r\n"
"endif()\r\n"
"\r\n"
"if(NOT EXISTS \"${LEAP_INCLUDE_DIR}/LeapC.h\")\r\n"
"    message(FATAL_ERROR\r\n"
"        \"LeapC.h bulunamadi: ${LEAP_INCLUDE_DIR}/LeapC.h\"\r\n"
"    )\r\n"
"endif()\r\n"
"\r\n"
"if(NOT EXISTS \"${LEAP_LIBRARY}\")\r\n"
"    message(FATAL_ERROR\r\n"
"        \"LeapC kutuphanesi bulunamadi: ${LEAP_LIBRARY}\"\r\n"
"    )\r\n"
"endif()\r\n"
"\r\n"
"if(WIN32 AND NOT EXISTS \"${LEAP_RUNTIME_DLL}\")\r\n"
"    message(FATAL_ERROR\r\n"
"        \"LeapC.dll bulunamadi: ${LEAP_RUNTIME_DLL}\"\r\n"
"    )\r\n"
"endif()\r\n"
"\r\n"
"# --------------------------------------------------------------------------\r\n"
"# JUCE Plug-in\r\n"
"#\r\n"
"# Cubase testi i\xc3\xa7in MIDI effect yerine Instrument olarak tan\xc4\xb1mlanm\xc4\xb1\xc5\x9ft\xc4\xb1r.\r\n"
"# Audio \xc3\xa7\xc4\xb1k\xc4\xb1\xc5\x9f\xc4\xb1 sessiz olacak, fakat MIDI event output \xc3\xbcretmeye devam edecektir.\r\n"
"# --------------------------------------------------------------------------\r\n"
"\r\n"
"juce_add_plugin(LeapRibbonMidiFx\r\n"
"    COMPANY_NAME \"YourCompany\"\r\n"
"\r\n"
"    BUNDLE_ID \"com.yourcompany.leapribbonmidifx\"\r\n"
"\r\n"
"    PLUGIN_MANUFACTURER_CODE Ycmp\r\n"
"    PLUGIN_CODE Lrmf\r\n"
"\r\n"
"    FORMATS\r\n"
"        VST3\r\n"
"        Standalone\r\n"
"\r\n"
"    PRODUCT_NAME \"Leap Ribbon MIDI FX\"\r\n"
"\r\n"
"    IS_SYNTH TRUE\r\n"
"    IS_MIDI_EFFECT FALSE\r\n"
"\r\n"
"    NEEDS_MIDI_INPUT TRUE\r\n"
"    NEEDS_MIDI_OUTPUT TRUE\r\n"
"\r\n"
"    EDITOR_WANTS_KEYBOARD_FOCUS FALSE\r\n"
"\r\n"
"    COPY_PLUGIN_AFTER_BUILD FALSE\r\n"
"\r\n"
"    VST3_CATEGORIES\r\n"
"        Instrument\r\n"
"        Synth\r\n"
")\r\n"
"\r\n"
"# --------------------------------------------------------------------------\r\n"
"# Kaynak dosyalar\r\n"
"# --------------------------------------------------------------------------\r\n"
"\r\n"
"target_sources(LeapRibbonMidiFx\r\n"
"    PRIVATE\r\n"
"        Source/PluginProcessor.cpp\r\n"
"        Source/PluginProcessor.h\r\n"
"        Source/PluginEditor.cpp\r\n"
"        Source/PluginEditor.h\r\n"
"        Source/LeapInputManager.cpp\r\n"
"        Source/LeapInputManager.h\r\n"
")\r\n"
"\r\n"
"target_include_directories(LeapRibbonMidiFx\r\n"
"    PRIVATE\r\n"
"        \"${LEAP_INCLUDE_DIR}\"\r\n"
")\r\n"
"\r\n"
"# --------------------------------------------------------------------------\r\n"
"# Compile definitions\r\n"
"# --------------------------------------------------------------------------\r\n"
"\r\n"
"target_compile_definitions(LeapRibbonMidiFx\r\n"
"    PUBLIC\r\n"
"        JUCE_WEB_BROWSER=0\r\n"
"        JUCE_USE_CURL=0\r\n"
"        JUCE_VST3_CAN_REPLACE_VST2=0\r\n"
")\r\n"
"\r\n"
"# --------------------------------------------------------------------------\r\n"
"# Link libraries\r\n"
"# --------------------------------------------------------------------------\r\n"
"\r\n"
"target_link_libraries(LeapRibbonMidiFx\r\n"
"    PRIVATE\r\n"
"        \"${LEAP_LIBRARY}\"\r\n"
"\r\n"
"        juce::juce_audio_utils\r\n"
"        juce::juce_audio_processors\r\n"
"        juce::juce_audio_basics\r\n"
"        juce::juce_gui_extra\r\n"
"        juce::juce_gui_basics\r\n"
"        juce::juce_graphics\r\n"
"        juce::juce_events\r\n"
"        juce::juce_core\r\n"
"\r\n"
"    PUBLIC\r\n"
"        juce::juce_recommended_config_flags\r\n"
"        juce::juce_recommended_lto_flags\r\n"
"        juce::juce_recommended_warning_flags\r\n"
")\r\n"
"\r\n"
"# --------------------------------------------------------------------------\r\n"
"# LeapC runtime DLL kopyalama\r\n"
"# --------------------------------------------------------------------------\r\n"
"\r\n"
"if(WIN32)\r\n"
"    add_custom_command(\r\n"
"        TARGET LeapRibbonMidiFx\r\n"
"        POST_BUILD\r\n"
"\r\n"
"        COMMAND\r\n"
"            ${CMAKE_COMMAND} -E copy_if_different\r\n"
"            \"${LEAP_RUNTIME_DLL}\"\r\n"
"            \"$<TARGET_FILE_DIR:LeapRibbonMidiFx>\"\r\n"
"\r\n"
"        COMMENT\r\n"
"            \"LeapC.dll plug-in binary klasorune kopyalaniyor\"\r\n"
"    )\r\n"
"\r\n"
"    add_custom_command(\r\n"
"        TARGET LeapRibbonMidiFx_Standalone\r\n"
"        POST_BUILD\r\n"
"\r\n"
"        COMMAND\r\n"
"            ${CMAKE_COMMAND} -E copy_if_different\r\n"
"            \"${LEAP_RUNTIME_DLL}\"\r\n"
"            \"$<TARGET_FILE_DIR:LeapRibbonMidiFx_Standalone>\"\r\n"
"\r\n"
"        COMMENT\r\n"
"            \"LeapC.dll Standalone klasorune kopyalaniyor\"\r\n"
"    )\r\n"
"\r\n"
"    add_custom_command(\r\n"
"        TARGET LeapRibbonMidiFx_VST3\r\n"
"        POST_BUILD\r\n"
"\r\n"
"        COMMAND\r\n"
"            ${CMAKE_COMMAND} -E copy_if_different\r\n"
"            \"${LEAP_RUNTIME_DLL}\"\r\n"
"            \"$<TARGET_FILE_DIR:LeapRibbonMidiFx_VST3>\"\r\n"
"\r\n"
"        COMMENT\r\n"
"            \"LeapC.dll VST3 binary klasorune kopyalaniyor\"\r\n"
"    )\r\n"
"endif()\r\n"
"\r\n"
"# --------------------------------------------------------------------------\r\n"
"# JUCE-generated header\r\n"
"# --------------------------------------------------------------------------\r\n"
"\r\n"
"juce_generate_juce_header(LeapRibbonMidiFx)";

const char* CMakeLists_txt_txt = (const char*) temp_binary_data_0;


const char* getNamedResource (const char* resourceNameUTF8, int& numBytes);
const char* getNamedResource (const char* resourceNameUTF8, int& numBytes)
{
    unsigned int hash = 0;

    if (resourceNameUTF8 != nullptr)
        while (*resourceNameUTF8 != 0)
            hash = 31 * hash + (unsigned int) *resourceNameUTF8++;

    switch (hash)
    {
        case 0x567ccc26:  numBytes = 5714; return CMakeLists_txt_txt;
        default: break;
    }

    numBytes = 0;
    return nullptr;
}

const char* namedResourceList[] =
{
    "CMakeLists_txt_txt"
};

const char* originalFilenames[] =
{
    "CMakeLists.txt.txt"
};

const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8);
const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8)
{
    for (unsigned int i = 0; i < (sizeof (namedResourceList) / sizeof (namedResourceList[0])); ++i)
        if (strcmp (namedResourceList[i], resourceNameUTF8) == 0)
            return originalFilenames[i];

    return nullptr;
}

}

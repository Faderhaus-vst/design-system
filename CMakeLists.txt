cmake_minimum_required(VERSION 3.22)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(DesignSystem VERSION 1.0.0)

add_subdirectory(libs/JUCE)
include(design/DesignSystem.cmake)

# Test: Kontraste und Schriftskala
design_system_add_test()

# Musterseite aller Bausteine, für Bilder: DesignDemo.exe --snapshot bild.png --theme light|dark
juce_add_gui_app(DesignDemo PRODUCT_NAME "Design Demo")
target_sources(DesignDemo PRIVATE demo/DemoMain.cpp)
design_system_add(DesignDemo)
target_compile_definitions(DesignDemo PRIVATE JUCE_USE_CURL=0 JUCE_WEB_BROWSER=0
    JUCE_APPLICATION_NAME_STRING="Design Demo" JUCE_APPLICATION_VERSION_STRING="1.0.0")
target_link_libraries(DesignDemo PRIVATE juce::juce_gui_extra PUBLIC juce::juce_recommended_config_flags)

if(MSVC)
    target_compile_options(DesignDemo PRIVATE /utf-8)
endif()

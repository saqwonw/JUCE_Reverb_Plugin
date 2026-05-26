cmake_minimum_required(VERSION 3.22)

project(HelloJUCE VERSION 1.0.0)

add_subdirectory($ENV{HOME}/JUCE JUCE)

juce_add_console_app(HelloJUCE
    PRODUCT_NAME "HelloJUCE"
)

target_sources(HelloJUCE
    PRIVATE
        Main.cpp
        Delay.cpp
)

target_compile_definitions(HelloJUCE
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

target_link_libraries(HelloJUCE
    PRIVATE
        juce::juce_core
        juce::juce_audio_basics
        juce::juce_audio_formats
)

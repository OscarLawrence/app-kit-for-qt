# Android and iOS build of the same backend and QML as the desktop app.
# Desktop entry point, tests and packaging do not apply here.
if(Qt6_VERSION VERSION_LESS 6.12.1)
    message(FATAL_ERROR "Mobile builds need Qt 6.12.1; found ${Qt6_VERSION}. See README.md.")
endif()

qt_add_executable(starter_app platforms/mobile_main.cpp)
target_compile_definitions(starter_app PRIVATE STARTER_VERSION="${PROJECT_VERSION}")
target_link_libraries(starter_app PRIVATE
    starter_moduleplugin starter_module nak_controlsplugin nak_controls Qt6::Qml Qt6::Quick Qt6::Svg)
qt_import_plugins(starter_app INCLUDE Qt6::QSvgPlugin)
nak_cxx(starter_app)

set(platform_file "${CMAKE_CURRENT_LIST_DIR}")
if(ANDROID)
    string(APPEND platform_file "/android/android.cmake")
else()
    string(APPEND platform_file "/ios/ios.cmake")
endif()
if(NOT EXISTS "${platform_file}")
    message(FATAL_ERROR "This project was not generated for ${CMAKE_SYSTEM_NAME}.")
endif()
include("${platform_file}")

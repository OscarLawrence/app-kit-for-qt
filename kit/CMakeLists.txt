# No .ui files are used; AUTOUIC would treat ui_language.h as a uic header when
# cross-building, so consumers must not have to know this.
set(CMAKE_AUTOUIC OFF)

function(nak_cxx target)
    target_compile_features(${target} PRIVATE cxx_std_20)
    set_target_properties(${target} PROPERTIES CXX_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    enable_language(OBJCXX)
endif()

add_library(nak_core STATIC core/application.cpp core/document_io.cpp core/preferences.cpp)
target_include_directories(nak_core PUBLIC core)
target_link_libraries(nak_core PUBLIC Qt6::Gui)
nak_cxx(nak_core)

add_library(nak_platform STATIC platform/desktop.cpp)
target_include_directories(nak_platform PUBLIC platform)
target_link_libraries(nak_platform PUBLIC nak_core)
option(NAK_WITH_OMARCHY "Build the read-only Omarchy adapter on Linux" ON)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NAK_WITH_OMARCHY)
    target_sources(nak_platform PRIVATE platform/omarchy.cpp)
    target_compile_definitions(nak_platform PUBLIC NAK_HAS_OMARCHY)
endif()
if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    target_sources(nak_platform PRIVATE platform/system_ui_ios.mm)
    target_link_libraries(nak_platform PRIVATE "-framework UIKit")
else()
    target_sources(nak_platform PRIVATE platform/system_ui.cpp)
endif()
nak_cxx(nak_platform)

# Separate from nak_platform: only apps that notify link it.
add_library(nak_notifications STATIC platform/notifications.h)
target_include_directories(nak_notifications PUBLIC platform)
target_link_libraries(nak_notifications PUBLIC Qt6::Core PRIVATE Qt6::Gui)
if(ANDROID)
    target_sources(nak_notifications PRIVATE platform/notifications_android.cpp)
elseif(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    target_sources(nak_notifications PRIVATE platform/notifications_ios.mm)
    target_link_libraries(nak_notifications PRIVATE "-framework UserNotifications")
else()
    target_sources(nak_notifications PRIVATE platform/notifications_none.cpp)
endif()
nak_cxx(nak_notifications)

# Stages an app's manifest with the kit's Java sources. The manifest must declare
# dev.nativeappkit.kit.NotificationReceiver.
function(nak_android_package target manifest)
    set(package_dir "${CMAKE_CURRENT_BINARY_DIR}/${target}-package")
    file(REMOVE_RECURSE "${package_dir}")
    file(COPY "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/platform/android/java/"
        DESTINATION "${package_dir}/src")
    configure_file("${manifest}" "${package_dir}/AndroidManifest.xml" COPYONLY)
    set_target_properties(${target} PROPERTIES QT_ANDROID_PACKAGE_SOURCE_DIR "${package_dir}")
endfunction()

add_subdirectory(qml)

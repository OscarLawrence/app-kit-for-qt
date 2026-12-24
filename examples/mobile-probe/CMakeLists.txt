find_package(Qt6 6.8 REQUIRED COMPONENTS Concurrent)

qt_add_qml_module(probe_module
    STATIC
    URI NativeAppKit.Probe
    CLASS_NAME ProbePlugin
    IMPORTS NativeAppKit.Controls
    SOURCES probe.h probe.cpp
    QML_FILES Main.qml
)
target_link_libraries(probe_module
    PUBLIC nak_core nak_notifications
    PRIVATE Qt6::Concurrent Qt6::Quick Qt6::QuickControls2 nak_controls)
target_include_directories(probe_module PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
nak_cxx(probe_module)

qt_add_executable(probe main.cpp)
target_link_libraries(probe PRIVATE probe_moduleplugin probe_module nak_controlsplugin nak_controls Qt6::Quick)
target_compile_definitions(probe PRIVATE PROBE_VERSION="${PROJECT_VERSION}")
nak_cxx(probe)

if(ANDROID)
    set_target_properties(probe PROPERTIES
        QT_ANDROID_PACKAGE_NAME "dev.nativeappkit.Probe"
        QT_ANDROID_APP_NAME "Probe"
        QT_ANDROID_MIN_SDK_VERSION 28
        QT_ANDROID_TARGET_SDK_VERSION 36
        QT_ANDROID_COMPILE_SDK_VERSION 36
        QT_ANDROID_SDK_BUILD_TOOLS_REVISION "37.0.0"
        QT_ANDROID_VERSION_NAME "${PROJECT_VERSION}"
        QT_ANDROID_VERSION_CODE 1
    )
    nak_android_package(probe "${CMAKE_CURRENT_SOURCE_DIR}/android/AndroidManifest.xml")
    qt_add_android_permission(probe NAME android.permission.POST_NOTIFICATIONS)
elseif(IOS)
    set_target_properties(probe PROPERTIES
        OUTPUT_NAME "Probe"
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "Probe"
        MACOSX_BUNDLE_GUI_IDENTIFIER "dev.nativeappkit.Probe"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    )
else()
    target_link_libraries(probe PRIVATE nak_capture)
endif()

if(BUILD_TESTING)
    find_package(Qt6 6.8 REQUIRED COMPONENTS Test)
    qt_add_executable(probe_tests tests/probe_tests.cpp)
    target_link_libraries(probe_tests PRIVATE probe_moduleplugin probe_module nak_controlsplugin nak_controls Qt6::Quick Qt6::Test)
    nak_cxx(probe_tests)
    add_test(NAME probe COMMAND probe_tests)
    set_tests_properties(probe PROPERTIES
        TIMEOUT 30
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software;QT_QPA_PLATFORMTHEME="
    )
endif()

find_package(Qt6 6.8 QUIET OPTIONAL_COMPONENTS LinguistTools)
if(TARGET Qt6::lrelease)
    qt_add_translations(
        TARGETS probe
        SOURCE_TARGETS probe_module
        TS_FILES i18n/probe_de.ts i18n/probe_ar.ts
        NO_GENERATE_PLURALS_TS_FILE
        RESOURCE_PREFIX "/i18n"
    )
endif()

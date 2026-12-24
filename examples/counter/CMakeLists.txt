qt_add_qml_module(counter_module
    STATIC
    URI NativeAppKit.Counter
    CLASS_NAME CounterPlugin
    IMPORTS NativeAppKit.Controls
    SOURCES counter.h counter.cpp
    QML_FILES Main.qml
    RESOURCES counter.svg
)
target_link_libraries(counter_module PRIVATE Qt6::Quick Qt6::QuickControls2 nak_controls)
nak_cxx(counter_module)

if(ANDROID)
    qt_add_executable(counter mobile_main.cpp)
    set_target_properties(counter PROPERTIES
        QT_ANDROID_PACKAGE_NAME "dev.nativeappkit.Counter"
        QT_ANDROID_APP_NAME "Counter"
        QT_ANDROID_MIN_SDK_VERSION 28
        QT_ANDROID_TARGET_SDK_VERSION 36
        QT_ANDROID_COMPILE_SDK_VERSION 36
        QT_ANDROID_SDK_BUILD_TOOLS_REVISION "37.0.0"
        QT_ANDROID_VERSION_NAME "${PROJECT_VERSION}"
        QT_ANDROID_VERSION_CODE 1
    )
    target_link_libraries(counter PRIVATE Qt6::Qml Qt6::Svg)
    qt_import_plugins(counter INCLUDE Qt6::QSvgPlugin)
elseif(IOS)
    qt_add_executable(counter mobile_main.cpp)
    set(ios_assets "${CMAKE_CURRENT_SOURCE_DIR}/ios/Assets.xcassets")
    target_sources(counter PRIVATE "${ios_assets}")
    set_source_files_properties("${ios_assets}" PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    set_target_properties(counter PROPERTIES
        OUTPUT_NAME "Counter"
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "Counter"
        MACOSX_BUNDLE_GUI_IDENTIFIER "dev.nativeappkit.Counter"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
        XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon"
    )
    target_link_libraries(counter PRIVATE Qt6::Svg)
    qt_import_plugins(counter INCLUDE Qt6::QSvgPlugin)
else()
    qt_add_executable(counter main.cpp)
    target_link_libraries(counter PRIVATE nak_capture)
    install(TARGETS counter RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
    install(FILES "${PROJECT_SOURCE_DIR}/LICENSE"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/native-app-kit")
endif()
target_link_libraries(counter PRIVATE counter_moduleplugin nak_controlsplugin nak_controls Qt6::Quick)
target_compile_definitions(counter PRIVATE COUNTER_VERSION="${PROJECT_VERSION}")
nak_cxx(counter)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    install(FILES dev.nativeappkit.Counter.desktop
        DESTINATION "${CMAKE_INSTALL_DATADIR}/applications")
    install(FILES counter.svg
        DESTINATION "${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps"
        RENAME dev.nativeappkit.Counter.svg)
endif()

if(BUILD_TESTING)
    find_package(Qt6 6.8 REQUIRED COMPONENTS Test)

    add_executable(counter_state_tests tests/state_tests.cpp)
    target_include_directories(counter_state_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(counter_state_tests PRIVATE counter_module Qt6::Test)
    nak_cxx(counter_state_tests)
    add_test(NAME counter.state COMMAND counter_state_tests)

    qt_add_executable(counter_window_tests tests/window_tests.cpp)
    target_include_directories(counter_window_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(counter_window_tests PRIVATE counter_moduleplugin nak_controlsplugin nak_controls nak_capture Qt6::Test)
    nak_cxx(counter_window_tests)
    add_test(NAME counter.window COMMAND counter_window_tests)
    set_tests_properties(counter.window PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software;QT_QPA_PLATFORMTHEME="
    )
    set_tests_properties(counter.state counter.window PROPERTIES TIMEOUT 20)
endif()

find_package(Qt6 6.8 QUIET OPTIONAL_COMPONENTS LinguistTools)
if(TARGET Qt6::lrelease)
    set(catalog_targets counter)
    if(BUILD_TESTING)
        list(APPEND catalog_targets counter_window_tests)
        target_compile_definitions(counter_window_tests PRIVATE COUNTER_HAS_CATALOGS)
    endif()
    qt_add_translations(
        TARGETS ${catalog_targets}
        SOURCE_TARGETS counter_module
        TS_FILES i18n/counter_de.ts i18n/counter_ar.ts
        NO_GENERATE_PLURALS_TS_FILE
        RESOURCE_PREFIX "/i18n"
    )
else()
    message(STATUS "Qt LinguistTools unavailable: Counter builds with source strings")
endif()

cmake_minimum_required(VERSION 3.25)
project(NativeStarter VERSION 0.1.0 LANGUAGES CXX)

find_package(Qt6 6.8 REQUIRED COMPONENTS Concurrent Quick QuickControls2 QuickDialogs2 Svg)
qt_standard_project_setup(REQUIRES 6.8)
include(CTest)
include(GNUInstallDirs)

set(QT_QML_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/qml")
add_subdirectory(third_party/native-app-kit/kit)

set_source_files_properties(app/Main.qml PROPERTIES QT_RESOURCE_ALIAS Main.qml)
set_source_files_properties(app/QtPicker.qml PROPERTIES QT_RESOURCE_ALIAS QtPicker.qml)
set_source_files_properties(app/icon.svg PROPERTIES QT_RESOURCE_ALIAS icon.svg)

add_library(markdown_document STATIC
    app/MarkdownDocument.h app/MarkdownDocument.cpp
    app/DesktopFiles.h app/DesktopFiles.cpp
)
target_include_directories(markdown_document PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/app")
target_link_libraries(markdown_document PUBLIC Qt6::Core)
nak_cxx(markdown_document)

qt_add_qml_module(starter_module
    STATIC
    URI Markdown.App
    CLASS_NAME StarterPlugin
    OUTPUT_DIRECTORY "${QT_QML_OUTPUT_DIRECTORY}/Markdown/App"
    IMPORTS NativeAppKit.Controls
    SOURCES app/Backend.h app/Backend.cpp app/DocumentFiles.h app/DocumentFiles.cpp
        app/DraftKeeper.h app/DraftKeeper.cpp app/Picker.h app/Picker.cpp app/Preview.h app/Preview.cpp
    QML_FILES app/Main.qml app/QtPicker.qml
    RESOURCES app/icon.svg
)
target_include_directories(starter_module PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/app")
target_link_libraries(starter_module PRIVATE
    markdown_document Qt6::Concurrent Qt6::Quick Qt6::QuickControls2 Qt6::QuickDialogs2 nak_core nak_controls)
nak_cxx(starter_module)

if(ANDROID OR IOS)
    set(starter_main app/mobile_main.cpp)
else()
    set(starter_main app/main.cpp app/Cli.h app/Cli.cpp)
endif()
qt_add_executable(starter_app ${starter_main})
set_target_properties(starter_app PROPERTIES OUTPUT_NAME "markdown")
target_compile_definitions(starter_app PRIVATE STARTER_VERSION="${PROJECT_VERSION}")
target_link_libraries(starter_app PRIVATE
    markdown_document starter_moduleplugin nak_controlsplugin nak_controls Qt6::Quick Qt6::Svg)
if(NOT ANDROID AND NOT IOS)
    target_link_libraries(starter_app PRIVATE nak_capture)
endif()
nak_cxx(starter_app)

if(ANDROID)
    set_target_properties(starter_app PROPERTIES
        QT_ANDROID_PACKAGE_NAME "dev.nativeappkit.Markdown"
        QT_ANDROID_APP_NAME "Markdown"
        QT_ANDROID_MIN_SDK_VERSION 28
        QT_ANDROID_TARGET_SDK_VERSION 36
        QT_ANDROID_COMPILE_SDK_VERSION 36
        QT_ANDROID_SDK_BUILD_TOOLS_REVISION "37.0.0"
        QT_ANDROID_VERSION_NAME "${PROJECT_VERSION}"
        QT_ANDROID_VERSION_CODE 1
    )
elseif(IOS)
    set_target_properties(starter_app PROPERTIES
        OUTPUT_NAME "Markdown"
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "Markdown"
        MACOSX_BUNDLE_GUI_IDENTIFIER "dev.nativeappkit.Markdown"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    )
endif()

# Desktop install and packaging. Android packages through the apk and aab
# targets; iOS builds its bundle with Xcode.
if(NOT ANDROID AND NOT IOS)
    set(notices_dir "${CMAKE_INSTALL_DATADIR}/licenses/dev.nativeappkit.Markdown")
    if(APPLE)
        set_target_properties(starter_app PROPERTIES
            MACOSX_BUNDLE TRUE
            MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/packaging/macos/Info.plist"
            MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
            MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}")
        set_source_files_properties(packaging/macos/icon.icns PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
        target_sources(starter_app PRIVATE packaging/macos/icon.icns)
        set(notices_dir "$<TARGET_BUNDLE_DIR_NAME:starter_app>/Contents/Resources/licenses")
    elseif(WIN32)
        enable_language(RC)
        configure_file(packaging/windows/app.rc "${CMAKE_CURRENT_BINARY_DIR}/app.rc" @ONLY)
        target_sources(starter_app PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/app.rc")
        target_include_directories(starter_app PRIVATE packaging/windows)
        # Keep the native GUI subsystem; package checks use process status and files.
        set_target_properties(starter_app PROPERTIES WIN32_EXECUTABLE TRUE)
    endif()

    install(TARGETS starter_app BUNDLE DESTINATION . RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        install(FILES app.desktop DESTINATION "${CMAKE_INSTALL_DATADIR}/applications" RENAME dev.nativeappkit.Markdown.desktop)
        install(FILES app/icon.svg DESTINATION "${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps"
            RENAME dev.nativeappkit.Markdown.svg)
    endif()
    configure_file(licensing/build-info.json.in "${CMAKE_CURRENT_BINARY_DIR}/build-info.json" @ONLY)
    install(FILES LICENSE THIRD_PARTY.md DESTINATION "${notices_dir}")
    install(FILES licensing/licensing.json licensing/QT-NOTICE.md licensing/LGPL-3.0-only.txt
        licensing/GPL-3.0-only.txt "${CMAKE_CURRENT_BINARY_DIR}/build-info.json" DESTINATION "${notices_dir}")
    if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/licensing/qt-third-party")
        install(DIRECTORY licensing/qt-third-party DESTINATION "${notices_dir}")
    endif()
    install(FILES third_party/native-app-kit/LICENSE DESTINATION "${notices_dir}" RENAME NativeAppKit-LICENSE)
    install(FILES third_party/native-app-kit/manifest.json DESTINATION "${notices_dir}" RENAME NativeAppKit-manifest.json)

    if(APPLE OR WIN32)
        if(MSVC)
            # Ship the toolset's app-local redistributable DLLs, not a second installer.
            set(CMAKE_INSTALL_SYSTEM_RUNTIME_DESTINATION "${CMAKE_INSTALL_BINDIR}")
            include(InstallRequiredSystemLibraries)
        endif()
        qt_generate_deploy_qml_app_script(TARGET starter_app OUTPUT_SCRIPT deploy_script NO_COMPILER_RUNTIME)
        install(SCRIPT "${deploy_script}")
        set(CPACK_PACKAGE_NAME "markdown")
        set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
        if(APPLE)
            set(CPACK_GENERATOR DragNDrop)
            set(CPACK_SYSTEM_NAME "macOS-${CMAKE_SYSTEM_PROCESSOR}")
        else()
            set(CPACK_GENERATOR ZIP)
            set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY OFF)
        endif()
        include(CPack)
    endif()
endif()

if(BUILD_TESTING)
    find_package(Qt6 6.8 REQUIRED COMPONENTS Test)
    add_executable(starter_state_tests tests/state_tests.cpp)
    target_link_libraries(starter_state_tests PRIVATE markdown_document Qt6::Test)
    add_dependencies(starter_state_tests starter_app)
    nak_cxx(starter_state_tests)
    add_test(NAME markdown.state COMMAND starter_state_tests)
    set_tests_properties(markdown.state PROPERTIES ENVIRONMENT "MARKDOWN_TEST_BINARY=$<TARGET_FILE:starter_app>")

    qt_add_executable(starter_window_tests tests/window_tests.cpp)
    target_link_libraries(starter_window_tests PRIVATE
        starter_module starter_moduleplugin markdown_document nak_controlsplugin nak_controls Qt6::Quick Qt6::Test)
    nak_cxx(starter_window_tests)
    add_test(NAME markdown.window COMMAND starter_window_tests)
    set(window_test_env "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software;QT_QPA_PLATFORMTHEME=")
    if(WIN32)
        # The Windows offscreen plugin uses FreeType and needs a system font directory.
        set(windows_fonts "$ENV{WINDIR}/Fonts")
        if(NOT EXISTS "${windows_fonts}")
            set(windows_fonts "C:/Windows/Fonts")
        endif()
        file(TO_CMAKE_PATH "${windows_fonts}" windows_fonts)
        list(APPEND window_test_env "QT_QPA_FONTDIR=${windows_fonts}")
    endif()
    set_tests_properties(markdown.window PROPERTIES ENVIRONMENT "${window_test_env}")
    set_tests_properties(markdown.state markdown.window PROPERTIES TIMEOUT 30)
endif()

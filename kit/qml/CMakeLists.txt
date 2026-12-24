qt_add_qml_module(nak_controls
    STATIC
    URI NativeAppKit.Controls
    CLASS_NAME NakControlsPlugin
    OUTPUT_DIRECTORY "${QT_QML_OUTPUT_DIRECTORY}/NativeAppKit/Controls"
    SOURCES theme.h theme.cpp ui_language.h ui_language.cpp mobile_appearance.h mobile_appearance.cpp
    QML_FILES ThemedWindow.qml AdaptivePage.qml AdaptivePanes.qml
)
target_include_directories(nak_controls PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(nak_controls PUBLIC nak_platform PRIVATE Qt6::Quick Qt6::QuickControls2)
nak_cxx(nak_controls)

if(NOT ANDROID AND NOT IOS)
    add_library(nak_capture STATIC capture.cpp capture.h)
    target_include_directories(nak_capture PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(nak_capture PUBLIC Qt6::Quick PRIVATE nak_core)
    nak_cxx(nak_capture)
endif()

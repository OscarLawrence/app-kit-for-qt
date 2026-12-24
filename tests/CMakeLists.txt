find_package(Qt6 6.8 REQUIRED COMPONENTS Test)

qt_add_executable(nak_toolkit_tests toolkit_tests.cpp)
target_link_libraries(nak_toolkit_tests PRIVATE nak_controls Qt6::Test)
nak_cxx(nak_toolkit_tests)
add_test(NAME kit.toolkit COMMAND nak_toolkit_tests)
set_tests_properties(kit.toolkit PROPERTIES TIMEOUT 20)

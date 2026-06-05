set(TEST_SOURCES 
    test_class.cpp
    test_iterator.cpp
    test_move.cpp
    test_xml.cpp
    test_print.cpp
)

add_executable(pacman_tests ${TEST_SOURCES})

target_compile_options(pacman_tests PRIVATE
    -Wall
    -Wextra
    -fsanitize=address
)

target_link_options(pacman_tests PRIVATE
    -fsanitize=address
)

target_link_libraries(pacman_tests
    PRIVATE
    GTest::gtest_main
    pacman_lib
)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${TEST_SOURCES})

include(GoogleTest)
gtest_discover_tests(pacman_tests)

target_compile_definitions(pacman_tests PRIVATE
    TEST_DIR="${CMAKE_CURRENT_SOURCE_DIR}/"
)
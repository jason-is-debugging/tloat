# core/tests/CMakeLists.txt — tests for the core ABI and its internal helpers.

file(GLOB_RECURSE TLOAT_CORE_TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cc"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cxx"
)

if(NOT TLOAT_CORE_TEST_SOURCES)
    message(FATAL_ERROR "No core test sources found under ${CMAKE_CURRENT_SOURCE_DIR}")
endif()

add_executable(tloat_core_tests ${TLOAT_CORE_TEST_SOURCES})

tloat_configure_test_target(tloat_core_tests)

target_link_libraries(tloat_core_tests
        PRIVATE
        tloat_core
        GTest::gtest_main
        GTest::gtest
)

target_include_directories(tloat_core_tests
        PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../src"
)

add_test(NAME tloat_core_tests COMMAND tloat_core_tests)

if(WIN32)
    set_tests_properties(tloat_core_tests PROPERTIES
            ENVIRONMENT_MODIFICATION
            "PATH=path_list_prepend:$<TARGET_FILE_DIR:tloat_core>"
    )
endif()

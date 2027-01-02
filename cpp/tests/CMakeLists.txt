# cpp/tests/CMakeLists.txt — tests for the C++ frontend.

file(GLOB_RECURSE TLOAT_CPP_TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cc"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cxx"
)

if(NOT TLOAT_CPP_TEST_SOURCES)
    message(FATAL_ERROR "No C++ frontend test sources found under ${CMAKE_CURRENT_SOURCE_DIR}")
endif()

add_executable(tloat_cpp_tests ${TLOAT_CPP_TEST_SOURCES})

tloat_configure_test_target(tloat_cpp_tests)

target_link_libraries(tloat_cpp_tests
        PRIVATE
        tloat_cpp_frontend
        GTest::gtest_main
        GTest::gtest
)

add_test(NAME tloat_cpp_tests COMMAND tloat_cpp_tests)

if(WIN32)
    set_tests_properties(tloat_cpp_tests PROPERTIES
            ENVIRONMENT_MODIFICATION
            "PATH=path_list_prepend:$<TARGET_FILE_DIR:tloat_core>;PATH=path_list_prepend:$<TARGET_FILE_DIR:tloat_cpp_frontend>"
    )
endif()

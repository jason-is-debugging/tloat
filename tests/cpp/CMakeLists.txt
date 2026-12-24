#  Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
#
#  Licensed under the Apache License, Version 2.0 (the "License");
#  you may not use this file except in compliance with the License.
#  You may obtain a copy of the License at
#
#       https://www.apache.org/licenses/LICENSE-2.0
#
#  Unless required by applicable law or agreed to in writing, software
#  distributed under the License is distributed on an "AS IS" BASIS,
#  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
#  See the License for the specific language governing permissions and
#  limitations under the License.
#
#  Contributors:
#  Jason Shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
#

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

target_include_directories(tloat_cpp_tests
        PRIVATE
        "${CMAKE_SOURCE_DIR}/include/cpp"
)

target_link_libraries(tloat_cpp_tests
        PRIVATE
        tloat_core
)

if(TARGET tloat_cpp)
    target_link_libraries(tloat_cpp_tests PRIVATE tloat_cpp)
endif()

add_test(NAME tloat_cpp_tests COMMAND tloat_cpp_tests)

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

file(GLOB_RECURSE TLOAT_CORE_TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cc"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cxx"
)

if(NOT TLOAT_CORE_TEST_SOURCES)
    message(FATAL_ERROR "No core test sources found under ${CMAKE_CURRENT_SOURCE_DIR}")
endif()

add_executable(tloat_core_tests ${TLOAT_CORE_TEST_SOURCES}
        ../../src/core/tensor_shape_abi.cpp
        ../../src/core/internal/include/tensor_shape_impl.h
        ../../include/cpp/core_bridge/tensor_handler.h
)

tloat_configure_test_target(tloat_core_tests)

target_include_directories(tloat_core_tests
        PRIVATE
        "${CMAKE_SOURCE_DIR}/src/core"
)

target_link_libraries(tloat_core_tests
        PRIVATE
        tloat_core
)

add_test(NAME tloat_core_tests COMMAND tloat_core_tests)

if(WIN32)
    set_tests_properties(tloat_core_tests PROPERTIES
            ENVIRONMENT_MODIFICATION
            "PATH=path_list_prepend:$<TARGET_FILE_DIR:tloat_core>"
    )
endif()

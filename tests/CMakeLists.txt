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

find_package(GTest CONFIG REQUIRED)

function(tloat_configure_test_target TARGET_NAME)
    set_target_properties(${TARGET_NAME} PROPERTIES
            CXX_STANDARD 20
            CXX_STANDARD_REQUIRED ON
            CXX_EXTENSIONS OFF
    )

    if(MSVC)
        target_compile_options(${TARGET_NAME} PRIVATE /W4)
    else()
        target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    target_link_libraries(${TARGET_NAME}
            PRIVATE
            GTest::gtest_main
    )

endfunction()

add_subdirectory(core)

if(TLOAT_BUILD_CPP_FRONTEND)
    add_subdirectory(cpp)
endif()

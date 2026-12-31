// Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//
// Contributors:
// Jason Shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//

#pragma once

#include <cstring>
#include <stdexcept>

namespace tloat::core {

class States {

public:
    static constexpr int32_t ReturnMessageBufferSize = 1024;

    static const char* get_message() {
        return return_message_buf_;
    }

    static void set_message(const char* message) {
        const int32_t size = get_str_size(message);
        if (size >= ReturnMessageBufferSize) {
            throw std::length_error("the return messag is too int64_t");
        }
        memcpy(return_message_buf_, message, size);
        return_message_buf_[size] = '\0';
    }

private:
    inline static char return_message_buf_[ReturnMessageBufferSize] = {'\0'};

    static int32_t get_str_size(const char* message) {
        int32_t size = 0;
        for (int32_t i = 0; i < ReturnMessageBufferSize; i++) {
            if (message[i] != '\0') {
                ++size;
            }
        }
        return size;
    }
};

}
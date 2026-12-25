// Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      https://www.apache.org/licenses/LICENSE-2.0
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
//

#pragma once

#include <stdexcept>

#include "core/abi_spec.h"

namespace tloat {

// Exception thrown by the C++ frontend when a core ABI call fails.
// `code()` is the raw Tloat_ReturnCodeT and `what()` also includes the
// diagnostic message published by core via get_message().
class Error : public std::runtime_error {
public:
    Error(Tloat_ReturnCodeT code, const char* context);

    [[nodiscard]] Tloat_ReturnCodeT code() const noexcept;

private:
    Tloat_ReturnCodeT code_;
};

namespace core_bridge {

[[noreturn]] void throw_abi_error(Tloat_ReturnCodeT code, const char* context);

inline void check_abi(const Tloat_ReturnCodeT code, const char* context) {
    if (code != Tloat_Success) {
        throw_abi_error(code, context);
    }
}

} // namespace core_bridge
} // namespace tloat

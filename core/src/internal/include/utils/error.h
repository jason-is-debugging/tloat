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

#pragma once

#include <limits>

#include "internal/include/states.h"

// Shared helpers for the ABI implementation files.
//
// They live in a C++ namespace (NOT inside an `extern "C"` block and NOT in an
// anonymous namespace inside one): a function in an anonymous namespace that
// is nested in `extern "C"` still has C language linkage, so two translation
// units defining the same helper name would collide at link time.
namespace tloat::core::utils {

// Store a message retrievable through get_message().
inline void set_error(const char* message) {
    States::set_message(message);
}

// Whether a 64-bit value can be narrowed to int32_t without loss.
inline bool fits_in_int(const std::int64_t value) {
    return value >= std::numeric_limits<int32_t>::min() &&
           value <= std::numeric_limits<int32_t>::max();
}

} // namespace tloat::core::utils

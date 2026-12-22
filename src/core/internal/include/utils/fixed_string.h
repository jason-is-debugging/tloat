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
#include <string_view>
#include <algorithm>
#include <cstddef>
#include <ostream>

namespace tloat::core::utils {

template <std::size_t N>
struct fixed_string {
    char data[N]{};

    // ReSharper disable once CppNonExplicitConvertingConstructor
    constexpr fixed_string(const char (&str)[N]) noexcept {
        std::copy_n(str, N, data);
    }

    // ReSharper disable once CppNonExplicitConversionOperator
    constexpr operator std::string_view() const noexcept {
        return {data, N - 1};
    }
};


template <std::size_t N>
std::ostream& operator<<(std::ostream& os, const fixed_string<N>& s) {
    return os.write(s.data, static_cast<std::streamsize>(N - 1));
}
}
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

#include <cstddef>
#include <new>

#include "tloat/core/device_abi.h"
#include "internal/include/device_impl.h"

namespace tloat::core::memory {

class Allocator {
public:
    Allocator() noexcept = default;

    explicit Allocator(Tloat_Device device) noexcept : device_(device) {
    }

    // ReSharper disable once CppMemberFunctionMayBeConst
    void* allocate(const std::size_t bytes,
                   std::size_t alignment = alignof(std::max_align_t)) {
        (void) device_;
        return ::operator new(bytes, static_cast<std::align_val_t>(alignment));
    }

    // ReSharper disable once CppMemberFunctionMayBeConst
    void deallocate(void* ptr,
                    std::size_t alignment = alignof(std::max_align_t))
        noexcept {
        (void) device_;
        ::operator delete(ptr, static_cast<std::align_val_t>(alignment));
    }

    [[nodiscard]] Tloat_Device device() const noexcept {
        return device_;
    }

private:
    Tloat_Device device_{};
};

} // namespace tloat::core::memory
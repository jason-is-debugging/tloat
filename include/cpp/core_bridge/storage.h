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

#include <span>

#include "cpp/core_bridge/device.h"
#include "core/storage_abi.h"

namespace tloat::core_bridge {
class Storage {
public:
    static constexpr std::int64_t Default_Alignment = 64;

    Storage(Device device, std::size_t nbytes, std::int64_t alignment);

    [[nodiscard]] std::span<char> get() const;

    [[nodiscard]] std::size_t get_nbytes() const;

    [[nodiscard]] Tloat_Storage* get_abi_handler_pointer() const;

private:
    Tloat_Storage* storage_ptr_;
};
}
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

#include "internal/include/storage_impl.h"

#include <cstring>

#include "internal/include/memory/memory_manager.h"

namespace tloat::core {

Tloat_Storage_ tloat_storage_allocate(const std::int64_t sz,
                                             const Tloat_Device dev,
                                             const std::int64_t alignment) {
    const std::int64_t effective_alignment = alignment == 0
        ? static_cast<std::int64_t>(alignof(std::max_align_t))
        : alignment;

    void* ptr = memory::MemoryManager::allocate(dev,
                                                static_cast<std::size_t>(sz),
                                                static_cast<std::size_t>(
                                                    effective_alignment));
    auto* block = new Tloat_Storage_Block{};
    block->pointer = static_cast<char*>(ptr);
    block->size = sz;
    block->alignment = effective_alignment;
    block->device = dev;
    return {block, false};
}

Tloat_Storage_ tloat_storage_make_view(const Tloat_Storage_& src) {
    return {src.block, true};
}

bool tloat_storage_copy(const Tloat_Storage_& src, const Tloat_Storage_& dst) {
    if (src.block == nullptr || dst.block == nullptr) {
        return false;
    }
    if (src.size() > dst.size()) {
        return false;
    }
    if (src.data() == dst.data()) {
        return true;
    }
    std::memcpy(dst.data(), src.data(), static_cast<std::size_t>(src.size()));
    return true;
}

} // namespace tloat::core
Tloat_Storage_* create_tloat_storage_view_ptr(const Tloat_Storage_& storage) {
    return new Tloat_Storage_{storage.block, true};
}
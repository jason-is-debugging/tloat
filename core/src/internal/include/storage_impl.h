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

#include <atomic>
#include <cstdint>
#include <utility>

#include "tloat/core/device_abi.h"
#include "internal/include/device_impl.h"
#include "internal/include/memory/memory_manager.h"
#include "utils/helper_macros.h"

#ifdef __cplusplus
extern "C" {
#endif
// Tloat_Storage_Block owns the underlying allocation and ALL shared state
// (data pointer, byte size, alignment, device). Both owning storages and
// views reference a block; views only differ by not holding a reference count.
struct Tloat_Storage_Block {
    char* pointer = nullptr;
    std::int64_t size = 0;
    std::int64_t alignment = 0;
    Tloat_Device device{};
    std::atomic<int32_t> ref_count{1};
};

// Tloat_Storage_ is a handle to a block.
// - owning handle: owns one reference on block->ref_count
// - view handle:   borrows block state without changing ref_count
// Both handle types expose the same read/write/copy semantics; only lifetime
// management differs.
struct Tloat_Storage_ {
    Tloat_Storage_Block* block = nullptr;
    bool is_view = false;

    Tloat_Storage_() = default;

    Tloat_Storage_(Tloat_Storage_Block* block, bool is_view)
        : block(block), is_view(is_view) {
    }

    Tloat_Storage_(const Tloat_Storage_& other)
        : block(other.block), is_view(other.is_view) {
        add_ref();
    }

    Tloat_Storage_(Tloat_Storage_&& other) noexcept
        : block(other.block), is_view(other.is_view) {
        other.block = nullptr;
        other.is_view = false;
    }

    Tloat_Storage_& operator=(const Tloat_Storage_& other) {
        if (this == &other) {
            return *this;
        }
        Tloat_Storage_ tmp(other);
        swap(tmp);
        return *this;
    }

    Tloat_Storage_& operator=(Tloat_Storage_&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        Tloat_Storage_ tmp(std::move(other));
        swap(tmp);
        return *this;
    }

    ~Tloat_Storage_() {
        release();
    }

    void swap(Tloat_Storage_& other) noexcept {
        std::swap(block, other.block);
        std::swap(is_view, other.is_view);
    }

    void reset() noexcept {
        Tloat_Storage_ empty;
        swap(empty);
    }

    [[nodiscard]] char* data() const noexcept {
        return block != nullptr ? block->pointer : nullptr;
    }

    [[nodiscard]] std::int64_t size() const noexcept {
        return block != nullptr ? block->size : 0;
    }

    [[nodiscard]] std::int64_t alignment() const noexcept {
        return block != nullptr ? block->alignment : 0;
    }

    [[nodiscard]] Tloat_Device device() const noexcept {
        return block != nullptr ? block->device : Tloat_Device{};
    }

private:
    void add_ref() const noexcept {
        if (!is_view && block != nullptr) {
            block->ref_count.fetch_add(1, std::memory_order_relaxed);
        }
    }

    void release() const noexcept {
        if (!is_view && block != nullptr &&
            block->ref_count.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            tloat::core::memory::MemoryManager::deallocate(
                block->device,
                block->pointer,
                static_cast<std::size_t>(block->alignment));
            delete block;
        }
    }
};

TloatM_Core_Internal_Export Tloat_Storage_* create_tloat_storage_view_ptr(
    const Tloat_Storage_& storage);

#ifdef __cplusplus
}
#endif

namespace tloat::core {

// Allocate a new owning storage
TloatM_Core_Internal_Export Tloat_Storage_ tloat_storage_allocate(
    std::int64_t sz,
    Tloat_Device dev,
    std::int64_t alignment);

// Create a view storage without ref-count impact
TloatM_Core_Internal_Export Tloat_Storage_ tloat_storage_make_view(
    const Tloat_Storage_& src);

// Copy data between storages
TloatM_Core_Internal_Export bool tloat_storage_copy(const Tloat_Storage_& src,
                                                    const Tloat_Storage_& dst);

} // namespace tloat::core
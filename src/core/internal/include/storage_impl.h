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

#include "device_impl.h"
#include "core/device_abi.h"

#ifdef __cplusplus
extern "C" {
#endif

// Tloat_Storage_Block: the underlying memory block with shared reference count.
struct Tloat_Storage_Block {
    char* pointer = nullptr;
    size_t size = 0;
    Tloat_Device device = {};
    std::atomic<int32_t> ref_count{1};
};

// Tloat_Storage_: storage handle, two modes:
// 1. owning: points to a Tloat_Storage_Block, manages ref-count
// 2. view: raw pointer view, does NOT affect ref-count, no ownership
struct Tloat_Storage_ {
    union {
        Tloat_Storage_Block* block;
        char* view_ptr;
    };

    size_t size;
    Tloat_Device device;
    bool is_view;

    // Default constructor: empty handle
    Tloat_Storage_()
        : block(nullptr), size(0), device{}, is_view(false) {
    }

    // Copy constructor: increase ref if owning, just copy pointer if view
    Tloat_Storage_(const Tloat_Storage_& other)
        : size(other.size), device(other.device), is_view(other.is_view) {
        if (is_view) {
            view_ptr = other.view_ptr;
        } else {
            block = other.block;
            if (block != nullptr) {
                block->ref_count.fetch_add(1, std::memory_order_relaxed);
            }
        }
    }

    // Move constructor: transfer ownership, source becomes empty
    Tloat_Storage_(Tloat_Storage_&& other) noexcept
        : size(other.size), device(other.device), is_view(other.is_view) {
        if (is_view) {
            view_ptr = other.view_ptr;
        } else {
            block = other.block;
        }
        other.block = nullptr;
        other.size = 0;
        other.is_view = false;
    }

    // Copy assignment: basic lifecycle behavior inside struct
    Tloat_Storage_& operator=(const Tloat_Storage_& other) {
        if (this == &other)
            return *this;
        Tloat_Storage_ tmp(other);
        *this = std::move(tmp);
        return *this;
    }

    // Move assignment: swap state, basic lifecycle
    Tloat_Storage_& operator=(Tloat_Storage_&& other) noexcept {
        if (this == &other)
            return *this;
        std::swap(block, other.block);
        std::swap(size, other.size);
        std::swap(device, other.device);
        std::swap(is_view, other.is_view);
        return *this;
    }

    // Destructor: basic release logic inside (BIOS / lifecycle)
    ~Tloat_Storage_() {
        // view has no ownership, skip ref counting
        if (is_view || block == nullptr) {
            return;
        }
        if (auto* blk = block;
            blk->ref_count.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            delete blk;
        }
    }
};

// ========== External business functions (outside struct) ==========
// All complex business logic like allocation, extend, copy are placed here.

// Allocate a new owning storage
Tloat_Storage_ tloat_storage_allocate(size_t sz, Tloat_Device dev);

// Create a view storage without ref-count impact
Tloat_Storage_ tloat_storage_make_view(char* ptr, size_t sz, Tloat_Device dev);

// Extend storage: business logic, external function
bool tloat_storage_extend(Tloat_Storage_& owning_storage, size_t new_size);

// Copy data between storages
bool tloat_storage_copy(const Tloat_Storage_& src, Tloat_Storage_& dst);

#ifdef __cplusplus
}
#endif
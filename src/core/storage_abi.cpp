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

#include "core/storage_abi.h"

#include <cstring>

#include "internal/include/memory/memory_manager.h"
#include "internal/include/states.h"
#include "internal/include/storage_impl.h"

#ifdef __cplusplus
extern "C" {
#endif

namespace {

void set_error(const char* message) {
    tloat::core::States::set_message(message);
}

const Tloat_Storage_Block* block_of(const Tloat_Storage* storage) {
    return storage != nullptr ? storage->block : nullptr;
}

}  // namespace

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_storage(
    Tloat_Storage** storage,
    const uint64_t nbytes,
    const uint64_t alignment,
    const Tloat_Device* device) {
    if (storage == nullptr) {
        set_error("the output storage of creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (device == nullptr) {
        set_error("the input device of storage creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (alignment == 0 || (alignment & (alignment - 1)) != 0) {
        set_error("the alignment of storage creation must be a power of two");
        return Tloat_Error_InputInvalid;
    }

    try {
        *storage = new Tloat_Storage(tloat::core::tloat_storage_allocate(
            static_cast<std::size_t>(nbytes), *device, alignment));
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate storage memory");
        return Tloat_Error_AllocationFailed;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_destroy_storage(
    const Tloat_Storage* storage) {
    delete storage;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_data(
    const Tloat_Storage* storage,
    void** out_ptr) {
    if (storage == nullptr || out_ptr == nullptr) {
        set_error("null storage or null output pointer while getting data");
        return Tloat_Error_Nullptr;
    }
    const auto* block = block_of(storage);
    if (block == nullptr) {
        set_error("the storage has no underlying block");
        return Tloat_Error_Internal;
    }
    *out_ptr = block->pointer;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_byte_size(
    const Tloat_Storage* storage,
    uint64_t* out_size) {
    if (storage == nullptr || out_size == nullptr) {
        set_error("null storage or null output pointer while getting byte size");
        return Tloat_Error_Nullptr;
    }
    const auto* block = block_of(storage);
    if (block == nullptr) {
        set_error("the storage has no underlying block");
        return Tloat_Error_Internal;
    }
    *out_size = static_cast<uint64_t>(block->size);
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_device(
    const Tloat_Storage* storage,
    Tloat_Device* out_device) {
    if (storage == nullptr || out_device == nullptr) {
        set_error("null storage or null output pointer while getting device");
        return Tloat_Error_Nullptr;
    }
    const auto* block = block_of(storage);
    if (block == nullptr) {
        set_error("the storage has no underlying block");
        return Tloat_Error_Internal;
    }
    *out_device = block->device;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_copy_to(
    const Tloat_Storage* dst,
    const Tloat_Storage* src) {
    if (dst == nullptr || src == nullptr) {
        set_error("null storage while copying storage data");
        return Tloat_Error_Nullptr;
    }
    const auto* dst_block = block_of(dst);
    const auto* src_block = block_of(src);
    if (dst_block == nullptr || src_block == nullptr) {
        set_error("the storage has no underlying block");
        return Tloat_Error_Internal;
    }
    if (src_block->size > dst_block->size) {
        set_error("the destination storage is smaller than the source storage");
        return Tloat_Error_OutOfBound;
    }
    if (src_block->pointer != dst_block->pointer) {
        std::memcpy(dst_block->pointer, src_block->pointer, src_block->size);
    }
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_create_view(
    Tloat_Storage* dst,
    const Tloat_Storage* src) {
    if (dst == nullptr || src == nullptr) {
        set_error("null storage while creating storage view");
        return Tloat_Error_Nullptr;
    }
    if (src->block == nullptr) {
        set_error("the source storage has no underlying block");
        return Tloat_Error_Internal;
    }
    *dst = Tloat_Storage(src->block, true);
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_copy_from_host(
    Tloat_Storage* dst,
    const void* host_ptr,
    const uint64_t nbytes) {
    if (dst == nullptr || host_ptr == nullptr) {
        set_error("null storage or null host pointer while copying from host");
        return Tloat_Error_Nullptr;
    }
    const auto* block = block_of(dst);
    if (block == nullptr) {
        set_error("the storage has no underlying block");
        return Tloat_Error_Internal;
    }
    if (nbytes > block->size) {
        set_error("the host copy size exceeds the storage byte size");
        return Tloat_Error_OutOfBound;
    }
    if (nbytes > 0) {
        std::memcpy(block->pointer, host_ptr, static_cast<std::size_t>(nbytes));
    }
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_copy_to_host(
    const Tloat_Storage* src,
    void* host_ptr,
    const uint64_t nbytes) {
    if (src == nullptr || host_ptr == nullptr) {
        set_error("null storage or null host pointer while copying to host");
        return Tloat_Error_Nullptr;
    }
    const auto* block = block_of(src);
    if (block == nullptr) {
        set_error("the storage has no underlying block");
        return Tloat_Error_Internal;
    }
    if (nbytes > block->size) {
        set_error("the host copy size exceeds the storage byte size");
        return Tloat_Error_OutOfBound;
    }
    if (nbytes > 0) {
        std::memcpy(host_ptr, block->pointer, static_cast<std::size_t>(nbytes));
    }
    return Tloat_Success;
}

#ifdef __cplusplus
}
#endif

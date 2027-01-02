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

#include "tloat/core/storage_abi.h"

#include <cstring>

#include "internal/include/memory/memory_manager.h"
#include "internal/include/states.h"
#include "internal/include/storage_impl.h"
#include "internal/include/utils/error.h"

namespace {

using tloat::core::utils::set_error;

const Tloat_Storage_Block* block_of(const Tloat_Storage* storage) {
    return storage != nullptr ? storage->block : nullptr;
}

// Validate offset + nbytes against block size without signed overflow.
Tloat_ReturnCodeT check_range(const Tloat_Storage_Block* block,
                              const std::int64_t offset,
                              const std::int64_t nbytes) {
    if (block == nullptr) {
        set_error("the storage has no underlying block");
        return Tloat_Error_Internal;
    }
    if (offset < 0 || nbytes < 0) {
        set_error("the copy offset or size must not be negative");
        return Tloat_Error_InputInvalid;
    }
    if (offset > block->size || nbytes > block->size - offset) {
        set_error("the copy range exceeds the storage byte size");
        return Tloat_Error_OutOfBound;
    }
    return Tloat_Success;
}

} // namespace

#ifdef __cplusplus
extern "C" {
#endif

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_create(
    Tloat_Storage** storage,
    const std::int64_t nbytes,
    const std::int64_t alignment,
    const Tloat_Device* device) {
    if (storage == nullptr) {
        set_error("the output storage of creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (device == nullptr) {
        set_error("the input device of storage creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (nbytes < 0) {
        set_error("the byte size of storage creation must not be negative");
        return Tloat_Error_InputInvalid;
    }
    if (alignment <= 0 || (alignment & (alignment - 1)) != 0) {
        set_error("the alignment of storage creation must be a power of two");
        return Tloat_Error_InputInvalid;
    }

    try {
        *storage = new Tloat_Storage(tloat::core::tloat_storage_allocate(
            nbytes,
            *device,
            alignment));
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate storage memory");
        return Tloat_Error_AllocationFailed;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_destroy(
    const Tloat_Storage* storage) {
    delete storage;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_get_data(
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

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_get_byte_size(
    const Tloat_Storage* storage,
    std::int64_t* out_size) {
    if (storage == nullptr || out_size == nullptr) {
        set_error(
            "null storage or null output pointer while getting byte size");
        return Tloat_Error_Nullptr;
    }
    const auto* block = block_of(storage);
    if (block == nullptr) {
        set_error("the storage has no underlying block");
        return Tloat_Error_Internal;
    }
    *out_size = block->size;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_get_device(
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

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_copy_to(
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

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_create_view(
    Tloat_Storage** dst,
    const Tloat_Storage* src) {
    if (dst == nullptr || src == nullptr) {
        set_error("null storage while creating storage view");
        return Tloat_Error_Nullptr;
    }
    if (src->block == nullptr) {
        set_error("the source storage has no underlying block");
        return Tloat_Error_Internal;
    }
    try {
        *dst = create_tloat_storage_view_ptr(*src);
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate storage view");
        return Tloat_Error_AllocationFailed;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_copy_from_host(
    const Tloat_Storage* dst,
    const void* host_ptr,
    const std::int64_t nbytes) {
    return t_abi_storage_copy_from_host_at(dst, host_ptr, 0, nbytes);
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_copy_from_host_at(
    const Tloat_Storage* dst,
    const void* host_ptr,
    const std::int64_t dst_offset,
    const std::int64_t nbytes) {
    if (dst == nullptr || host_ptr == nullptr) {
        set_error("null storage or null host pointer while copying from host");
        return Tloat_Error_Nullptr;
    }
    const auto* block = block_of(dst);
    if (const auto code = check_range(block, dst_offset, nbytes);
        code != Tloat_Success) {
        return code;
    }
    if (nbytes > 0) {
        std::memcpy(block->pointer + dst_offset,
                    host_ptr,
                    static_cast<std::size_t>(nbytes));
    }
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_copy_to_host(
    const Tloat_Storage* src,
    void* host_ptr,
    const std::int64_t nbytes) {
    return t_abi_storage_copy_to_host_at(src, host_ptr, 0, nbytes);
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_storage_copy_to_host_at(
    const Tloat_Storage* src,
    void* host_ptr,
    const std::int64_t src_offset,
    const std::int64_t nbytes) {
    if (src == nullptr || host_ptr == nullptr) {
        set_error("null storage or null host pointer while copying to host");
        return Tloat_Error_Nullptr;
    }
    const auto* block = block_of(src);
    if (const auto code = check_range(block, src_offset, nbytes);
        code != Tloat_Success) {
        return code;
    }
    if (nbytes > 0) {
        std::memcpy(host_ptr,
                    block->pointer + src_offset,
                    static_cast<std::size_t>(nbytes));
    }
    return Tloat_Success;
}

#ifdef __cplusplus
}
#endif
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

#include <stdint.h>

#include "tloat/core/abi_spec.h"
#include "tloat/core/device_abi.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Opaque storage handle referencing a shared allocation block.
 * @ingroup tloat_core_abi
 * @details An owning handle holds a reference on the block; a view handle
 * aliases the block without a reference count. Destroy either kind with
 * t_abi_storage_destroy.
 * @see t_abi_storage_create, t_abi_storage_create_view,
 * t_abi_storage_destroy
 */
typedef struct Tloat_Storage_ Tloat_Storage;


/**
 * @brief Allocate a new storage block on the given device.
 * @ingroup tloat_core_abi
 * @param[out] storage (out-retained-caller-owned) New owning storage handle;
 * release with t_abi_storage_destroy.
 * @param[in] nbytes Size of the allocation in bytes.
 * @param[in] alignment Allocation alignment; must be a power of two.
 * @param[in] device (in-borrowed) Target device for the allocation; its
 * value is copied into the storage block.
 * @pre Non-null `storage` and `device`; `nbytes >= 0`; `alignment` is a
 * nonzero power of two.
 * @post On success `*storage` owns one reference to the new block; on
 * failure `*storage` is not assigned.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid or @c Tloat_Error_AllocationFailed.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_create(
    Tloat_Storage** storage,
    int64_t nbytes,
    int64_t alignment,
    const Tloat_Device* device);

/**
 * @brief Release one storage handle.
 * @ingroup tloat_core_abi
 * @param[in,out] storage (in-out-mutable) Handle to release; `nullptr` is a
 * no-op. Do not use the handle after this call.
 * @post Owning handles drop their block reference and deallocate the block
 * when the last reference is released; view handles only drop the alias.
 * Any out_ptr from t_abi_storage_get_data or view created by
 * t_abi_storage_create_view is invalidated when the last owning handle is
 * destroyed.
 * @return @c Tloat_Success.
 * @note Destroying the last owning handle leaves any view handle dangling.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_destroy(
    const Tloat_Storage* storage);


/**
 * @brief Retrieve the raw data pointer of a storage block.
 * @ingroup tloat_core_abi
 * @param[in] storage (in-borrowed) Storage to inspect.
 * @param[out] out_ptr (out-borrowed-view) Aliases the block's memory bound
 * to `storage` and its owning handle(s); valid until the last owning handle
 * is destroyed. Do not free it.
 * @pre Non-null `storage` and `out_ptr`; `storage` must have an underlying
 * block.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_Internal (no underlying block).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_get_data(
    const Tloat_Storage* storage,
    void** out_ptr);

/**
 * @brief Query the byte size of a storage block.
 * @ingroup tloat_core_abi
 * @param[in] storage (in-borrowed) Storage to inspect.
 * @param[out] out_size (in-out-mutable) Caller-provided scalar receiving the
 * block size in bytes.
 * @pre Non-null `storage` and `out_size`; `storage` must have an underlying
 * block.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_Internal (no underlying block).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_get_byte_size(
    const Tloat_Storage* storage,
    int64_t* out_size);

/**
 * @brief Query the device associated with a storage block.
 * @ingroup tloat_core_abi
 * @param[in] storage (in-borrowed) Storage to inspect.
 * @param[out] out_device (in-out-mutable) Caller-provided @c Tloat_Device
 * value overwritten with the block's device (no retain or release).
 * @pre Non-null `storage` and `out_device`; `storage` must have an
 * underlying block.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_Internal (no underlying block).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_get_device(
    const Tloat_Storage* storage,
    Tloat_Device* out_device);

/**
 * @brief Copy bytes from one storage block to another.
 * @ingroup tloat_core_abi
 * @param[in,out] dst (in-out-mutable) Destination storage whose memory is
 * overwritten.
 * @param[in] src (in-borrowed) Source storage.
 * @pre Non-null `dst` and `src`, both with underlying blocks, and
 * `src` size <= `dst` size.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_Internal (no underlying block) or
 * @c Tloat_Error_OutOfBound (destination smaller than source).
 * @note Identical data pointers are skipped.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_copy_to(
    const Tloat_Storage* dst,
    const Tloat_Storage* src);

/**
 * @brief Create a view handle aliasing the block of `src`.
 * @ingroup tloat_core_abi
 * @param[out] dst (out-borrowed-view) Newly allocated view handle bound to
 * `src`'s owning block; no reference count is added, so keep `src`'s owner
 * alive and release `*dst` with t_abi_storage_destroy.
 * @param[in] src (in-borrowed) Source owning storage.
 * @pre Non-null `dst` and `src`; `src` must have an underlying block.
 * @post On success `*dst` has `is_view = true` and shares the same block
 * pointer as `src` without adding a reference; writes through `*dst` are
 * visible through `src`. On failure `*dst` is not assigned.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_AllocationFailed or @c Tloat_Error_Internal (no underlying
 * block).
 * @warning Destroying `src`'s owning handle leaves `*dst` dangling.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_create_view(
    Tloat_Storage** dst,
    const Tloat_Storage* src);

/**
 * @brief Copy bytes from host memory into a storage block.
 * @ingroup tloat_core_abi
 * @param[in,out] dst (in-out-mutable) Destination storage.
 * @param[in] host_ptr (in-borrowed) Host source buffer; must hold at least
 * `nbytes` bytes when `nbytes > 0`.
 * @param[in] nbytes Number of bytes to copy.
 * @pre Non-null `dst` and `host_ptr`; `nbytes >= 0`; `dst` must have an
 * underlying block and `nbytes <= dst` byte size.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid (negative `nbytes`), @c Tloat_Error_Internal
 * (no underlying block) or @c Tloat_Error_OutOfBound (copy exceeds block
 * size).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_copy_from_host(
    const Tloat_Storage* dst,
    const void* host_ptr,
    int64_t nbytes);

/**
 * @brief Copy bytes from host memory into a storage block at a byte offset.
 * @ingroup tloat_core_abi
 * @param[in,out] dst (in-out-mutable) Destination storage.
 * @param[in] host_ptr (in-borrowed) Host source buffer; must hold at least
 * `nbytes` bytes when `nbytes > 0`.
 * @param[in] dst_offset Byte offset in `dst` where copying starts.
 * @param[in] nbytes Number of bytes to copy.
 * @pre Non-null `dst` and `host_ptr`; `dst_offset >= 0`, `nbytes >= 0`;
 * `dst` must have an underlying block and
 * `dst_offset + nbytes <= dst` byte size.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid (negative offset or size),
 * @c Tloat_Error_Internal (no underlying block) or
 * @c Tloat_Error_OutOfBound (copy exceeds block size).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_copy_from_host_at(
    const Tloat_Storage* dst,
    const void* host_ptr,
    int64_t dst_offset,
    int64_t nbytes);

/**
 * @brief Copy bytes from a storage block into host memory from a byte offset.
 * @ingroup tloat_core_abi
 * @param[in] src (in-borrowed) Source storage.
 * @param[out] host_ptr (in-out-mutable) Caller-provided host buffer receiving
 * the bytes; must hold at least `nbytes` bytes when `nbytes > 0`.
 * @param[in] src_offset Byte offset in `src` where copying starts.
 * @param[in] nbytes Number of bytes to copy.
 * @pre Non-null `src` and `host_ptr`; `src_offset >= 0`, `nbytes >= 0`;
 * `src` must have an underlying block and
 * `src_offset + nbytes <= src` byte size.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid (negative offset or size),
 * @c Tloat_Error_Internal (no underlying block) or
 * @c Tloat_Error_OutOfBound (copy exceeds block size).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_copy_to_host_at(
    const Tloat_Storage* src,
    void* host_ptr,
    int64_t src_offset,
    int64_t nbytes);

/**
 * @brief Copy bytes from a storage block into host memory.
 * @ingroup tloat_core_abi
 * @param[in] src (in-borrowed) Source storage.
 * @param[out] host_ptr (in-out-mutable) Caller-provided host buffer receiving
 * the bytes; must hold at least `nbytes` bytes when `nbytes > 0`.
 * @param[in] nbytes Number of bytes to copy.
 * @pre Non-null `src` and `host_ptr`; `nbytes >= 0`; `src` must have an
 * underlying block and `nbytes <= src` byte size.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid (negative `nbytes`), @c Tloat_Error_Internal
 * (no underlying block) or @c Tloat_Error_OutOfBound (copy exceeds block
 * size).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_storage_copy_to_host(
    const Tloat_Storage* src,
    void* host_ptr,
    int64_t nbytes);
#ifdef __cplusplus
}
#endif
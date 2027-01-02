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

// ReSharper disable once CppUnusedIncludeDirective
#include <cstdint>
#include <span>

#include "tloat/cpp/core_bridge/device_wrapper.h"
#include "tloat/core/storage_abi.h"

namespace tloat::core_bridge {

class TensorDataWrapper;

/** @brief Bridge wrapper around a core storage handle.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Holds one `Tloat_Storage*` created via t_abi_storage_create
 *  (`cpp/src/core_bridge/storage.cpp:30-35`). Core failures are reported as
 *  std::runtime_error rather than tloat::Error
 *  (`cpp/src/core_bridge/storage.cpp:34-35,43-45,54-56`); This wrapper just
 *  same to pure pointer, manual memory manage is suggested. ``
 *  @note No thread-safety guarantee is documented for this wrapper.
 */
class StorageWrapper {
public:
    /** @brief Default alignment passed to core storage creation.
     *  @ingroup tloat_cpp_core_bridge
     *  @details Value 64 (`cpp/include/tloat/cpp/core_bridge/storage.h:44`) used by
     *  t_abi_storage_create for the default alignment of a Storage.
     */
    static constexpr std::int64_t Default_Alignment = 64;

    /** @brief Create core storage with the given size and alignment.
     *  @details Calls t_abi_storage_create with the handle from
     *  `device.get_abi_handler_ptr()`.
     *  @param[in] device (in-borrowed) Device passed by value; the copy
     *  aliases the same underlying `Tloat_Device*` without copying or
     *  releasing the core handle.
     *  @param[in] nbytes Requested storage size in bytes.
     *  @param[in] alignment Requested alignment passed to core; defaults to
     *  @c Default_Alignment (64).
     *  @pre `device.get_abi_handler_ptr()` is non-null and `alignment` is a
     *  non-zero power of two (`core/src/storage_abi.cpp:51-58`).
     *  @post On success `get_abi_handler_pointer()` returns `storage_ptr_`
     *  produced by core; on failure no handle is stored.
     *  @throws tloat::Error When t_abi_storage_create does not return
     *  @c Tloat_Success.
     */
    StorageWrapper(const DeviceWrapper& device,
                   std::int64_t nbytes,
                   std::int64_t alignment = Default_Alignment);

    ~StorageWrapper() noexcept;

    StorageWrapper& operator=(const StorageWrapper&) = delete;
    StorageWrapper(const StorageWrapper&) = delete;

    StorageWrapper& operator=(StorageWrapper&&) noexcept;
    StorageWrapper(StorageWrapper&&) noexcept;

    /** @brief Return a span aliasing the storage's core data block.
     *  @details Calls t_abi_storage_get_data and t_abi_storage_get_byte_size
     *  (`cpp/src/core_bridge/storage.cpp:39-48`).
     *  @return (out-borrowed-view) Span of `char` over the core block memory
     *  bound to `storage_ptr_` and its owning handle(s); when `get_nbytes()`
     *  is 0 the span size is 0 (t_abi_storage_get_data is still called). No
     *  retain occurs, so keep the owning storage handle alive and do not
     *  free the span data.
     *  @throws std::runtime_error When either core query does not return
     *  @c Tloat_Success (`cpp/src/core_bridge/storage.cpp:43-45,54-56`).
     */
    [[nodiscard]] std::span<char> get() const;

    /** @brief Query the byte size of the core storage.
     *  @return Byte size reported by t_abi_storage_get_byte_size
     *  (`cpp/src/core_bridge/storage.cpp:51-58`).
     *  @throws std::runtime_error When the core call does not return
     *  @c Tloat_Success (`cpp/src/core_bridge/storage.cpp:54-56`).
     */
    [[nodiscard]] std::int64_t get_nbytes() const;

    /** @brief Return the underlying core storage handle without retaining.
     *  @return (out-borrowed-view) The internal `storage_ptr_` alias
     *  (`cpp/src/core_bridge/storage.cpp:59-60`), bound to this Storage's
     *  handle; no retain occurs, so keep this Storage's handle alive while
     *  using the pointer and do not destroy it through this pointer.
     */
    [[nodiscard]] Tloat_Storage* get_abi_handler_pointer() const;

    /** @brief Copy host bytes into this storage block at a byte offset.
     *  @param[in] dst_offset Byte offset in this storage block.
     *  @param[in] host_ptr Source host buffer.
     *  @param[in] nbytes Number of bytes to copy.
     *  @throws tloat::Error When the core ABI copy fails.
     */
    void copy_from_host_at(std::int64_t dst_offset,
                           const void* host_ptr,
                           std::int64_t nbytes) const;

    /** @brief Copy bytes from this storage block to a host buffer at offset.
     *  @param[in] src_offset Byte offset in this storage block.
     *  @param[out] host_ptr Destination host buffer.
     *  @param[in] nbytes Number of bytes to copy.
     *  @throws tloat::Error When the core ABI copy fails.
     */
    void copy_to_host_at(std::int64_t src_offset,
                         void* host_ptr,
                         std::int64_t nbytes) const;

    /** @brief Create a new core storage view handle sharing this block.
     *  @return (out-borrowed-view) `StorageWrapper` owning a newly allocated
     *  `Tloat_Storage` view handle (no refcount increment); keep an owning
     *  handle alive while using the view.
     */
    [[nodiscard]] StorageWrapper get_view() const;

    /** @brief Adopt an existing core storage handle (out-borrowed-view).
     *  @param[in] view_pointer Borrowed `Tloat_Storage*` view handle; must
     *  outlive this wrapper. Destroyed via t_abi_storage_destroy on
     *  destruction; view handles do not extend the underlying block lifetime.
     */
    explicit StorageWrapper(Tloat_Storage* view_pointer);

private:
    Tloat_Storage* storage_ptr_{};
};
}
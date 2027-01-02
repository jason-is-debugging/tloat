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

#include "tloat/cpp/core_bridge/storage_wrapper.h"

#include <stdexcept>
#include <utility>

#include "tloat/cpp/error.h"

namespace tloat::core_bridge {

StorageWrapper::StorageWrapper(const DeviceWrapper& device,
                               const std::int64_t nbytes,
                               const std::int64_t alignment) {

    check_abi(t_abi_storage_create(&this->storage_ptr_,
                                   nbytes,
                                   alignment,
                                   device.get_abi_handler_ptr()),
              "t_abi_storage_create");
}

StorageWrapper::~StorageWrapper() noexcept {
    (void) t_abi_storage_destroy(storage_ptr_);
    storage_ptr_ = nullptr;
}

StorageWrapper& StorageWrapper::operator=(StorageWrapper&& other) noexcept {
    if (this != &other) {
        (void) t_abi_storage_destroy(std::exchange(storage_ptr_, nullptr));
        storage_ptr_ = std::exchange(other.storage_ptr_, nullptr);
    }
    return *this;
}

StorageWrapper::StorageWrapper(StorageWrapper&& other) noexcept
    : storage_ptr_(std::exchange(other.storage_ptr_, nullptr)) {
}

std::span<char> StorageWrapper::get() const {
    const auto size = get_nbytes();
    void* res;
    check_abi(t_abi_storage_get_data(storage_ptr_, &res),
              "t_abi_storage_get_data");
    if (size < 0) {
        throw std::out_of_range("StorageWrapper::get: negative byte size");
    }
    // ReSharper disable once CppDFALocalValueEscapesFunction
    return {static_cast<char*>(res), static_cast<std::size_t>(size)};
}

std::int64_t StorageWrapper::get_nbytes() const {
    std::int64_t size = 0;
    check_abi(t_abi_storage_get_byte_size(storage_ptr_, &size),
              "t_abi_storage_get_byte_size");

    return size;
}

Tloat_Storage* StorageWrapper::get_abi_handler_pointer() const {
    return storage_ptr_;
}

void StorageWrapper::copy_from_host_at(const std::int64_t dst_offset,
                                       const void* host_ptr,
                                       const std::int64_t nbytes) const {
    check_abi(t_abi_storage_copy_from_host_at(storage_ptr_,
                                              host_ptr,
                                              dst_offset,
                                              nbytes),
              "StorageWrapper::copy_from_host_at");
}

void StorageWrapper::copy_to_host_at(const std::int64_t src_offset,
                                     void* host_ptr,
                                     const std::int64_t nbytes) const {
    check_abi(t_abi_storage_copy_to_host_at(storage_ptr_,
                                            host_ptr,
                                            src_offset,
                                            nbytes),
              "StorageWrapper::copy_to_host_at");
}

StorageWrapper StorageWrapper::get_view() const {
    Tloat_Storage* view = nullptr;
    check_abi(t_abi_storage_create_view(&view, storage_ptr_),
              "StorageWrapper::get_view()");

    return StorageWrapper(view);
}

StorageWrapper::StorageWrapper(
    Tloat_Storage* view_pointer) : storage_ptr_(view_pointer) {

}
}
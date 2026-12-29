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

#include "cpp/core_bridge/storage_wrapper.h"

#include <stdexcept>

#include "cpp/error.h"

namespace tloat::core_bridge {

StorageWrapper::StorageWrapper(const DeviceWrapper device,
                               const std::size_t nbytes,
                               const std::int64_t alignment =
                                   Default_Alignment) {

    check_abi(t_abi_storage_create(&this->storage_ptr_,
                                   nbytes,
                                   alignment,
                                   device.get_abi_handler_ptr()),
              t_abi_get_message());
}

StorageWrapper::~StorageWrapper() {
    check_abi(t_abi_storage_destroy(storage_ptr_), t_abi_get_message());
}

StorageWrapper& StorageWrapper::operator=(StorageWrapper&& other) noexcept {
    this->storage_ptr_ = other.storage_ptr_;
    other.storage_ptr_ = nullptr;
    return *this;
}

StorageWrapper::StorageWrapper(StorageWrapper&& other) noexcept {
    this->storage_ptr_ = other.storage_ptr_;
    other.storage_ptr_ = nullptr;
}

std::span<char> StorageWrapper::get() const {
    const auto size = get_nbytes();
    void* res;
    check_abi(t_abi_storage_get_data(storage_ptr_, &res), t_abi_get_message());
    // ReSharper disable once CppDFALocalValueEscapesFunction
    return {static_cast<char*>(res), size};
}

std::size_t StorageWrapper::get_nbytes() const {
    std::size_t size = 0;
    check_abi(t_abi_storage_get_byte_size(storage_ptr_, &size),
              t_abi_get_message());

    return size;
}

Tloat_Storage* StorageWrapper::get_abi_handler_pointer() const {
    return storage_ptr_;
}
}
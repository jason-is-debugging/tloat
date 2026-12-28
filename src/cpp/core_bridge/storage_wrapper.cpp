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

namespace tloat::core_bridge {

storage_wrapper::storage_wrapper(const DeviceWrapper device,
                 const std::size_t nbytes,
                 const std::int64_t alignment = Default_Alignment) {

    if (const auto code = t_abi_storage_create(&this->storage_ptr_,
                                               nbytes,
                                               alignment,
                                               device.get_abi_handler_ptr());
        code != Tloat_Success) {
        throw std::runtime_error("storage initialize failed");
    }
}

std::span<char> storage_wrapper::get() const {
    const auto size = get_nbytes();
    void* res;
    if (const auto code = t_abi_storage_get_data(storage_ptr_, &res); code !=
        Tloat_Success) {
        throw std::runtime_error("get data failed");
    }
    // ReSharper disable once CppDFALocalValueEscapesFunction
    return {static_cast<char*>(res), size};
}

std::size_t storage_wrapper::get_nbytes() const {
    std::size_t size = 0;
    if (const auto code = t_abi_storage_get_byte_size(storage_ptr_, &size);
        code != Tloat_Success) {
        throw std::runtime_error("storage get_byte_size() failed");
    }
    return size;
}

Tloat_Storage* storage_wrapper::get_abi_handler_pointer() const {
    return storage_ptr_;
}
}
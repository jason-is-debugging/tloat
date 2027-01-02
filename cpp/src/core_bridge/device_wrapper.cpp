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

#include "tloat/cpp/core_bridge/device_wrapper.h"

#include <array>
#include <span>
#include <utility>

#include "tloat/cpp/error.h"

namespace tloat::core_bridge {

DeviceWrapper::DeviceWrapper(const std::string& name,
                             const device_index_t index) {
    check_abi(
        t_abi_device_create(&this->device_ptr_,
                            query_device_type_id(name),
                            index),
        "t_abi_device_create");
}

DeviceWrapper::DeviceWrapper(const device_id_t id, const device_index_t index) {
    check_abi(t_abi_device_create(&this->device_ptr_, id, index),
              "t_abi_device_create");
}

DeviceWrapper::~DeviceWrapper() noexcept {
    (void)t_abi_device_destroy(device_ptr_);
    device_ptr_ = nullptr;
}

DeviceWrapper::DeviceWrapper(DeviceWrapper&& other) noexcept
    : device_ptr_(std::exchange(other.device_ptr_, nullptr)) {
}

DeviceWrapper& DeviceWrapper::operator=(DeviceWrapper&& other) noexcept {
    if (this != &other) {
        (void)t_abi_device_destroy(std::exchange(device_ptr_, nullptr));
        device_ptr_ = std::exchange(other.device_ptr_, nullptr);
    }
    return *this;
}

Tloat_Device* DeviceWrapper::get_abi_handler_ptr() const {
    return device_ptr_;
}

device_id_t DeviceWrapper::get_device_type_id() const {
    device_id_t res = -1;
    check_abi(t_abi_device_get_type_id(device_ptr_, &res),
              "t_abi_device_get_type_id");
    return res;
}

device_index_t DeviceWrapper::get_device_index() const {
    device_index_t res = -1;
    check_abi(t_abi_device_get_index(device_ptr_, &res),
              "t_abi_device_get_index");
    return res;
}

std::string DeviceWrapper::get_device_name() const {
    std::string name = query_device_type_name(get_device_type_id());
    name.append(":");
    name.append(std::to_string(get_device_index()));
    return name;
}

device_id_t query_device_type_id(const std::string& name) {
    device_id_t id;
    if (t_abi_device_lookup_type(name.c_str(), &id) != Tloat_Success) {
        return -1;
    }
    return id;
}

std::string query_device_type_name(const device_id_t& id) {
    constexpr int32_t buf_size = 1024;
    std::array<char, buf_size> buf;
    check_abi(t_abi_device_get_type_name(id, &buf[0], buf_size),
              "t_abi_device_get_type_name");
    return std::string(buf.data());
}
}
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

#include "cpp/core_bridge/device.h"

#include <array>
#include <span>

namespace tloat::core_bridge {

Device::Device(const std::string& name, const device_index index) {
    t_abi_create_device(&this->device_ptr_, query_device_type_id(name), index);
}

Tloat_Device* Device::get_abi_handler_ptr() const {
    return device_ptr_;
}

device_type_id Device::get_device_type_id() const {
    device_type_id res;
    if (t_abi_get_device_type_id(device_ptr_, &res) != Tloat_Success) {
        return -1;
    }
    return res;
}

device_index Device::get_device_index() const {
    device_index res;
    if (t_abi_get_device_index(device_ptr_, &res) != Tloat_Success) {
        return -1;
    }
    return res;
}

std::string Device::get_device_name() const {
    std::string name = query_device_type_name(get_device_type_id());
    name.append(":");
    name.append(std::to_string(get_device_index()));
    return name;
}

device_type_id query_device_type_id(const std::string& name) {
    device_type_id id;
    if (t_abi_device_lookup_type(name.c_str(), &id) != Tloat_Success) {
        return -1;
    }
    return id;
}

std::string query_device_type_name(const device_type_id& id) {
    constexpr int buf_size = 1024;
    std::array<char, buf_size> buf;
    if (t_abi_get_device_type_name(id, buf.data(), buf.size())
        != Tloat_Success) {
        return "";
    }
    std::string name;
    for (int i = 0; i < buf_size; ++i) {
        if (buf[i] != '\0') {
            name.append(buf.data(), i);
        }
    }
    return name;
}
}
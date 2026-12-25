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

#include <string>

#include "core/device_abi.h"

namespace tloat::core_bridge {

using device_type_id = Tloat_DeviceTypeId;
using device_index = int;

class Device {
public:
    Device(const std::string& name, device_index index);

    [[nodiscard]] Tloat_Device* get_abi_handler_ptr() const;

    [[nodiscard]] device_type_id get_device_type_id() const;

    [[nodiscard]] device_index get_device_index() const;

    [[nodiscard]] std::string get_device_name() const;

private:
    Tloat_Device* device_ptr_;
};

device_type_id query_device_type_id(const std::string& name);

std::string query_device_type_name(const device_type_id& id);
}
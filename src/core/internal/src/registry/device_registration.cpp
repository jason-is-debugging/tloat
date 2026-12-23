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

#include "core/constants.h"
#include "core/device_abi.h"
#include "internal/include/registry/registry.h"

namespace tloat::core::registry {
using device_registry = Registry<
    "TloatDeviceRegistry", std::string, Tloat_DeviceTypeMetadata>;

TloatM_registry_static_register(device_registry,
                                std::string(constants::DeviceName_CPU),
                                {1,
                                {0}});

TloatM_registry_static_register(device_registry,
                                std::string(constants::DeviceName_GPU),
                                {1,
                                {0}});

TloatM_registry_static_register(device_registry,
                                std::string(constants::DeviceName_Vectorize),
                                {1,
                                {0}});

}
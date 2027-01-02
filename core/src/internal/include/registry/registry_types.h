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

#pragma once

#include <string>

#include "tloat/core/datatype_abi.h"
#include "tloat/core/device_abi.h"
#include "tloat/core/operator_abi.h"
#include "internal/include/registry/registry.h"

// Central definition of every registry type.
//
// Registry identity is the full template instantiation, and the first
// parameter (the registry name) is part of it. Declaring the same registry
// twice with different names creates two unrelated singletons, so static
// registration would land in a different instance than the ABI lookup.
// Always use these aliases instead of spelling out Registry<...> locally.
namespace tloat::core::registry {

// Defined in core/src/internal/src/registry/*_registration.cpp. Referencing
// these functions from the registry instantiations below anchors those
// translation units so builtin registrations survive static-library linking.
void register_builtin_datatypes();
void register_builtin_devices();
void register_builtin_operators();

using device_registry = Registry<
    "DeviceRegister", std::string, Tloat_DeviceTypeMetadata,
    register_builtin_devices>;

using operator_registry = Registry<
    "OperatorRegister", std::string, Tloat_OperatorMetadata,
    register_builtin_operators>;

using datatype_registry = Registry<
    "DataTypeRegister", std::string, Tloat_DataTypeMetadata,
    register_builtin_datatypes>;

} // namespace tloat::core::registry

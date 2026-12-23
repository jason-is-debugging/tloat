// Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    https://www.apache.org/licenses/LICENSE-2.0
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
#include "core/datatype_abi.h"
#include "internal/include/datatype_impl.h"
#include "internal/include/registry/registry_types.h"

namespace tloat::core::registry {

// Entries are queued during static initialization and materialized on the
// first datatype query (see Registry::pretend_register_single).

// --------------------------- Floating point ---------------------------
TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_Float32),
                                {.version = constants::version,
                                .bytes = 4,
                                .is_floating = 1,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Fp32,
                                .reserved = {}});

TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_Float64),
                                {.version = constants::version,
                                .bytes = 8,
                                .is_floating = 1,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Fp64,
                                .reserved = {}});

TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_Float16),
                                {.version = constants::version,
                                .bytes = 2,
                                .is_floating = 1,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Fp16,
                                .reserved = {}});

TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_BFloat16),
                                {.version = constants::version,
                                .bytes = 2,
                                .is_floating = 1,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Bf16,
                                .reserved = {}});

// --------------------------- Signed integer ---------------------------
TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_Int8),
                                {.version = constants::version,
                                .bytes = 1,
                                .is_floating = 0,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Int8,
                                .reserved = {}});

TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_Int16),
                                {.version = constants::version,
                                .bytes = 2,
                                .is_floating = 0,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Int16,
                                .reserved = {}});

TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_Int32),
                                {.version = constants::version,
                                .bytes = 4,
                                .is_floating = 0,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Int32,
                                .reserved = {}});

TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_Int64),
                                {.version = constants::version,
                                .bytes = 8,
                                .is_floating = 0,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Int64,
                                .reserved = {}});

// --------------------------- Unsigned integer ---------------------------
// Unsigned types share the promotion rank of their signed counterpart.
TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_UInt8),
                                {.version = constants::version,
                                .bytes = 1,
                                .is_floating = 0,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Int8,
                                .reserved = {}});

TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_UInt16),
                                {.version = constants::version,
                                .bytes = 2,
                                .is_floating = 0,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Int16,
                                .reserved = {}});

TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_UInt32),
                                {.version = constants::version,
                                .bytes = 4,
                                .is_floating = 0,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Int32,
                                .reserved = {}});

TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_UInt64),
                                {.version = constants::version,
                                .bytes = 8,
                                .is_floating = 0,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Int64,
                                .reserved = {}});

// --------------------------- Bool ---------------------------
TloatM_registry_static_register(datatype_registry,
                                std::string(constants::DTypeName_Bool),
                                {.version = constants::version,
                                .bytes = 1,
                                .is_floating = 0,
                                .is_complex = 0,
                                .rank = Tloat_Rank_Bool,
                                .reserved = {}});

} // namespace tloat::core::registry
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

#include <cstdint>

#include "core/abi_spec.h"
#include "core/device_abi.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Tloat_Storage_ Tloat_Storage;


Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_storage(
    Tloat_Storage** storage,
    uint64_t nbytes,
    uint64_t alignment,
    const Tloat_Device* device);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_destroy(
    const Tloat_Storage* storage);


Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_data(
    const Tloat_Storage* storage,
    void** out_ptr);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_byte_size(
    const Tloat_Storage* storage,
    uint64_t* out_size);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_device(
    const Tloat_Storage* storage,
    Tloat_Device* out_device);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_copy_to(
    const Tloat_Storage* dst,
    const Tloat_Storage* src);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_create_view(
    Tloat_Storage* dst,
    const Tloat_Storage* src);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_copy_from_host(
    Tloat_Storage* dst,
    const void* host_ptr,
    uint64_t nbytes);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_copy_to_host(
    const Tloat_Storage* src,
    void* host_ptr,
    uint64_t nbytes);
#ifdef __cplusplus
}
#endif
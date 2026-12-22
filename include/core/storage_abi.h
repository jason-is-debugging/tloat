//   Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
//   Licensed under the Apache License, Version 2.0 (the "License");
//   you may not use this file except in compliance with the License.
//   You may obtain a copy of the License at
//
//        https://www.apache.org/licenses/LICENSE-2.0
//
//   Unless required by applicable law or agreed to in writing, software
//   distributed under the License is distributed on an "AS IS" BASIS,
//   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//   See the License for the specific language governing permissions and
//   limitations under the License.
//
//   Contributors:
//   Jason Shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//
//


#pragma once

#include <cstdint>

#include "abi_spec.h"
#include "device_abi.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Tloat_Storage_ Tloat_Storage;
typedef struct Tloat_StorageMetadata_ Tloat_StorageMetadata;

struct Tloat_StorageMetadata_ {
    uint64_t alignment;
    uint64_t reserved0;
    uint64_t reserved1;
    uint64_t reserved2;
};


Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_storage(
    Tloat_Storage** storage,
    uint64_t nbytes,
    uint64_t alignment,
    Tloat_Device* device);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_destroy_storage(Tloat_Storage* storage);


Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_data(
    Tloat_Storage* storage,
    void** out_ptr);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_byte_size(
    const Tloat_Storage* storage,
    uint64_t* out_size);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_device(
    const Tloat_Storage* storage,
    Tloat_Device* out_device);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_get_metadata(
    const Tloat_Storage* storage,
    Tloat_StorageMetadata* out_meta);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_set_metadata(
    Tloat_Storage* storage,
    const Tloat_StorageMetadata* meta);


Tloat_ReturnCodeT TLOAT_CORE_API t_abi_storage_copy_to(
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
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
#include "abi_spec.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Tloat_DeviceTypeMetadata_ {
    int version;
    int type;
    int id;

    int reserved[16];
} Tloat_DeviceTypeMetadata;

typedef unsigned int Tloat_DeviceTypeId;

#define Tloat_DeviceTypeId_CPU      ((Tloat_DeviceTypeId)0)
#define Tloat_DeviceTypeId_CUDA     ((Tloat_DeviceTypeId)1)

typedef struct Tloat_Device_ Tloat_Device;


typedef unsigned int Tloat_DeviceTypeId;

#define Tloat_DeviceTypeId_CPU      ((Tloat_DeviceTypeId)0)
#define Tloat_DeviceTypeId_CUDA     ((Tloat_DeviceTypeId)1)

typedef struct Tloat_Device_ Tloat_Device;

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_register_device_type(
    const char *name,
    Tloat_DeviceTypeMetadata *metadata,
    Tloat_DeviceTypeId *out_device_type_id
);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_lookup_device_type(const char *name, Tloat_DeviceTypeId *out_device_type_id);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_device_type_name(Tloat_DeviceTypeId device_type_id, char *out_buf, int max_buf_len);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_device_type_metadata(Tloat_DeviceTypeId device_type_id, Tloat_DeviceTypeMetadata **out_metadata);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_device(Tloat_Device **device, Tloat_DeviceTypeId device_type_id, int index);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_destroy_device(Tloat_Device *device);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_device_type_id(const Tloat_Device *device, Tloat_DeviceTypeId *out_device_type_id);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_device_index(const Tloat_Device *device, int *out_index);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_compare_device(const Tloat_Device *lhs, const Tloat_Device *rhs, int *out_equal);

#ifdef __cplusplus
}
#endif
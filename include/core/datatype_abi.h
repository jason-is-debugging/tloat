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

typedef unsigned int Tloat_DataTypeId;

typedef enum Tloat_DataTypeRank_ {
    Bool = 1,


} Tloat_DataTypeRank;

#define Tloat_TypeMetadataFieldString_Width "width"
#define Tloat_TypeMetadataFieldId_Width 0

#define Tloat_TypeMetadataFieldString_IsFloat "is_float"

typedef struct Tloat_DataTypeMetadata_ {
    int version;
    int bytes;
    int is_floating;
    int is_complex;
    int rank;
    int reserved[8];
} Tloat_DataTypeMetadata;

#define Tloat_DataTypeId_Unknown    ((Tloat_DataTypeId)0)
#define Tloat_DataTypeId_Float32    ((Tloat_DataTypeId)1)
#define Tloat_DataTypeId_Float64    ((Tloat_DataTypeId)2)
#define Tloat_DataTypeId_Int32      ((Tloat_DataTypeId)3)
#define Tloat_DataTypeId_Int64      ((Tloat_DataTypeId)4)
#define Tloat_DataTypeId_Uint8      ((Tloat_DataTypeId)5)
#define Tloat_DataTypeId_Bool       ((Tloat_DataTypeId)6)

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_register_datatype(const char *name, Tloat_DataTypeMetadata metadata, Tloat_DataTypeId *out_dtype_id);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_lookup_datatype(const char *name, Tloat_DataTypeId *out_dtype_id);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_datatype_bytes(Tloat_DataTypeId dtype_id, int *out_bytes);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_datatype_name(Tloat_DataTypeId dtype_id, char *out_buf, int max_buf_len);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_is_datatype_floating(Tloat_DataTypeId dtype_id, int *out_is_float);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_datatype_metadata(Tloat_DataTypeId dtype_id, Tloat_DataTypeMetadata **out_metadata);

#ifdef __cplusplus
}
#endif
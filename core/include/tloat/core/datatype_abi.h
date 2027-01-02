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

#include "tloat/core/abi_spec.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Identifier assigned by the datatype registry for a registered type.
 * @ingroup tloat_core_abi
 * @details Obtain an id via t_abi_datatype_register or
 * t_abi_datatype_lookup; ids are used by tensor creation and metadata queries.
 * @see t_abi_datatype_register, t_abi_datatype_lookup
 */
typedef int32_t Tloat_DataTypeId;
/**
 * @brief Relative promotion rank of a registered datatype.
 * @ingroup tloat_core_abi
 * @details Returned by t_abi_datatype_get_promotion_rank for the registered id.
 */
typedef int32_t Tloat_DataTypeRank;

/**
 * @brief Value struct describing a registered datatype.
 * @ingroup tloat_core_abi
 * @details `version` is the metadata layout version; `bytes` is the element
 * size; `is_floating` and `is_complex` are integer flags; `rank` is the
 * promotion rank; `reserved` is zero-initialized padding for future use.
 */
typedef struct Tloat_DataTypeMetadata_ {
    int32_t version;
    int32_t bytes;
    int32_t is_floating;
    int32_t is_complex;
    int32_t rank;

    int32_t reserved[32];
} Tloat_DataTypeMetadata;

/**
 * @brief Register a datatype name and its metadata in the datatype registry.
 * @ingroup tloat_core_abi
 * @details The registry keeps the first entry registered for a given name,
 * so a duplicate registration resolves to the original id and metadata.
 * @param[in] name (in-borrowed) Null-terminated datatype name.
 * @param[in] metadata (in-borrowed) Metadata values copied into the registry.
 * @param[out] out_dtype_id (in-out-mutable) Caller-provided scalar receiving
 * the assigned @c Tloat_DataTypeId.
 * @pre Non-null `name` and `out_dtype_id`.
 * @return @c Tloat_Success, @c Tloat_Error_InputInvalid (null name) or
 * @c Tloat_Error_Nullptr (null output).
 * @see t_abi_datatype_lookup
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_datatype_register(
    const char* name,
    Tloat_DataTypeMetadata metadata,
    Tloat_DataTypeId* out_dtype_id);

/**
 * @brief Look up the datatype id registered under a name.
 * @ingroup tloat_core_abi
 * @param[in] name (in-borrowed) Null-terminated datatype name.
 * @param[out] out_dtype_id (in-out-mutable) Caller-provided scalar receiving
 * the @c Tloat_DataTypeId.
 * @pre Non-null `name` and `out_dtype_id`.
 * @return @c Tloat_Success, @c Tloat_Error_InputInvalid (null name),
 * @c Tloat_Error_Nullptr (null output) or @c Tloat_Error_NotFound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_datatype_lookup(
    const char* name,
    Tloat_DataTypeId* out_dtype_id);

/**
 * @brief Query the element byte size of a registered datatype.
 * @ingroup tloat_core_abi
 * @param[in] dtype_id Registered @c Tloat_DataTypeId.
 * @param[out] out_bytes (in-out-mutable) Caller-provided scalar receiving
 * the element size in bytes.
 * @pre Non-null `out_bytes`; `dtype_id` must be registered.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_NotFound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_datatype_get_bytes(
    Tloat_DataTypeId dtype_id,
    int32_t* out_bytes);

/**
 * @brief Copy the registered name of a datatype into a caller buffer.
 * @ingroup tloat_core_abi
 * @param[in] dtype_id Registered @c Tloat_DataTypeId.
 * @param[out] out_buf (in-out-mutable) Caller buffer receiving the
 * null-terminated name; must hold at least `max_buf_len` chars.
 * @param[in] max_buf_len Buffer capacity in chars; must be positive and at
 * least the registered datatype name length + 1 (for the null terminator).
 * @pre Non-null `out_buf`, `max_buf_len > 0`, and `dtype_id` registered.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid, @c Tloat_Error_OutOfBound (buffer too small)
 * or @c Tloat_Error_NotFound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_datatype_get_name(
    Tloat_DataTypeId dtype_id,
    char* out_buf,
    int32_t max_buf_len);

/**
 * @brief Copy the metadata of a registered datatype.
 * @ingroup tloat_core_abi
 * @param[in] dtype_id Registered @c Tloat_DataTypeId.
 * @param[out] out_metadata (in-out-mutable) Caller-provided struct
 * overwritten with the registered @c Tloat_DataTypeMetadata.
 * @pre Non-null `out_metadata`; `dtype_id` must be registered.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_NotFound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_datatype_get_metadata(
    Tloat_DataTypeId dtype_id,
    Tloat_DataTypeMetadata* out_metadata);

/**
 * @brief Query the promotion rank of a registered datatype.
 * @ingroup tloat_core_abi
 * @param[in] dtype_id Registered @c Tloat_DataTypeId.
 * @param[out] out_rank (in-out-mutable) Caller-provided scalar receiving the
 * @c Tloat_DataTypeRank.
 * @pre Non-null `out_rank`; `dtype_id` must be registered.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_NotFound.
 * @see t_abi_datatype_register
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_datatype_get_promotion_rank(
    Tloat_DataTypeId dtype_id,
    Tloat_DataTypeRank* out_rank);

#ifdef __cplusplus
}
#endif
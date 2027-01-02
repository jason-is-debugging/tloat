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
 * @brief Value struct describing a registered device type.
 * @ingroup tloat_core_abi
 * @details `version` is the metadata layout version; `reserved` is
 * zero-initialized padding for future use.
 */
typedef struct Tloat_DeviceTypeMetadata_ {
    int32_t version;

    int32_t reserved[16];
} Tloat_DeviceTypeMetadata;

/**
 * @brief Identifier assigned by the device registry for a device type name.
 * @ingroup tloat_core_abi
 * @details Obtain an id via t_abi_device_register_type or
 * t_abi_device_lookup_type; used when creating @c Tloat_Device handles.
 */
typedef int32_t Tloat_DeviceTypeId;

/**
 * @brief Opaque device handle holding a type id and device index.
 * @ingroup tloat_core_abi
 * @details Create with t_abi_device_create and release with
 * t_abi_device_destroy.
 * @see t_abi_device_create, t_abi_device_destroy
 */
typedef struct Tloat_Device_ Tloat_Device;


/**
 * @brief Register a device type name with its metadata.
 * @ingroup tloat_core_abi
 * @details The device registry keeps the first entry registered for a given
 * name, so duplicate registrations resolve to the original id.
 * @param[in] name (in-borrowed) Null-terminated device type name.
 * @param[in] metadata (in-borrowed) Metadata value copied into the registry.
 * @param[out] out_device_type_id (in-out-mutable) Caller-provided scalar
 * receiving the assigned @c Tloat_DeviceTypeId.
 * @pre Non-null `name`, `metadata` and `out_device_type_id`; these pointers
 * are dereferenced without null checks.
 * @return @c Tloat_Success or @c Tloat_Error_InputInvalid (null name).
 * @see t_abi_device_lookup_type
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_device_register_type(
    const char* name,
    const Tloat_DeviceTypeMetadata* metadata,
    Tloat_DeviceTypeId* out_device_type_id
    );

/**
 * @brief Look up the device type id registered under a name.
 * @ingroup tloat_core_abi
 * @param[in] name (in-borrowed) Null-terminated device type name.
 * @param[out] out_device_type_id (in-out-mutable) Caller-provided scalar
 * receiving the @c Tloat_DeviceTypeId.
 * @pre Non-null `name` and `out_device_type_id`; these pointers are
 * dereferenced without null checks.
 * @return @c Tloat_Success, @c Tloat_Error_NotFound (unknown name) or
 * @c Tloat_Error_Unknown.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_device_lookup_type(
    const char* name,
    Tloat_DeviceTypeId* out_device_type_id);

/**
 * @brief Copy the registered name of a device type into a caller buffer.
 * @ingroup tloat_core_abi
 * @param[in] device_type_id Registered @c Tloat_DeviceTypeId.
 * @param[out] out_buf (in-out-mutable) Caller buffer receiving the
 * null-terminated name; must hold at least `max_buf_len` chars.
 * @param[in] max_buf_len Buffer capacity in chars; one char is reserved for
 * the trailing '\0'.
 * @pre Non-null `out_buf` and `max_buf_len > 0`; these arguments are used
 * without null or range checks.
 * @return @c Tloat_Success, @c Tloat_Error_OutOfBound (buffer too small),
 * @c Tloat_Error_NotFound (unknown id) or @c Tloat_Error_Unknown.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_device_get_type_name(
    Tloat_DeviceTypeId device_type_id,
    char* out_buf,
    int32_t max_buf_len);

/**
 * @brief Copy the metadata of a registered device type.
 * @ingroup tloat_core_abi
 * @param[in] device_type_id Registered @c Tloat_DeviceTypeId.
 * @param[out] out_metadata (in-out-mutable) Caller-provided struct
 * overwritten with the @c Tloat_DeviceTypeMetadata.
 * @pre Non-null `out_metadata`; this pointer is dereferenced without a null
 * check.
 * @return @c Tloat_Success, @c Tloat_Error_NotFound (unknown id) or
 * @c Tloat_Error_Unknown.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_device_get_type_metadata(
    Tloat_DeviceTypeId device_type_id,
    Tloat_DeviceTypeMetadata* out_metadata);

/**
 * @brief Create an opaque device handle for a type id and index.
 * @ingroup tloat_core_abi
 * @param[out] device (out-retained-caller-owned) New device handle; release
 * with t_abi_device_destroy.
 * @param[in] device_type_id @c Tloat_DeviceTypeId to store in the handle.
 * @param[in] index Device index to store in the handle.
 * @pre Non-null `device`; this pointer is dereferenced without a null check.
 * @post On success `*device` holds the given type id and index; on failure
 * `*device` is not assigned.
 * @return @c Tloat_Success or @c Tloat_Error_AllocationFailed.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_device_create(
    Tloat_Device** device,
    Tloat_DeviceTypeId device_type_id,
    int32_t index);

/**
 * @brief Release one device handle.
 * @ingroup tloat_core_abi
 * @param[in,out] device (in-out-mutable) Handle to release; `nullptr` is a
 * no-op. Do not use the handle after this call.
 * @return @c Tloat_Success.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_device_destroy(Tloat_Device* device);

/**
 * @brief Query the device type id stored in a device handle.
 * @ingroup tloat_core_abi
 * @param[in] device (in-borrowed) Device handle to inspect.
 * @param[out] out_device_type_id (in-out-mutable) Caller-provided scalar
 * receiving the @c Tloat_DeviceTypeId.
 * @pre Non-null `device` and `out_device_type_id`; `out_device_type_id` is
 * dereferenced without a null check.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr (null device).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_device_get_type_id(
    const Tloat_Device* device,
    Tloat_DeviceTypeId* out_device_type_id);

/**
 * @brief Query the device index stored in a device handle.
 * @ingroup tloat_core_abi
 * @param[in] device (in-borrowed) Device handle to inspect.
 * @param[out] out_index (in-out-mutable) Caller-provided scalar receiving
 * the device index.
 * @pre Non-null `device` and `out_index`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_device_get_index(
    const Tloat_Device* device,
    int32_t* out_index);

/**
 * @brief Compare two device pointers for equality.
 * @ingroup tloat_core_abi
 * @details Same pointer (including both null) is equal. Two distinct
 * non-null devices are equal when their type id and index match. A single
 * null pointer is never equal to a non-null device.
 * @param[in] lhs (in-borrowed) First device handle; may be null.
 * @param[in] rhs (in-borrowed) Second device handle; may be null.
 * @param[out] out_equal (in-out-mutable) Caller-provided scalar receiving 1
 * if equal, 0 otherwise.
 * @pre Non-null `out_equal`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr (null output).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_device_compare(
    const Tloat_Device* lhs,
    const Tloat_Device* rhs,
    int32_t* out_equal);

#ifdef __cplusplus
}
#endif
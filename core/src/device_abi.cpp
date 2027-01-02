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

#include "tloat/core/device_abi.h"

#include "internal/include/states.h"
#include "internal/include/device_impl.h"
#include "internal/include/registry/registry_types.h"
#include "internal/include/utils/error.h"

using device_registry = tloat::core::registry::device_registry;
using tloat::core::utils::set_error;

static_assert(std::is_same_v<device_registry::ID, Tloat_DeviceTypeId>,
              "the ID of Registry is not same with ABI Operator Id definition");

#ifdef __cplusplus
extern "C" {
#endif

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_device_register_type(
    const char* name,
    const Tloat_DeviceTypeMetadata* metadata,
    Tloat_DeviceTypeId* out_device_type_id
    ) {
    if (name == nullptr) {
        set_error(
            "can not register a device for a null name");
        return Tloat_Error_InputInvalid;
    }
    const auto id = device_registry::get_static_instance().register_single(
        name,
        *metadata
        );

    *out_device_type_id = id;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_device_lookup_type(
    const char* name,
    Tloat_DeviceTypeId* out_device_type_id) {
    try {
        *out_device_type_id = device_registry::get_static_instance().
            get_id_by_name(name);
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_error(
            ("there is no such device with name: " + std::string(name)).
            c_str());
        return Tloat_Error_NotFound;
    } catch (std::exception&) {
        set_error("Unknown error detected");
        return Tloat_Error_Unknown;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_device_get_type_name(
    const Tloat_DeviceTypeId device_type_id,
    char* out_buf,
    const int32_t max_buf_len) {
    if (max_buf_len <= 0) {
        set_error("The device typename output buffer size must be positive");
        return Tloat_Error_InputInvalid;
    }
    try {
        const auto device_type_name = device_registry::get_static_instance().
            get_name(
                device_type_id);
        if (device_type_name.length() >
            static_cast<std::size_t>(max_buf_len - 1)) {
            // '\0' takes one
            set_error(
                "The deivce typename is too int64_t to fit output buffer");
            return Tloat_Error_OutOfBound;
        }
        memcpy(out_buf, device_type_name.c_str(), device_type_name.length());
        out_buf[device_type_name.length()] = '\0';
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_error(
        ("there is no such device with id: " + std::to_string(
            device_type_id)).c_str());
        return Tloat_Error_NotFound;
    } catch (std::exception&) {
        set_error("Unknown error detected");
        return Tloat_Error_Unknown;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_device_get_type_metadata(
    const Tloat_DeviceTypeId device_type_id,
    Tloat_DeviceTypeMetadata* out_metadata) {
    try {
        const auto device_type_metadata = device_registry::get_static_instance()
            .get_metadata(device_type_id);
        *out_metadata = device_type_metadata;
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_error(
        ("there is no such device with id: " + std::to_string(
            device_type_id)).c_str());
        return Tloat_Error_NotFound;
    } catch (std::exception&) {
        set_error("Unknown error detected");
        return Tloat_Error_Unknown;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_device_create(
    Tloat_Device** device,
    const Tloat_DeviceTypeId device_type_id,
    const int32_t index) {
    try {
        auto* new_device = new Tloat_Device;
        new_device->device_type_id = device_type_id;
        new_device->device_index = index;

        *device = new_device;
        return Tloat_Success;
    } catch (std::bad_alloc& e) {
        set_error(
        ("Error creating new device: std::bad_alloc triggered with message" +
            std::string(e.what())).c_str());
        return Tloat_Error_AllocationFailed;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_device_destroy(Tloat_Device* device) {
    delete device;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_device_get_type_id(
    const Tloat_Device* device,
    Tloat_DeviceTypeId* out_device_type_id) {
    if (!device) {
        set_error(
            "Error while get device type id: input a null pointer");
        return Tloat_Error_Nullptr;
    }
    *out_device_type_id = device->device_type_id;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_device_get_index(
    const Tloat_Device* device,
    int32_t* out_index) {
    if (!device) {
        set_error(
            "Error while get device index: input a null device");
        return Tloat_Error_Nullptr;
    }
    if (out_index == nullptr) {
        set_error(
            "The output index while getting device index is nullptr");
        return Tloat_Error_Nullptr;
    }
    *out_index = device->device_index;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_device_compare(
    const Tloat_Device* lhs,
    const Tloat_Device* rhs,
    int32_t* out_equal) {

    if (out_equal == nullptr) {
        set_error(
            "The output equal result while comparing device is nullptr");
        return Tloat_Error_Nullptr;
    }
    // Same pointer (including both null) is equal. Two distinct non-null
    // devices are equal when their type id and index match. A single null
    // pointer is never equal to a non-null device.
    *out_equal = lhs == rhs || (lhs != nullptr && rhs != nullptr &&
        *lhs == *rhs);
    return Tloat_Success;

}

#ifdef __cplusplus
}
#endif
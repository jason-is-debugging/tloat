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

#include "core/device_abi.h"

#include "internal/include/states.h"
#include "internal/include/device_impl.h"
#include "internal/include/registry/registry.h"

using device_registry = tloat::core::registry::Registry<
    "DeviceRegister", std::string, Tloat_DeviceTypeMetadata>;

static_assert(std::is_same_v<device_registry::ID, Tloat_DeviceTypeId>,
              "the ID of Registry is not same with ABI Operator Id definition");

#ifdef __cplusplus
extern "C" {
#endif

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_register_device_type(
    const char* name,
    const Tloat_DeviceTypeMetadata* metadata,
    Tloat_DeviceTypeId* out_device_type_id
    ) {
    if (name == nullptr) {
        tloat::core::States::set_message(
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

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_lookup_device_type(
    const char* name,
    Tloat_DeviceTypeId* out_device_type_id) {
    try {
        *out_device_type_id = device_registry::get_static_instance().
            get_id_by_name(name);
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        tloat::core::States::set_message(
            ("there is no such device with name: " + std::string(name)).
            c_str());
        return Tloat_Error_NotFound;
    } catch (std::exception&) {
        tloat::core::States::set_message("Unknown error detected");
        return Tloat_Error_Unknown;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_device_type_name(
    const Tloat_DeviceTypeId device_type_id,
    char* out_buf,
    const int max_buf_len) {
    try {
        const auto device_type_name = device_registry::get_static_instance().
            get_name(
                device_type_id);
        if (device_type_name.length() > max_buf_len - 1) {
            // '\0' takes one
            tloat::core::States::set_message(
                "The deivce typename is too long to fit output buffer");
            return Tloat_Error_OutOfBound;
        }
        memcpy(out_buf, device_type_name.c_str(), device_type_name.length());
        out_buf[device_type_name.length()] = '\0';
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        tloat::core::States::set_message(
        ("there is no such device with id: " + std::to_string(
            device_type_id)).c_str());
        return Tloat_Error_NotFound;
    } catch (std::exception&) {
        tloat::core::States::set_message("Unknown error detected");
        return Tloat_Error_Unknown;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_device_type_metadata(
    const Tloat_DeviceTypeId device_type_id,
    Tloat_DeviceTypeMetadata* out_metadata) {
    try {
        const auto device_type_metadata = device_registry::get_static_instance()
            .get_metadata(device_type_id);
        *out_metadata = device_type_metadata;
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        tloat::core::States::set_message(
        ("there is no such device with id: " + std::to_string(
            device_type_id)).c_str());
        return Tloat_Error_NotFound;
    } catch (std::exception&) {
        tloat::core::States::set_message("Unknown error detected");
        return Tloat_Error_Unknown;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_device(
    Tloat_Device** device,
    const Tloat_DeviceTypeId device_type_id,
    const int index) {
    try {
        auto* new_device = static_cast<Tloat_Device*>(
            malloc(sizeof(Tloat_Device_)));
        new_device->device_type_id = device_type_id;
        new_device->device_index = index;

        *device = new_device;
        return Tloat_Success;
    } catch (std::bad_alloc& e) {
        tloat::core::States::set_message(
        ("Error creating new device: std::bad_alloc triggered with message" +
            std::string(e.what())).c_str());
        return Tloat_Error_AllocationFailed;
    } catch (std::exception& e) {
        tloat::core::States::set_message(
            "Error creating new device: Unknown error");
        return Tloat_Error_Unknown;
    }

}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_destroy_device(Tloat_Device* device) {
    try {
        free(device);
        return Tloat_Success;
    } catch (std::exception& e) {
        tloat::core::States::set_message(
            "Error destroying device: Unknown error");
        return Tloat_Error_Unknown;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_device_type_id(
    const Tloat_Device* device,
    Tloat_DeviceTypeId* out_device_type_id) {
    if (!device) {
        tloat::core::States::set_message(
            "Error while get device type id: input a null pointer");
        return Tloat_Error_Nullptr;
    }
    *out_device_type_id = device->device_type_id;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_device_index(
    const Tloat_Device* device,
    int* out_index) {
    if (!device) {
        tloat::core::States::set_message(
            "Error while get device index: input a null device");
        return Tloat_Error_Nullptr;
    }
    if (out_index == nullptr) {
        tloat::core::States::set_message(
            "The output index while getting device index is nullptr");
        return Tloat_Error_Nullptr;
    }
    *out_index = device->device_index;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_compare_device(
    const Tloat_Device* lhs,
    const Tloat_Device* rhs,
    int* out_equal) {

    if (out_equal == nullptr) {
        tloat::core::States::set_message(
            "The output equal result while comparing device is nullptr");
        return Tloat_Error_Nullptr;
    }
    // Same pointer (including both null) is equal. Two distinct non-null
    // devices are equal when their type id and index match. A single null
    // pointer is never equal to a non-null device.
    *out_equal = (lhs == rhs) || (lhs != nullptr && rhs != nullptr &&
                                  *lhs == *rhs);
    return Tloat_Success;

}

#ifdef __cplusplus
}
#endif
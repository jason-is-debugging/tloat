// copyright (c) 2026-2026 contributors of tloat(https://github.com/jason-is-debugging/tloat)
//
// licensed under the apache license, version 2.0 (the "license");
// you may not use this file except in compliance with the license.
// you may obtain a copy of the license at
//
//    https://www.apache.org/licenses/license-2.0
//
// unless required by applicable law or agreed to in writing, software
// distributed under the license is distributed on an "as is" basis,
// without warranties or conditions of any kind, either express or implied.
// see the license for the specific language governing permissions and
// limitations under the license.
//
// contributors:
// jason shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//

#include "core/datatype_abi.h"

#include <cstring>
#include <stdexcept>
#include <string>
#include <type_traits>

#include "internal/include/registry/registry.h"
#include "internal/include/states.h"

using datatype_registry = tloat::core::registry::Registry<
    "DataTypeRegister", std::string, Tloat_DataTypeMetadata>;

static_assert(std::is_integral_v<Tloat_DataTypeId>,
              "the ABI DataType Id must be an integral type");

static_assert(sizeof(datatype_registry::ID) == sizeof(Tloat_DataTypeId),
              "the ID of Registry is not same size with ABI DataType Id "
              "definition");

#ifdef __cplusplus
extern "C" {
#endif

namespace {

void set_datatype_not_found_message(const char* kind, const Tloat_DataTypeId id) {
    tloat::core::States::set_message(
    ("There is no " + std::string(kind) + " for datatype id: " +
        std::to_string(id)).c_str());
}

} // namespace

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_register_datatype(
    const char* name,
    // ReSharper disable once CppPassValueParameterByConstReference
    const Tloat_DataTypeMetadata metadata,
    Tloat_DataTypeId* out_dtype_id) {
    if (name == nullptr) {
        tloat::core::States::set_message(
            "can not register a datatype with a null name");
        return Tloat_Error_InputInvalid;
    }
    if (out_dtype_id == nullptr) {
        tloat::core::States::set_message(
            "the output datatype id of registration is nullptr");
        return Tloat_Error_Nullptr;
    }

    auto& registry = datatype_registry::get_static_instance();
    // The registry keeps the first entry registered for a given name, so a
    // duplicate registration resolves to the original id.
    *out_dtype_id = registry.register_single(name, metadata);

    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_lookup_datatype(
    const char* name,
    Tloat_DataTypeId* out_dtype_id) {
    if (name == nullptr) {
        tloat::core::States::set_message(
            "can not look up a datatype with a null name");
        return Tloat_Error_InputInvalid;
    }
    if (out_dtype_id == nullptr) {
        tloat::core::States::set_message(
            "the output datatype id of lookup is nullptr");
        return Tloat_Error_Nullptr;
    }

    try {
        *out_dtype_id = datatype_registry::get_static_instance().get_id_by_name(name);
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        tloat::core::States::set_message(
            ("there is no datatype with name: " + std::string(name)).c_str());
        return Tloat_Error_NotFound;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_datatype_bytes(
    const Tloat_DataTypeId dtype_id,
    int* out_bytes) {
    if (out_bytes == nullptr) {
        tloat::core::States::set_message(
            "the output bytes of datatype is nullptr");
        return Tloat_Error_Nullptr;
    }

    try {
        *out_bytes = datatype_registry::get_static_instance()
                     .get_metadata(static_cast<datatype_registry::ID>(
                         dtype_id))
                     .bytes;
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_datatype_not_found_message("bytes", dtype_id);
        return Tloat_Error_NotFound;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_datatype_name(
    const Tloat_DataTypeId dtype_id,
    char* out_buf,
    const int max_buf_len) {
    if (out_buf == nullptr) {
        tloat::core::States::set_message(
            "the output name buffer of datatype is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (max_buf_len <= 0) {
        tloat::core::States::set_message(
            "the output name buffer length of datatype must be positive");
        return Tloat_Error_InputInvalid;
    }

    try {
        const auto& name = datatype_registry::get_static_instance().get_name(
            static_cast<datatype_registry::ID>(dtype_id));
        if (name.size() + 1 > static_cast<std::size_t>(max_buf_len)) {
            tloat::core::States::set_message(
                "the output name buffer is too small for the datatype name");
            return Tloat_Error_OutOfBound;
        }
        std::memcpy(out_buf, name.c_str(), name.size());
        out_buf[name.size()] = '\0';
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_datatype_not_found_message("name", dtype_id);
        return Tloat_Error_NotFound;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_datatype_metadata(
    const Tloat_DataTypeId dtype_id,
    Tloat_DataTypeMetadata* out_metadata) {
    if (out_metadata == nullptr) {
        tloat::core::States::set_message(
            "the output metadata of datatype is nullptr");
        return Tloat_Error_Nullptr;
    }

    try {
        *out_metadata = datatype_registry::get_static_instance().get_metadata(
            static_cast<datatype_registry::ID>(dtype_id));
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_datatype_not_found_message("metadata", dtype_id);
        return Tloat_Error_NotFound;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_promotion_rank(
    const Tloat_DataTypeId dtype_id,
    Tloat_DataTypeRank* out_rank) {
    if (out_rank == nullptr) {
        tloat::core::States::set_message(
            "the output promotion rank of datatype is nullptr");
        return Tloat_Error_Nullptr;
    }

    try {
        *out_rank = datatype_registry::get_static_instance()
                    .get_metadata(static_cast<datatype_registry::ID>(
                        dtype_id))
                    .rank;
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_datatype_not_found_message("promotion rank", dtype_id);
        return Tloat_Error_NotFound;
    }
}

#ifdef __cplusplus
}
#endif
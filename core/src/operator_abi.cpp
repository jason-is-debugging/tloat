//  Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
//  Licensed under the Apache License, Version 2.0 (the "License");
//  you may not use this file except in compliance with the License.
//  You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
//
//  Unless required by applicable law or agreed to in writing, software
//  distributed under the License is distributed on an "AS IS" BASIS,
//  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//  See the License for the specific language governing permissions and
//  limitations under the License.
//
//  Contributors:
//  Jason Shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//
//

#include "tloat/core/operator_abi.h"

#include "internal/include/registry/registry_types.h"
#include "internal/include/states.h"
#include "internal/include/utils/error.h"

using operator_registry = tloat::core::registry::operator_registry;
using tloat::core::utils::set_error;

static_assert(std::is_same_v<operator_registry::ID, Tloat_OperatorId>,
              "the ID of Registry is not same with ABI Operator Id definition");

namespace {

void set_not_found_message(const char* kind, Tloat_OperatorId id) {
    set_error(
        ("There is no " + std::string(kind) + " for operator id: " +
         std::to_string(id)).c_str());
}

}  // namespace

#ifdef __cplusplus
extern "C" {
#endif

TloatM_core_abi Tloat_ReturnCodeT t_abi_operator_register(
    const char* op_name,
    const Tloat_OperatorMetadata* metadata,
    Tloat_OperatorId* out_op_id
    ) {
    if (op_name == nullptr) {
        set_error(
            "can not register an operator with a null name");
        return Tloat_Error_InputInvalid;
    }
    if (metadata == nullptr) {
        set_error(
            "can not register an operator with null metadata");
        return Tloat_Error_Nullptr;
    }
    if (out_op_id == nullptr) {
        set_error(
            "the output operator id of registration is nullptr");
        return Tloat_Error_Nullptr;
    }

    *out_op_id = operator_registry::get_static_instance().register_single(
        op_name,
        *metadata
        );

    return Tloat_Success;
}

TloatM_core_abi Tloat_ReturnCodeT t_abi_operator_lookup(
    const char* op_name,
    Tloat_OperatorId* out_op_id) {
    if (op_name == nullptr) {
        set_error(
            "can not look up an operator with a null name");
        return Tloat_Error_InputInvalid;
    }
    if (out_op_id == nullptr) {
        set_error(
            "the output operator id of lookup is nullptr");
        return Tloat_Error_Nullptr;
    }

    try {
        *out_op_id = operator_registry::get_static_instance().get_id_by_name(
            op_name);
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_error(
            ("there is no operator with name: " + std::string(op_name)).
            c_str());
        return Tloat_Error_NotFound;
    }
}

TloatM_core_abi Tloat_ReturnCodeT t_abi_operator_get_name(
    const Tloat_OperatorId op_id,
    char* out_name,
    const int32_t max_buf_len) {
    if (out_name == nullptr) {
        set_error(
            "the output name buffer of operator is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (max_buf_len <= 0) {
        set_error(
            "the output name buffer length of operator must be positive");
        return Tloat_Error_InputInvalid;
    }

    try {
        const auto name = operator_registry::get_static_instance().get_name(
            op_id);
        if (name.size() + 1 > static_cast<std::size_t>(max_buf_len)) {
            set_error(
                "the output name buffer is too small for the operator name");
            return Tloat_Error_OutOfBound;
        }
        memcpy(out_name, name.c_str(), name.size());
        out_name[name.size()] = '\0';
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_not_found_message("name", op_id);
        return Tloat_Error_NotFound;
    }
}

TloatM_core_abi Tloat_ReturnCodeT t_abi_operator_get_metadata(
    const Tloat_OperatorId op_id,
    Tloat_OperatorMetadata* out_metadata) {
    if (out_metadata == nullptr) {
        set_error(
            "the output metadata of operator is nullptr");
        return Tloat_Error_Nullptr;
    }

    try {
        *out_metadata = operator_registry::get_static_instance().get_metadata(
            op_id);
        return Tloat_Success;
    } catch (std::invalid_argument&) {
        set_not_found_message("metadata", op_id);
        return Tloat_Error_NotFound;
    }
}

#ifdef __cplusplus
}
#endif

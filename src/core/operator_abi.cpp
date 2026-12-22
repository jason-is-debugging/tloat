//  Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
//  Licensed under the Apache License, Version 2.0 (the "License");
//  you may not use this file except in compliance with the License.
//  You may obtain a copy of the License at
//
//       https://www.apache.org/licenses/LICENSE-2.0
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

#include "core/operator_abi.h"

#include "internel/include/registry/registry.h"

using operator_registry = tloat::core::registry::Registry<
    "OperatorRegister", std::string, Tloat_OperatorMetadata>;

static_assert(std::is_same_v<operator_registry::ID, Tloat_OperatorId>,
              "the ID of Registry is not same with ABI Operator Id definition");


#ifdef __cplusplus
extern "C" {
#endif

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_register_operator(
    const char* op_name,
    const Tloat_OperatorMetadata* metadata,
    Tloat_OperatorId* out_op_id
    ) {
    const auto id = operator_registry::get_static_instance().register_single(
        op_name,
        *metadata
        );

    *out_op_id = id;

    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_lookup_operator(
    const char* op_name,
    Tloat_OperatorId* out_op_id) {
    try {
        *out_op_id = operator_registry::get_static_instance().get_id_by_name(
            op_name);
        return Tloat_Success;
    } catch (std::exception& e) {
        return Tloat_Error_NotFound;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_operator_name(
    const Tloat_OperatorId op_id,
    char* out_name,
    const int max_buf_len) {
    try {
        const auto name = operator_registry::get_static_instance().get_name(
            op_id);
        if (name.size() + 1 > static_cast<std::size_t>(max_buf_len)) {
            // TODO: set message
            return Tloat_Error_OutOfBound;
        }
        memcpy(out_name, name.c_str(), name.size());
        out_name[name.size()] = '\0';
        return Tloat_Success;
    } catch (std::exception& e) {
        // TODO: set message
        return Tloat_Error_NotFound;
    }

}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_operator_metadata(
    const Tloat_OperatorId op_id,
    Tloat_OperatorMetadata* out_metadata) {

    try {
        const auto metadata = operator_registry::get_static_instance().
            get_metadata(
                op_id);

        *out_metadata = metadata;
        return Tloat_Success;

    } catch (std::exception& e) {
        // TODO: set message
        return Tloat_Error_NotFound;
    }
}

#ifdef __cplusplus
}
#endif
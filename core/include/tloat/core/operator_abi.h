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

/** @brief Identifier of a registered core operator.
 *  @ingroup tloat_core_abi
 *  @details Obtained from t_abi_operator_register or t_abi_operator_lookup.
 *  The value -1 is the leaf-node sentinel (a leaf has no operator).
 *  @see t_abi_operator_register t_abi_operator_lookup
 */
typedef int32_t Tloat_OperatorId;
/** @brief Opaque forward-declared operator type.
 *  @ingroup tloat_core_abi
 *  @details Declared without a public definition in this header; no
 *  construction, destruction or field access is exposed by the C ABI.
 */
typedef struct Tloat_Operator_ Tloat_Operator;


/** @brief Value struct carrying registered operator metadata.
 *  @ingroup tloat_core_abi
 *  @details Passed by pointer to t_abi_operator_register and written by
 *  t_abi_operator_get_metadata; no destroy function exists.
 *  @see t_abi_operator_register t_abi_operator_get_metadata
 */
typedef struct Tloat_OperatorMetadata_ {
    int32_t version;
    int32_t is_backward_supported;
    int32_t reserved[16];

} Tloat_OperatorMetadata;

/** @brief Register an operator name and its metadata.
 *  @ingroup tloat_core_abi
 *  @param[in] op_name (in-borrowed) Non-null operator name string; copied on
 *  registration.
 *  @param[in] metadata (in-borrowed) Non-null operator metadata; copied on
 *  registration.
 *  @param[out] out_op_id (in-out-mutable) Caller storage receiving the
 *  registered operator ID.
 *  @pre @p op_name != nullptr, @p metadata != nullptr and
 *  @p out_op_id != nullptr.
 *  @post The first registration of a name wins and its ID is stored in
 *  @p *out_op_id.
 *  @return @c Tloat_Success, @c Tloat_Error_InputInvalid, or
 *  @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_operator_register(
    const char* op_name,
    const Tloat_OperatorMetadata* metadata,
    Tloat_OperatorId* out_op_id
    );

/** @brief Look up the operator ID registered for @p op_name.
 *  @ingroup tloat_core_abi
 *  @param[in] op_name (in-borrowed) Non-null operator name to look up.
 *  @param[out] out_op_id (in-out-mutable) Caller storage receiving the
 *  operator ID.
 *  @pre @p op_name != nullptr and @p out_op_id != nullptr.
 *  @return @c Tloat_Success, @c Tloat_Error_InputInvalid,
 *  @c Tloat_Error_Nullptr, or @c Tloat_Error_NotFound.
 *  @see t_abi_operator_register
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_operator_lookup(
    const char* op_name,
    Tloat_OperatorId* out_op_id);

/** @brief Copy the registered name of @p op_id into a caller buffer.
 *  @ingroup tloat_core_abi
 *  @param[in] op_id Registered operator ID to query.
 *  @param[out] out_name (in-out-mutable) Caller buffer receiving the
 *  NUL-terminated operator name.
 *  @param[in] max_buf_len Capacity of @p out_name in bytes; must be positive
 *  and at least `name.size() + 1`.
 *  @pre @p out_name != nullptr and @p max_buf_len > 0.
 *  @post @p out_name holds the NUL-terminated name on success.
 *  @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 *  @c Tloat_Error_InputInvalid, @c Tloat_Error_OutOfBound, or
 *  @c Tloat_Error_NotFound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_operator_get_name(
    Tloat_OperatorId op_id,
    char* out_name,
    int32_t max_buf_len);

/** @brief Copy the registered metadata of @p op_id into caller storage.
 *  @ingroup tloat_core_abi
 *  @param[in] op_id Registered operator ID to query.
 *  @param[out] out_metadata (in-out-mutable) Caller storage receiving the
 *  operator metadata value.
 *  @pre @p out_metadata != nullptr.
 *  @return @c Tloat_Success, @c Tloat_Error_Nullptr, or
 *  @c Tloat_Error_NotFound.
 *  @see t_abi_operator_register
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_operator_get_metadata(
    Tloat_OperatorId op_id,
    Tloat_OperatorMetadata* out_metadata);

#ifdef __cplusplus
}
#endif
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

#include "abi_spec.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int Tloat_OperatorId;
typedef struct Tloat_Operator_ Tloat_Operator;


typedef struct Tloat_OperatorMetadata_ {
    int version;
    int is_backward_supported;
    int rank;
    int type;

    int reserved[16];
} Tloat_OperatorMetadata;

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_register_operator(
    const char* op_name,
    const Tloat_OperatorMetadata* metadata,
    Tloat_OperatorId* out_op_id
    );

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_lookup_operator(
    const char* op_name,
    Tloat_OperatorId* out_op_id);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_operator_name(
    Tloat_OperatorId op_id,
    char* out_name,
    int max_buf_len);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_operator_metadata(
    Tloat_OperatorId op_id,
    Tloat_OperatorMetadata* out_metadata);

#ifdef __cplusplus
}
#endif
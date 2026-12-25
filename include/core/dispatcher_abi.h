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

#include "core/abi_spec.h"
#include "core/datatype_abi.h"
#include "core/device_abi.h"
#include "core/operator_abi.h"
#include "core/tensor_abi.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Tloat_DispatchKey_ {
    Tloat_DataTypeId dtype_id;
    Tloat_DeviceTypeId device_type_id;
    Tloat_OperatorId op_id;
} Tloat_DispatchKey;

typedef Tloat_ReturnCodeT (*Tloat_OpKernelFn)(
    Tloat_Tensor **inputs,
    int n_inputs,
    Tloat_Tensor **outputs,
    int n_outputs,
    void *user_data
);

typedef struct Tloat_Dispatcher_ Tloat_Dispatcher;

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_dispatcher(Tloat_Dispatcher **dispatcher);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_destroy_dispatcher(Tloat_Dispatcher *dispatcher);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_dispatcher_register_kernel(
    Tloat_Dispatcher *dispatcher,
    const Tloat_DispatchKey *key,
    Tloat_OpKernelFn kernel_fn,
    void *user_data
);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_dispatcher_dispatch(
    Tloat_Dispatcher *dispatcher,
    Tloat_OperatorId op_id,
    Tloat_Tensor **inputs,
    int n_inputs,
    Tloat_Tensor **outputs,
    int n_outputs
);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_dispatcher_has_kernel(
    Tloat_Dispatcher *dispatcher,
    const Tloat_DispatchKey *key,
    int *out_has
);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_dispatcher_unregister_kernel(
    Tloat_Dispatcher *dispatcher,
    const Tloat_DispatchKey *key
);

#ifdef __cplusplus
}
#endif

//   Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
//   Licensed under the Apache License, Version 2.0 (the "License");
//   you may not use this file except in compliance with the License.
//   You may obtain a copy of the License at
//
//        https://www.apache.org/licenses/LICENSE-2.0
//
//   Unless required by applicable law or agreed to in writing, software
//   distributed under the License is distributed on an "AS IS" BASIS,
//   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//   See the License for the specific language governing permissions and
//   limitations under the License.
//
//   Contributors:
//   Jason Shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//
//

#pragma once

#include "abi_spec.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Tloat_TensorStride Tloat_TensorStride;

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_tensor_stride(Tloat_TensorStride **stride, int size);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_destroy_tensor_stride(Tloat_TensorStride *stride);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_tensor_stride_from_data(Tloat_TensorStride **stride, int size, const int *strides);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_tensor_stride_ndim(const Tloat_TensorStride *stride, int *out_ndim);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_tensor_stride_data(const Tloat_TensorStride *stride, int *out_strides, int max_size);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_set_tensor_stride_dim(Tloat_TensorStride *stride, int idx, int stride_value);
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_compare_tensor_stride(const Tloat_TensorStride *lhs, const Tloat_TensorStride *rhs, int *out_equal);

#ifdef __cplusplus
}
#endif
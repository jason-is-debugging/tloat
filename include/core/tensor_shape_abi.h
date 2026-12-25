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

    #ifdef __cplusplus
    extern "C" {
    #endif

    typedef struct Tloat_TensorShape_ Tloat_TensorShape;

    Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_tensor_shape(Tloat_TensorShape **shape, int size);
    Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shape_destroy(const Tloat_TensorShape *shape);

    Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_tensor_shape_from_data(Tloat_TensorShape **shape, int size, const int *shapes);
    Tloat_ReturnCodeT TLOAT_CORE_API t_abi_broadcast_tensor_shape(const Tloat_TensorShape *src1, const Tloat_TensorShape *src2, Tloat_TensorShape *dst);

    Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_tensor_shape_dims(const Tloat_TensorShape *shape, int *out_ndim);
    Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_tensor_shape_data(const Tloat_TensorShape *shape, int *out_dims, int max_size);

    Tloat_ReturnCodeT TLOAT_CORE_API t_abi_set_tensor_shape_dim(Tloat_TensorShape *shape, int idx, int dim_value);
    Tloat_ReturnCodeT TLOAT_CORE_API t_abi_compare_tensor_shape(const Tloat_TensorShape *lhs, const Tloat_TensorShape *rhs, int *out_equal);

    #ifdef __cplusplus
    }
    #endif

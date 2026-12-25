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

#include <cstdint>

#include "core/abi_spec.h"
#include "core/datatype_abi.h"
#include "core/device_abi.h"
#include "core/storage_abi.h"
#include "core/tensor_shape_abi.h"
#include "core/tensor_stride_abi.h"

// Tensor ABI: tensor creation/destruction, metadata access and in-place
// metadata mutation only.
//
// Operations that produce a NEW tensor (reshape, view, transpose, permute,
// squeeze, expand, slice, contiguous, clone, cast, ...) are intentionally NOT
// declared here: they are graph nodes executed through the dispatcher. This
// header only exposes operations that keep the same tensor object, so it
// never creates a new one.

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Tloat_Tensor_ Tloat_Tensor;

// ------------------------------ Lifecycle ------------------------------

// Create a tensor over `storage` (borrowed: the tensor takes its own
// reference). `shape` and `stride` are copied; `shape == nullptr` means a
// scalar (ndim 0). The stride defaults to a compact row-major layout derived
// from `shape` when `stride == nullptr`; a non-null `stride` must have the
// same ndim as `shape`. `offset` is an element offset into the storage.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_create(
    Tloat_Tensor** out_tensor,
    const Tloat_Storage* storage,
    const Tloat_TensorShape* shape,
    const Tloat_TensorStride* stride,
    Tloat_DataTypeId dtype,
    uint64_t offset);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_destroy(
    const Tloat_Tensor* tensor);

// ------------------------------ Metadata ------------------------------

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_get_ndim(
    const Tloat_Tensor* tensor,
    int* out_ndim);

// Fill `out_dims` with at most `max_size` entries.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_get_shape(
    const Tloat_Tensor* tensor,
    int* out_dims,
    int max_size);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_get_stride(
    const Tloat_Tensor* tensor,
    int* out_strides,
    int max_size);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_get_dtype(
    const Tloat_Tensor* tensor,
    Tloat_DataTypeId* out_dtype);

// Query the device type id and index backing the tensor storage.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_tensor_device(
    const Tloat_Tensor* tensor,
    Tloat_DeviceTypeId* out_device_type_id,
    int* out_device_index);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_tensor_offset(
    const Tloat_Tensor* tensor,
    uint64_t* out_offset);

// Logical data pointer: storage base + offset * element size.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_tensor_data(
    const Tloat_Tensor* tensor,
    void** out_ptr);

// Number of elements (product of dimensions; 1 for a scalar).
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_get_numel(
    const Tloat_Tensor* tensor,
    uint64_t* out_numel);

// Logical byte size: numel * element size.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_get_nbytes(
    const Tloat_Tensor* tensor,
    uint64_t* out_nbytes);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_is_contiguous(
    const Tloat_Tensor* tensor,
    int* out_contiguous);

// Whether two tensors alias the same underlying storage block.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shares_storage(
    const Tloat_Tensor* lhs,
    const Tloat_Tensor* rhs,
    int* out_shares);

// --------------------------- In-place mutation ---------------------------
// These modify an existing tensor's metadata and never create a tensor.
// Bounds are re-checked with t_abi_validate_tensor after mutation.

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_set_tensor_dim(
    Tloat_Tensor* tensor,
    int idx,
    int dim_value);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_set_tensor_stride(
    Tloat_Tensor* tensor,
    int idx,
    int stride_value);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_set_tensor_offset(
    Tloat_Tensor* tensor,
    uint64_t offset);

// Re-check that shape/stride/offset/dtype still describe a region that fits
// inside the storage.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_validate(
    const Tloat_Tensor* tensor);

#ifdef __cplusplus
}
#endif


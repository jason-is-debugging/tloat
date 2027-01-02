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

/**
 * @brief Opaque tensor stride handle holding a sequence of strides.
 * @ingroup tloat_core_abi
 * @details Destroy with t_abi_tensor_stride_destroy. Stride values may be
 * negative, unlike shape dimensions.
 * @see t_abi_tensor_stride_create, t_abi_tensor_stride_destroy
 */
typedef struct Tloat_TensorStride Tloat_TensorStride;

/**
 * @brief Allocate a zero-initialized tensor stride of `size` entries.
 * @ingroup tloat_core_abi
 * @param[out] stride (out-retained-caller-owned) New stride handle; release
 * with t_abi_tensor_stride_destroy.
 * @param[in] size Number of stride entries; must be non-negative (0 is a
 * valid scalar stride).
 * @pre Non-null `stride`, `size >= 0`.
 * @post On success `*stride` holds `size` zero strides; on failure `*stride`
 * is not assigned.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid or @c Tloat_Error_AllocationFailed.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_stride_create(
    Tloat_TensorStride** stride,
    int64_t size);
/**
 * @brief Release one tensor stride handle.
 * @ingroup tloat_core_abi
 * @param[in,out] stride (in-out-mutable) Handle to release; `nullptr` is a
 * no-op. Do not use the handle after this call.
 * @return @c Tloat_Success.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_stride_destroy(
    Tloat_TensorStride* stride);

/**
 * @brief Allocate a tensor stride initialized from caller values.
 * @ingroup tloat_core_abi
 * @param[out] stride (out-retained-caller-owned) New stride handle; release
 * with t_abi_tensor_stride_destroy.
 * @param[in] size Number of stride entries; must be non-negative.
 * @param[in] strides (in-borrowed) Caller array of `size` strides; may be
 * null only when `size == 0`. Negative values are allowed.
 * @pre Non-null `stride`, `size >= 0`, non-null `strides` when `size > 0`.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid or @c Tloat_Error_AllocationFailed.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_stride_create_from_data(
    Tloat_TensorStride** stride,
    int64_t size,
    const int64_t* strides);

/**
 * @brief Query the number of strides in a tensor stride handle.
 * @ingroup tloat_core_abi
 * @param[in] stride (in-borrowed) Stride handle to inspect.
 * @param[out] out_ndim (in-out-mutable) Caller-provided scalar receiving
 * the stride count.
 * @pre Non-null `stride` and `out_ndim`; ndim must fit in @c int32_t.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_OutOfBound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_stride_get_ndim(
    const Tloat_TensorStride* stride,
    int64_t* out_ndim);
/**
 * @brief Copy stride values into a caller-provided buffer.
 * @ingroup tloat_core_abi
 * @param[in] stride (in-borrowed) Stride handle to inspect.
 * @param[out] out_strides (in-out-mutable) Caller buffer receiving the
 * strides; must hold at least `max_size` ints.
 * @param[in] max_size Buffer capacity in ints; must be positive even for an
 * empty stride handle.
 * @pre Non-null `stride` and `out_strides`, `max_size > 0`,
 * `max_size >= ndim`, and each stride must fit in @c int32_t.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid or @c Tloat_Error_OutOfBound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_stride_get_data(
    const Tloat_TensorStride* stride,
    int64_t* out_strides,
    int64_t max_size);
/**
 * @brief Replace one stride value in place.
 * @ingroup tloat_core_abi
 * @param[in,out] stride (in-out-mutable) Stride handle whose value is
 * modified.
 * @param[in] idx Zero-based stride index.
 * @param[in] stride_value New stride value (may be negative).
 * @pre Non-null `stride` and `0 <= idx < ndim`.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_OutOfBound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_stride_set_dim(
    Tloat_TensorStride* stride,
    int64_t idx,
    int64_t stride_value);
/**
 * @brief Compare two tensor stride handles for equality.
 * @ingroup tloat_core_abi
 * @param[in] lhs (in-borrowed) First stride handle.
 * @param[in] rhs (in-borrowed) Second stride handle.
 * @param[out] out_equal (in-out-mutable) Caller-provided scalar receiving 1
 * if the stride sequences are equal, 0 otherwise.
 * @pre Non-null `lhs`, `rhs` and `out_equal`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_stride_compare(
    const Tloat_TensorStride* lhs,
    const Tloat_TensorStride* rhs,
    int32_t* out_equal);

#ifdef __cplusplus
}
#endif
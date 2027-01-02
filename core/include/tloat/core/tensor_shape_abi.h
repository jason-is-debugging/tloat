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
 * @brief Opaque tensor shape handle holding a sequence of dimensions.
 * @ingroup tloat_core_abi
 * @details Destroy with t_abi_tensor_shape_destroy. Dimensions must be
 * non-negative.
 * @see t_abi_tensor_shape_create, t_abi_tensor_shape_destroy
 */
typedef struct Tloat_TensorShape_ Tloat_TensorShape;

/**
 * @brief Allocate a zero-initialized tensor shape of `size` dimensions.
 * @ingroup tloat_core_abi
 * @param[out] shape (out-retained-caller-owned) New shape handle;
 * release with t_abi_tensor_shape_destroy.
 * @param[in] size Number of dimensions; must be non-negative (0 is a
 * valid scalar shape).
 * @pre Non-null `shape`, `size >= 0`.
 * @post On success `*shape` holds `size` zero dimensions; on failure
 * `*shape` is not assigned.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid or @c Tloat_Error_AllocationFailed.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_shape_create(
    Tloat_TensorShape** shape,
    int64_t size);
/**
 * @brief Release one tensor shape handle.
 * @ingroup tloat_core_abi
 * @param[in,out] shape (in-out-mutable) Handle to release; `nullptr` is
 * a no-op. Do not use the handle after this call.
 * @return @c Tloat_Success.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_shape_destroy(
    const Tloat_TensorShape* shape);

/**
 * @brief Allocate a tensor shape initialized from caller dimensions.
 * @ingroup tloat_core_abi
 * @param[out] shape (out-retained-caller-owned) New shape handle;
 * release with t_abi_tensor_shape_destroy.
 * @param[in] size Number of dimensions; must be non-negative.
 * @param[in] shapes (in-borrowed) Caller array of `size` non-negative
 * dimensions; may be null only when `size == 0`.
 * @pre Non-null `shape`, `size >= 0`, non-null `shapes` when
 * `size > 0`, and every `shapes[i] >= 0`.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid or @c Tloat_Error_AllocationFailed.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_shape_create_from_data(
    Tloat_TensorShape** shape,
    int64_t size,
    const int64_t* shapes);
/**
 * @brief Broadcast two shapes into a caller-provided destination shape.
 * @ingroup tloat_core_abi
 * @details NumPy-style broadcasting of `src1` and `src2` into `dst`.
 * Dimensions are aligned from the trailing side; a dimension of 1 (or
 * a missing one) is expanded to the other operand's size, otherwise the
 * two dimensions must match. `dst` is only modified on success.
 * @param[in] src1 (in-borrowed) First source shape.
 * @param[in] src2 (in-borrowed) Second source shape.
 * @param[in,out] dst (in-out-mutable) Caller-provided destination shape
 * overwritten with the broadcast result.
 * @pre Non-null `src1`, `src2` and `dst`; shapes must be broadcast
 * compatible.
 * @post On failure `dst` is left unchanged; on success `dst` holds the
 * broadcast dimensions.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_TensorShapeMismatch or @c Tloat_Error_AllocationFailed.
 * @see t_abi_tensor_shape_compare
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_shape_broadcast(
    const Tloat_TensorShape* src1,
    const Tloat_TensorShape* src2,
    Tloat_TensorShape* dst);
/**
 * @brief Query the number of dimensions of a tensor shape.
 * @ingroup tloat_core_abi
 * @param[in] shape (in-borrowed) Shape to inspect.
 * @param[out] out_ndim (in-out-mutable) Caller-provided scalar receiving
 * the dimension count.
 * @pre Non-null `shape` and `out_ndim`; ndim must fit in @c int32_t.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_OutOfBound.
 */

TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_shape_get_ndim(
    const Tloat_TensorShape* shape,
    int64_t* out_ndim);
/**
 * @brief Copy shape dimensions into a caller-provided buffer.
 * @ingroup tloat_core_abi
 * @param[in] shape (in-borrowed) Shape to inspect.
 * @param[out] out_dims (in-out-mutable) Caller buffer receiving the
 * dimensions; must hold at least `max_size` ints.
 * @param[in] max_size Buffer capacity in ints; must be positive even
 * for an empty shape.
 * @pre Non-null `shape` and `out_dims`, `max_size > 0`,
 * `max_size >= ndim`, and each dimension must fit in @c int32_t.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid or @c Tloat_Error_OutOfBound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_shape_get_data(
    const Tloat_TensorShape* shape,
    int64_t* out_dims,
    int64_t max_size);
/**
 * @brief Replace one dimension of a tensor shape in place.
 * @ingroup tloat_core_abi
 * @param[in,out] shape (in-out-mutable) Shape whose dimension is
 * modified.
 * @param[in] idx Zero-based dimension index.
 * @param[in] dim_value New dimension value; must be non-negative.
 * @pre Non-null `shape`, `0 <= idx < ndim`, `dim_value >= 0`.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_OutOfBound or @c Tloat_Error_InputInvalid.
 */

TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_shape_set_dim(
    Tloat_TensorShape* shape,
    int64_t idx,
    int64_t dim_value);
/**
 * @brief Compare two tensor shapes for equality.
 * @ingroup tloat_core_abi
 * @param[in] lhs (in-borrowed) First shape.
 * @param[in] rhs (in-borrowed) Second shape.
 * @param[out] out_equal (in-out-mutable) Caller-provided scalar
 * receiving 1 if the dimension sequences are equal, 0 otherwise.
 * @pre Non-null `lhs`, `rhs` and `out_equal`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_shape_compare(
    const Tloat_TensorShape* lhs,
    const Tloat_TensorShape* rhs,
    int32_t* out_equal);

#ifdef __cplusplus
}
#endif
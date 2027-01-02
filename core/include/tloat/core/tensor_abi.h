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

#include <stdint.h>

#include "tloat/core/abi_spec.h"
#include "tloat/core/datatype_abi.h"
#include "tloat/core/device_abi.h"
#include "tloat/core/storage_abi.h"
#include "tloat/core/tensor_shape_abi.h"
#include "tloat/core/tensor_stride_abi.h"

/**
 * @details Tensor ABI: tensor creation/copy/destruction, metadata access and
 * in-place metadata mutation only.
 *
 * Operations that produce a NEW tensor by transforming its data (reshape,
 * view, transpose, permute, squeeze, expand, slice, contiguous, clone, cast,
 * ...) are intentionally NOT declared here: they are graph nodes executed
 * through the dispatcher. `t_abi_tensor_copy` duplicates a tensor handle with
 * the same metadata and a shared reference to the same storage block; it
 * does not allocate new storage or copy tensor data.
 */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Opaque tensor handle describing a region of a shared storage block.
 * @ingroup tloat_core_abi
 * @details Destroy with t_abi_tensor_destroy. A tensor holds its own
 * reference to an owning storage block, so multiple tensors can share one
 * block and outlive each other. A view storage handle does not add a
 * reference.
 * @see t_abi_tensor_create, t_abi_tensor_destroy
 */
typedef struct Tloat_Tensor_ Tloat_Tensor;

// ------------------------------ Lifecycle ------------------------------

/**
 * @brief Create a tensor over an existing storage block.
 * @ingroup tloat_core_abi
 * @details `shape` and `stride` are copied; `shape == nullptr` means a
 * scalar (ndim 0). The stride defaults to a compact row-major layout derived
 * from `shape` when `stride == nullptr`; a non-null `stride` must have the
 * same ndim as `shape`. `offset` is an element offset into the storage.
 * When `storage` is an owning handle, the created tensor takes its own
 * reference on the storage block.
 * @param[out] out_tensor (out-retained-caller-owned) New tensor handle;
 * release with t_abi_tensor_destroy.
 * @param[in] storage (in-borrowed) Source owning storage handle (not one
 * created by t_abi_storage_create_view); copy construction adds a separate
 * block reference, so the caller may destroy this handle afterwards.
 * @param[in] shape (in-borrowed) Optional shape (null means scalar, ndim 0).
 * @param[in] stride (in-borrowed) Optional stride; null selects compact
 * row-major strides derived from `shape`.
 * @param[in] dtype Registered @c Tloat_DataTypeId of each element.
 * @param[in] offset Element offset into `storage`.
 * @pre Non-null `out_tensor` and `storage`; `storage` must be an owning
 * handle, not a view; `dtype` must be registered; `offset >= 0`;
 * if `stride != nullptr`, its ndim must match `shape`.
 * @post On success `*out_tensor` is a validated tensor holding a separate
 * shared reference on `storage`'s block when `storage` is an owning handle;
 * on failure `*out_tensor` is not assigned.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid (negative `offset`),
 * @c Tloat_Error_OutOfBound, @c Tloat_Error_TensorShapeMismatch,
 * @c Tloat_Error_NotFound or @c Tloat_Error_AllocationFailed.
 * @note `Tloat_Storage` input is in-borrowed: for an owning `storage` the
 * tensor takes its own reference, so destroying the caller's handle leaves
 * the tensor valid.
 * @warning If `storage` is a view handle, no reference is added; keep its
 * owning handle alive for the lifetime of the tensor.
 * @see t_abi_tensor_destroy, t_abi_tensor_validate
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_create(
    Tloat_Tensor** out_tensor,
    const Tloat_Storage* storage,
    const Tloat_TensorShape* shape,
    const Tloat_TensorStride* stride,
    Tloat_DataTypeId dtype,
    int64_t offset);

/**
 * @brief Release one tensor handle and its storage block reference.
 * @ingroup tloat_core_abi
 * @param[in,out] tensor (in-out-mutable) Handle to release; `nullptr` is a
 * no-op. Do not use the handle after this call.
 * @post The tensor is deleted and its shared storage reference may be released.
 * @return @c Tloat_Success.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_destroy(
    const Tloat_Tensor* tensor);

/**
 * @brief Copy a tensor handle, sharing the same storage block.
 * @ingroup tloat_core_abi
 * @details Allocates a new `Tloat_Tensor` with copies of `src`'s metadata and
 * a separate owning reference to `src`'s storage block. The two tensors share
 * the same underlying data; destroying either leaves the other valid. Does
 * not copy storage bytes.
 * @param[in] src (in-borrowed) Tensor handle to copy; `nullptr` is rejected.
 * @param[out] out_tensor (out-retained-caller-owned) New tensor handle;
 * release with t_abi_tensor_destroy. On failure `*out_tensor` is not
 * assigned.
 * @pre Non-null `src` and `out_tensor`. If `src` holds a view storage
 * handle, the view's owning storage handle must outlive the copy.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_Internal (missing storage block), or
 * @c Tloat_Error_AllocationFailed.
 * @see t_abi_tensor_create, t_abi_tensor_destroy
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_copy(
    Tloat_Tensor** out_tensor,
    const Tloat_Tensor* src);

// ------------------------------ Metadata ------------------------------

/**
 * @brief Query the number of dimensions of a tensor.
 * @ingroup tloat_core_abi
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_ndim (in-out-mutable) Caller-provided scalar receiving the
 * dimension count (0 for a scalar tensor).
 * @pre Non-null `tensor` and `out_ndim`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_ndim(
    const Tloat_Tensor* tensor,
    int64_t* out_ndim);

/**
 * @brief Copy the tensor dimensions into a caller-provided buffer.
 * @ingroup tloat_core_abi
 * @details Fill `out_dims` with at most `max_size` entries.
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_dims (in-out-mutable) Caller buffer receiving the shape;
 * must hold at least `max_size` ints.
 * @param[in] max_size Buffer capacity in ints; must be positive even for a
 * scalar tensor.
 * @pre Non-null `tensor` and `out_dims`, `max_size > 0`, and
 * `max_size >= ndim`; each dimension must fit in @c int32_t.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid or @c Tloat_Error_OutOfBound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_shape(
    const Tloat_Tensor* tensor,
    int64_t* out_dims,
    int64_t max_size);

/**
 * @brief Copy the tensor strides into a caller-provided buffer.
 * @ingroup tloat_core_abi
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_strides (in-out-mutable) Caller buffer receiving the
 * strides; must hold at least `max_size` ints.
 * @param[in] max_size Buffer capacity in ints; must be positive even for a
 * scalar tensor.
 * @pre Non-null `tensor` and `out_strides`, `max_size > 0`, and
 * `max_size >= ndim`; each stride must fit in @c int32_t.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid or @c Tloat_Error_OutOfBound.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_stride(
    const Tloat_Tensor* tensor,
    int32_t* out_strides,
    int32_t max_size);

/**
 * @brief Query the registered datatype id of a tensor's elements.
 * @ingroup tloat_core_abi
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_dtype (in-out-mutable) Caller-provided scalar receiving the
 * @c Tloat_DataTypeId.
 * @pre Non-null `tensor` and `out_dtype`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_dtype(
    const Tloat_Tensor* tensor,
    Tloat_DataTypeId* out_dtype);

/**
 * @brief Query the device type id and index backing the tensor storage.
 * @ingroup tloat_core_abi
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_device_type_id (in-out-mutable) Caller-provided scalar
 * receiving the storage's @c Tloat_DeviceTypeId.
 * @param[out] out_device_index (in-out-mutable) Caller-provided scalar
 * receiving the storage's device index.
 * @pre Non-null `tensor`, `out_device_type_id` and `out_device_index`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_device(
    const Tloat_Tensor* tensor,
    Tloat_DeviceTypeId* out_device_type_id,
    int32_t* out_device_index);

/**
 * @brief Query the tensor's element offset into its storage.
 * @ingroup tloat_core_abi
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_offset (in-out-mutable) Caller-provided scalar receiving
 * the element offset.
 * @pre Non-null `tensor` and `out_offset`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_offset(
    const Tloat_Tensor* tensor,
    int64_t* out_offset);

/**
 * @brief Copy bytes from host memory into a tensor at an element offset.
 * @ingroup tloat_core_abi
 * @details The actual byte offset in storage is
 * `(tensor->offset + dst_element_offset) * element_size`. The copy is a raw
 * byte copy of `nbytes` bytes starting there; it does not interpret strides
 * or shape. Use t_abi_tensor_validate after mutating tensor metadata.
 * @param[in,out] dst (in-out-mutable) Destination tensor.
 * @param[in] host_ptr (in-borrowed) Host source buffer; must hold at least
 * `nbytes` bytes when `nbytes > 0`.
 * @param[in] dst_element_offset Element offset relative to the tensor's
 * logical data pointer (may be negative only if the resulting storage
 * element offset is non-negative).
 * @param[in] nbytes Number of bytes to copy.
 * @pre Non-null `dst` and `host_ptr`; `nbytes >= 0`; `dst`'s dtype must be
 * registered; the resulting byte range must stay inside the storage block.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid (negative `nbytes`),
 * @c Tloat_Error_Internal (no underlying storage block),
 * @c Tloat_Error_NotFound (unregistered dtype) or
 * @c Tloat_Error_OutOfBound (overflow or range exceeds storage).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_copy_from_host_at(
    const Tloat_Tensor* dst,
    const void* host_ptr,
    int64_t dst_element_offset,
    int64_t nbytes);

/**
 * @brief Copy bytes from a tensor into host memory from an element offset.
 * @ingroup tloat_core_abi
 * @details The actual byte offset in storage is
 * `(tensor->offset + src_element_offset) * element_size`. The copy is a raw
 * byte copy of `nbytes` bytes starting there; it does not interpret strides
 * or shape. Use t_abi_tensor_validate after mutating tensor metadata.
 * @param[in] src (in-borrowed) Source tensor.
 * @param[out] host_ptr (in-out-mutable) Caller-provided host buffer receiving
 * the bytes; must hold at least `nbytes` bytes when `nbytes > 0`.
 * @param[in] src_element_offset Element offset relative to the tensor's
 * logical data pointer.
 * @param[in] nbytes Number of bytes to copy.
 * @pre Non-null `src` and `host_ptr`; `nbytes >= 0`; `src`'s dtype must be
 * registered; the resulting byte range must stay inside the storage block.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid (negative `nbytes`),
 * @c Tloat_Error_Internal (no underlying storage block),
 * @c Tloat_Error_NotFound (unregistered dtype) or
 * @c Tloat_Error_OutOfBound (overflow or range exceeds storage).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_copy_to_host_at(
    const Tloat_Tensor* src,
    void* host_ptr,
    int64_t src_element_offset,
    int64_t nbytes);

/**
 * @brief Compute the logical data pointer of a tensor.
 * @ingroup tloat_core_abi
 * @details Logical data pointer: storage base + offset * element size.
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_ptr (out-borrowed-view) Aliases the block memory bound to
 * `tensor` and its owning storage handle(s); valid until the last owning
 * handle is destroyed or `tensor`'s offset changes. Do not free it.
 * @pre Non-null `tensor` and `out_ptr`.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_Internal (no underlying storage) or
 * @c Tloat_Error_NotFound (unregistered dtype).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_data(
    const Tloat_Tensor* tensor,
    void** out_ptr);

/**
 * @brief Compute the number of elements in a tensor.
 * @ingroup tloat_core_abi
 * @details Number of elements (product of dimensions; 1 for a scalar).
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_numel (in-out-mutable) Caller-provided scalar receiving
 * the element count.
 * @pre Non-null `tensor` and `out_numel`.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_OutOfBound (overflow or negative dimension).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_numel(
    const Tloat_Tensor* tensor,
    int64_t* out_numel);

/**
 * @brief Compute the logical byte size of a tensor.
 * @ingroup tloat_core_abi
 * @details Logical byte size: numel * element size.
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_nbytes (in-out-mutable) Caller-provided scalar receiving
 * the byte size.
 * @pre Non-null `tensor` and `out_nbytes`.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_NotFound (unregistered dtype) or
 * @c Tloat_Error_OutOfBound (overflow or negative dimension).
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_nbytes(
    const Tloat_Tensor* tensor,
    int64_t* out_nbytes);

/**
 * @brief Check whether the tensor layout is contiguous.
 * @ingroup tloat_core_abi
 * @param[in] tensor (in-borrowed) Tensor to inspect.
 * @param[out] out_contiguous (in-out-mutable) Caller-provided scalar
 * receiving 1 if contiguous, 0 otherwise.
 * @pre Non-null `tensor` and `out_contiguous`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_is_contiguous(
    const Tloat_Tensor* tensor,
    int32_t* out_contiguous);

/**
 * @brief Check whether two tensors alias the same underlying storage block.
 * @ingroup tloat_core_abi
 * @param[in] lhs (in-borrowed) First tensor.
 * @param[in] rhs (in-borrowed) Second tensor.
 * @param[out] out_shares (in-out-mutable) Caller-provided scalar receiving
 * 1 if both tensors reference the same block, 0 otherwise.
 * @pre Non-null `lhs`, `rhs` and `out_shares`.
 * @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_shares_storage(
    const Tloat_Tensor* lhs,
    const Tloat_Tensor* rhs,
    int32_t* out_shares);

/**
 * @details In-place mutation: these functions modify an existing tensor's
 * metadata and never create a tensor. Bounds are not rechecked
 * automatically; call t_abi_tensor_validate explicitly after mutation.
 */

/**
 * @brief Replace one dimension of a tensor in place.
 * @ingroup tloat_core_abi
 * @param[in,out] tensor (in-out-mutable) Tensor whose dimension is modified.
 * @param[in] idx Zero-based dimension index.
 * @param[in] dim_value New dimension value; must be non-negative.
 * @pre Non-null `tensor`, `0 <= idx < ndim`, `dim_value >= 0`.
 * @post `tensor`'s `idx`-th dimension is updated; bounds are not rechecked
 * automatically.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_OutOfBound or @c Tloat_Error_InputInvalid.
 * @note Call t_abi_tensor_validate explicitly after mutation to re-check
 * shape/stride/offset against the storage.
 * @see t_abi_tensor_validate
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_set_dim(
    Tloat_Tensor* tensor,
    int32_t idx,
    int32_t dim_value);

/**
 * @brief Replace one stride of a tensor in place.
 * @ingroup tloat_core_abi
 * @param[in,out] tensor (in-out-mutable) Tensor whose stride is modified.
 * @param[in] idx Zero-based stride index.
 * @param[in] stride_value New stride value (may be negative).
 * @pre Non-null `tensor` and `0 <= idx < ndim`.
 * @post `tensor`'s `idx`-th stride is updated; bounds are not rechecked
 * automatically.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr or
 * @c Tloat_Error_OutOfBound.
 * @note Call t_abi_tensor_validate explicitly after mutation to re-check
 * shape/stride/offset against the storage.
 * @see t_abi_tensor_validate
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_set_stride(
    Tloat_Tensor* tensor,
    int32_t idx,
    int32_t stride_value);

/**
 * @brief Replace the element offset of a tensor in place.
 * @ingroup tloat_core_abi
 * @param[in,out] tensor (in-out-mutable) Tensor whose offset is modified.
 * @param[in] offset New element offset into the storage.
 * @pre Non-null `tensor` and `offset >= 0`.
 * @post `tensor`'s offset is updated; bounds are not rechecked automatically
 * and any prior t_abi_tensor_get_data pointer no longer reflects the logical
 * data position.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_InputInvalid (negative `offset`) or
 * @c Tloat_Error_OutOfBound.
 * @note Call t_abi_tensor_validate explicitly after mutation to re-check
 * shape/stride/offset against the storage.
 * @see t_abi_tensor_validate
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_set_offset(
    Tloat_Tensor* tensor,
    int64_t offset);

/**
 * @brief Produce a storage view handle aliasing the tensor's storage.
 * @ingroup tloat_core_abi
 * @param[in] tensor (in-borrowed) Tensor whose storage is inspected.
 * @param[out] dst (out-borrowed-view) Newly allocated `Tloat_Storage` view
 *  handle; does not increment the underlying block refcount. Destroy with
 *  t_abi_storage_destroy. On failure `*dst` is not assigned.
 * @pre Non-null `tensor` and `dst`.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_Internal (missing storage block), or
 * @c Tloat_Error_AllocationFailed.
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_get_storage(
    const Tloat_Tensor* tensor,
    Tloat_Storage** dst);
/**
 * @brief Re-check that shape/stride/offset/dtype fit inside the storage.
 * @ingroup tloat_core_abi
 * @details Re-check that shape/stride/offset/dtype still describe a region
 * that fits inside the storage.
 * @param[in] tensor (in-borrowed) Tensor to validate.
 * @pre Non-null `tensor`.
 * @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 * @c Tloat_Error_NotFound (unregistered dtype),
 * @c Tloat_Error_TensorShapeMismatch (shape/stride ndim differ) or
 * @c Tloat_Error_OutOfBound (negative or overflowing element range, or
 * region exceeding storage byte size).
 * @note In-place metadata setters do not revalidate automatically; callers
 * must invoke t_abi_tensor_validate explicitly after mutation.
 * @see t_abi_tensor_set_dim, t_abi_tensor_set_stride, t_abi_tensor_set_offset
 */
TloatM_core_abi Tloat_ReturnCodeT t_abi_tensor_validate(
    const Tloat_Tensor* tensor);


#ifdef __cplusplus
}
#endif
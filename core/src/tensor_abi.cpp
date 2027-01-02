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


#include "tloat/core/tensor_abi.h"

#include <cstdint>
#include <limits>
#include <new>
#include <vector>

#include "internal/include/tensor_impl.h"
#include "internal/include/tensor_shape_impl.h"
#include "internal/include/tensor_stride_impl.h"
#include "internal/include/utils/error.h"

// ------------------------------ helpers ------------------------------

namespace {

using tloat::core::utils::set_error;
using tloat::core::utils::fits_in_int;

// Element byte size looked up from the datatype registry.
bool element_size_of(const Tloat_DataTypeId dtype, int32_t& out_bytes) {
    return t_abi_datatype_get_bytes(dtype, &out_bytes) == Tloat_Success &&
        out_bytes > 0;
}

// Number of elements, with overflow detection.
bool numel_of(const std::vector<std::int64_t>& dims, std::int64_t& out_numel) {
    std::int64_t numel = 1;
    for (const auto dim : dims) {
        if (dim < 0) {
            return false;
        }
        if (dim != 0 &&
            numel > std::numeric_limits<std::int64_t>::max() / dim) {
            return false;
        }
        numel *= dim;
    }
    out_numel = numel;
    return true;
}

// Bounding element range touched by (offset, dims, strides).
bool element_range_of(const Tloat_Tensor& tensor,
                      std::int64_t& out_min,
                      std::int64_t& out_max) {
    std::int64_t min_offset = tensor.offset;
    std::int64_t max_offset = tensor.offset;
    for (std::size_t i = 0; i < tensor.dims.size(); ++i) {
        if (tensor.dims[i] <= 0) {
            continue;
        }
        if (const auto span = (tensor.dims[i] - 1) * tensor.strides[i];
            span >= 0) {
            if (max_offset > std::numeric_limits<std::int64_t>::max() - span) {
                return false;
            }
            max_offset += span;
        } else {
            if (min_offset < std::numeric_limits<std::int64_t>::min() - span) {
                return false;
            }
            min_offset += span;
        }
    }
    out_min = min_offset;
    out_max = max_offset;
    return true;
}

bool is_contiguous_impl(const Tloat_Tensor& tensor) {
    std::int64_t expected = 1;
    for (std::size_t i = tensor.dims.size(); i-- > 0;) {
        if (tensor.dims[i] == 1) {
            continue; // a singleton dimension never affects contiguity
        }
        if (tensor.dims[i] == 0) {
            return true; // empty tensor: no element to visit
        }
        if (tensor.strides[i] != expected) {
            return false;
        }
        expected *= tensor.dims[i];
    }
    return true;
}

// Check the tensor metadata still describes a region inside the storage.
Tloat_ReturnCodeT validate_impl(const Tloat_Tensor& tensor) {
    int32_t element_size = 0;
    if (!element_size_of(tensor.dtype, element_size)) {
        set_error("the tensor dtype is not registered");
        return Tloat_Error_NotFound;
    }
    if (tensor.dims.size() != tensor.strides.size()) {
        set_error(
            "the tensor shape and stride have different dimensions");
        return Tloat_Error_TensorShapeMismatch;
    }

    std::int64_t min_offset = 0;
    std::int64_t max_offset = 0;
    if (!element_range_of(tensor, min_offset, max_offset)) {
        set_error("the tensor element range overflows");
        return Tloat_Error_OutOfBound;
    }
    if (min_offset < 0) {
        set_error("the tensor offset is negative");
        return Tloat_Error_OutOfBound;
    }

    const auto storage_elements =
        tensor.storage.size() / element_size;
    if (max_offset >= storage_elements) {
        set_error("the tensor region exceeds the storage byte size");
        return Tloat_Error_OutOfBound;
    }
    return Tloat_Success;
}

// Resolve the byte offset of (tensor->offset + element_offset), verifying
// the resulting range against the storage size without signed overflow.
Tloat_ReturnCodeT tensor_byte_range_of(const Tloat_Tensor& tensor,
                                       const std::int64_t element_offset,
                                       const std::int64_t nbytes,
                                       std::int64_t& out_byte_offset) {
    if (tensor.storage.block == nullptr) {
        set_error("the tensor has no underlying storage block");
        return Tloat_Error_Internal;
    }
    int32_t element_size = 0;
    if (!element_size_of(tensor.dtype, element_size)) {
        set_error("the tensor dtype is not registered");
        return Tloat_Error_NotFound;
    }
    if (nbytes < 0) {
        set_error("the host copy size must not be negative");
        return Tloat_Error_InputInvalid;
    }
    if (element_offset >= 0 &&
        tensor.offset > std::numeric_limits<std::int64_t>::max() -
            element_offset) {
        set_error("the tensor element offset overflows");
        return Tloat_Error_OutOfBound;
    }
    const std::int64_t total_elements = tensor.offset + element_offset;
    if (total_elements < 0) {
        set_error("the resulting tensor element offset is negative");
        return Tloat_Error_OutOfBound;
    }
    if (total_elements >
        std::numeric_limits<std::int64_t>::max() / element_size) {
        set_error("the tensor byte offset overflows");
        return Tloat_Error_OutOfBound;
    }
    const std::int64_t byte_offset = total_elements * element_size;
    if (byte_offset > tensor.storage.size() ||
        nbytes > tensor.storage.size() - byte_offset) {
        set_error("the tensor copy range exceeds the storage byte size");
        return Tloat_Error_OutOfBound;
    }
    out_byte_offset = byte_offset;
    return Tloat_Success;
}

} // namespace

#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------ Lifecycle ------------------------------

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_create(
    Tloat_Tensor** out_tensor,
    const Tloat_Storage* storage,
    const Tloat_TensorShape* shape,
    const Tloat_TensorStride* stride,
    const Tloat_DataTypeId dtype,
    const std::int64_t offset) {
    if (out_tensor == nullptr) {
        set_error("the output tensor of creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (storage == nullptr) {
        set_error("the storage of tensor creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (offset < 0) {
        set_error("the tensor offset must not be negative");
        return Tloat_Error_InputInvalid;
    }

    std::vector<std::int64_t> dims;
    if (shape != nullptr) {
        dims = shape->dims;
    }

    std::vector<std::int64_t> strides;
    if (stride != nullptr) {
        strides = stride->strides;
        if (strides.size() != dims.size()) {
            set_error(
                "the tensor shape and stride have different dimensions");
            return Tloat_Error_TensorShapeMismatch;
        }
    } else {
        // Compact row-major strides.
        strides.assign(dims.size(), 1);
        for (std::size_t i = dims.size(); i-- > 1;) {
            strides[i - 1] = strides[i] * dims[i];
        }
    }

    try {
        auto* tensor = new Tloat_Tensor();
        tensor->storage = *storage; // takes its own reference
        tensor->dims = std::move(dims);
        tensor->strides = std::move(strides);
        tensor->dtype = dtype;
        tensor->offset = offset;

        if (const auto code = validate_impl(*tensor); code != Tloat_Success) {
            delete tensor;
            return code;
        }
        *out_tensor = tensor;
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate tensor");
        return Tloat_Error_AllocationFailed;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_destroy(
    const Tloat_Tensor* tensor) {
    delete tensor;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_copy(
    Tloat_Tensor** out_tensor,
    const Tloat_Tensor* src) {
    if (out_tensor == nullptr || src == nullptr) {
        set_error("null tensor while copying tensor");
        return Tloat_Error_Nullptr;
    }
    if (src->storage.block == nullptr) {
        set_error("the source tensor has no underlying storage block");
        return Tloat_Error_Internal;
    }
    try {
        auto* copy = new Tloat_Tensor(*src);
        *out_tensor = copy;
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate tensor copy");
        return Tloat_Error_AllocationFailed;
    }
}

// ------------------------------ Metadata ------------------------------

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_ndim(
    const Tloat_Tensor* tensor,
    int64_t* out_ndim) {
    if (tensor == nullptr || out_ndim == nullptr) {
        set_error("null tensor or null output pointer while getting ndim");
        return Tloat_Error_Nullptr;
    }
    *out_ndim = static_cast<int32_t>(tensor->dims.size());
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_shape(
    const Tloat_Tensor* tensor,
    std::int64_t* out_dims,
    int64_t max_size) {
    if (tensor == nullptr) {
        set_error("the tensor to read is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (out_dims == nullptr) {
        set_error("the output dimensions of tensor are nullptr");
        return Tloat_Error_Nullptr;
    }
    if (max_size <= 0) {
        set_error("the output dimensions buffer size must be positive");
        return Tloat_Error_InputInvalid;
    }
    if (tensor->dims.size() > static_cast<std::size_t>(max_size)) {
        set_error("the output dimensions buffer is too small");
        return Tloat_Error_OutOfBound;
    }
    for (std::size_t i = 0; i < tensor->dims.size(); ++i) {
        if (tensor->dims[i] < std::numeric_limits<int32_t>::min() ||
            tensor->dims[i] > std::numeric_limits<int32_t>::max()) {
            set_error("a tensor dimension overflows int32_t");
            return Tloat_Error_OutOfBound;
        }
        out_dims[i] = static_cast<int32_t>(tensor->dims[i]);
    }
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_stride(
    const Tloat_Tensor* tensor,
    int32_t* out_strides,
    const int32_t max_size) {
    if (tensor == nullptr) {
        set_error("the tensor to read is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (out_strides == nullptr) {
        set_error("the output strides of tensor are nullptr");
        return Tloat_Error_Nullptr;
    }
    if (max_size <= 0) {
        set_error("the output strides buffer size must be positive");
        return Tloat_Error_InputInvalid;
    }
    if (tensor->strides.size() > static_cast<std::size_t>(max_size)) {
        set_error("the output strides buffer is too small");
        return Tloat_Error_OutOfBound;
    }
    for (std::size_t i = 0; i < tensor->strides.size(); ++i) {
        if (tensor->strides[i] < std::numeric_limits<int32_t>::min() ||
            tensor->strides[i] > std::numeric_limits<int32_t>::max()) {
            set_error("a tensor stride overflows int32_t");
            return Tloat_Error_OutOfBound;
        }
        out_strides[i] = static_cast<int32_t>(tensor->strides[i]);
    }
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_dtype(
    const Tloat_Tensor* tensor,
    Tloat_DataTypeId* out_dtype) {
    if (tensor == nullptr || out_dtype == nullptr) {
        set_error("null tensor or null output pointer while getting dtype");
        return Tloat_Error_Nullptr;
    }
    *out_dtype = tensor->dtype;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_device(
    const Tloat_Tensor* tensor,
    Tloat_DeviceTypeId* out_device_type_id,
    int32_t* out_device_index) {
    if (tensor == nullptr || out_device_type_id == nullptr ||
        out_device_index == nullptr) {
        set_error("null tensor or null output pointer while getting device");
        return Tloat_Error_Nullptr;
    }
    const auto device = tensor->storage.device();
    *out_device_type_id = device.device_type_id;
    *out_device_index = device.device_index;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_offset(
    const Tloat_Tensor* tensor,
    std::int64_t* out_offset) {
    if (tensor == nullptr || out_offset == nullptr) {
        set_error("null tensor or null output pointer while getting offset");
        return Tloat_Error_Nullptr;
    }
    *out_offset = tensor->offset;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_data(
    const Tloat_Tensor* tensor,
    void** out_ptr) {
    if (tensor == nullptr || out_ptr == nullptr) {
        set_error("null tensor or null output pointer while getting data");
        return Tloat_Error_Nullptr;
    }
    auto* data = tensor->storage.data();
    if (data == nullptr) {
        set_error("the tensor has no underlying storage");
        return Tloat_Error_Internal;
    }
    int32_t element_size = 0;
    if (!element_size_of(tensor->dtype, element_size)) {
        set_error("the tensor dtype is not registered");
        return Tloat_Error_NotFound;
    }
    *out_ptr = data + tensor->offset * element_size;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_copy_from_host_at(
    const Tloat_Tensor* dst,
    const void* host_ptr,
    const std::int64_t dst_element_offset,
    const std::int64_t nbytes) {
    if (dst == nullptr || host_ptr == nullptr) {
        set_error("null tensor or null host pointer while copying from host");
        return Tloat_Error_Nullptr;
    }
    std::int64_t byte_offset = 0;
    if (const auto code = tensor_byte_range_of(*dst,
                                               dst_element_offset,
                                               nbytes,
                                               byte_offset);
        code != Tloat_Success) {
        return code;
    }
    if (nbytes > 0) {
        std::memcpy(dst->storage.data() + byte_offset,
                    host_ptr,
                    static_cast<std::size_t>(nbytes));
    }
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_copy_to_host_at(
    const Tloat_Tensor* src,
    void* host_ptr,
    const std::int64_t src_element_offset,
    const std::int64_t nbytes) {
    if (src == nullptr || host_ptr == nullptr) {
        set_error("null tensor or null host pointer while copying to host");
        return Tloat_Error_Nullptr;
    }
    std::int64_t byte_offset = 0;
    if (const auto code = tensor_byte_range_of(*src,
                                               src_element_offset,
                                               nbytes,
                                               byte_offset);
        code != Tloat_Success) {
        return code;
    }
    if (nbytes > 0) {
        std::memcpy(host_ptr,
                    src->storage.data() + byte_offset,
                    static_cast<std::size_t>(nbytes));
    }
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_numel(
    const Tloat_Tensor* tensor,
    int64_t* out_numel) {
    if (tensor == nullptr || out_numel == nullptr) {
        set_error("null tensor or null output pointer while getting numel");
        return Tloat_Error_Nullptr;
    }
    if (!numel_of(tensor->dims, *out_numel)) {
        set_error("the tensor numel overflows");
        return Tloat_Error_OutOfBound;
    }
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_nbytes(
    const Tloat_Tensor* tensor,
    std::int64_t* out_nbytes) {
    if (tensor == nullptr || out_nbytes == nullptr) {
        set_error("null tensor or null output pointer while getting nbytes");
        return Tloat_Error_Nullptr;
    }
    int32_t element_size = 0;
    if (!element_size_of(tensor->dtype, element_size)) {
        set_error("the tensor dtype is not registered");
        return Tloat_Error_NotFound;
    }
    std::int64_t numel = 0;
    if (!numel_of(tensor->dims, numel)) {
        set_error("the tensor numel overflows");
        return Tloat_Error_OutOfBound;
    }
    const auto bytes = static_cast<std::int64_t>(element_size);
    if (numel > std::numeric_limits<std::int64_t>::max() / bytes) {
        set_error("the tensor byte size overflows");
        return Tloat_Error_OutOfBound;
    }
    *out_nbytes = numel * bytes;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_is_contiguous(
    const Tloat_Tensor* tensor,
    int32_t* out_contiguous) {
    if (tensor == nullptr || out_contiguous == nullptr) {
        set_error(
            "null tensor or null output pointer while checking contiguity");
        return Tloat_Error_Nullptr;
    }
    *out_contiguous = is_contiguous_impl(*tensor) ? 1 : 0;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_shares_storage(
    const Tloat_Tensor* lhs,
    const Tloat_Tensor* rhs,
    int32_t* out_shares) {
    if (lhs == nullptr || rhs == nullptr) {
        set_error("the tensor to compare is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (out_shares == nullptr) {
        set_error("the output shares result is nullptr");
        return Tloat_Error_Nullptr;
    }
    *out_shares = (lhs->storage.block != nullptr &&
            lhs->storage.block == rhs->storage.block)
        ? 1
        : 0;
    return Tloat_Success;
}

// --------------------------- In-place mutation ---------------------------

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_set_dim(
    Tloat_Tensor* tensor,
    const int32_t idx,
    const int32_t dim_value) {
    if (tensor == nullptr) {
        set_error("the tensor to modify is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (idx < 0 || static_cast<std::size_t>(idx) >= tensor->dims.size()) {
        set_error("the dimension index is out of the tensor range");
        return Tloat_Error_OutOfBound;
    }
    if (dim_value < 0) {
        set_error("the tensor dimension must not be negative");
        return Tloat_Error_InputInvalid;
    }
    tensor->dims[static_cast<std::size_t>(idx)] = dim_value;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_set_stride(
    Tloat_Tensor* tensor,
    const int32_t idx,
    const int32_t stride_value) {
    if (tensor == nullptr) {
        set_error("the tensor to modify is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (idx < 0 || static_cast<std::size_t>(idx) >= tensor->strides.size()) {
        set_error("the stride index is out of the tensor range");
        return Tloat_Error_OutOfBound;
    }
    tensor->strides[static_cast<std::size_t>(idx)] = stride_value;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_set_offset(
    Tloat_Tensor* tensor,
    const std::int64_t offset) {
    if (tensor == nullptr) {
        set_error("the tensor to modify is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (offset < 0) {
        set_error("the tensor offset must not be negative");
        return Tloat_Error_InputInvalid;
    }
    tensor->offset = offset;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_get_storage(
    const Tloat_Tensor* tensor,
    Tloat_Storage** dst) {
    if (tensor == nullptr || dst == nullptr) {
        set_error("null tensor or null output storage while getting storage");
        return Tloat_Error_Nullptr;
    }
    if (tensor->storage.block == nullptr) {
        set_error("the tensor has no underlying storage block");
        return Tloat_Error_Internal;
    }
    try {
        *dst = create_tloat_storage_view_ptr(tensor->storage);
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate storage view");
        return Tloat_Error_AllocationFailed;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_validate(
    const Tloat_Tensor* tensor) {
    if (tensor == nullptr) {
        set_error("the tensor to validate is nullptr");
        return Tloat_Error_Nullptr;
    }
    return validate_impl(*tensor);
}

#ifdef __cplusplus
}
#endif
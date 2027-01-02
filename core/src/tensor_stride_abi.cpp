// Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    https://www.apache.org/licenses/LICENSE-2.0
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

#include "tloat/core/tensor_stride_abi.h"

#include <limits>
#include <new>
#include <utility>

#include "internal/include/states.h"
#include "internal/include/tensor_stride_impl.h"
#include "internal/include/utils/error.h"

namespace {

using stride_type = Tloat_TensorStride::stride_type;
using tloat::core::utils::fits_in_int;
using tloat::core::utils::set_error;

} // namespace

#ifdef __cplusplus
extern "C" {
#endif

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_stride_create(
    Tloat_TensorStride** stride,
    int64_t size) {
    if (stride == nullptr) {
        set_error("the output tensor stride of creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (size < 0) {
        set_error("the size of tensor stride must not be negative");
        return Tloat_Error_InputInvalid;
    }

    try {
        auto* new_stride = new Tloat_TensorStride();
        new_stride->strides.assign(static_cast<std::size_t>(size), 0);
        *stride = new_stride;
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate tensor stride");
        return Tloat_Error_AllocationFailed;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_stride_destroy(
    Tloat_TensorStride* stride) {
    delete stride;
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_stride_create_from_data(
    Tloat_TensorStride** stride,
    int64_t size,
    const int64_t* strides) {
    if (stride == nullptr) {
        set_error("the output tensor stride of creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (size < 0) {
        set_error("the size of tensor stride must not be negative");
        return Tloat_Error_InputInvalid;
    }
    if (size > 0 && strides == nullptr) {
        set_error("the input strides of tensor stride are nullptr");
        return Tloat_Error_Nullptr;
    }

    try {
        auto* new_stride = new Tloat_TensorStride();
        new_stride->strides.reserve(static_cast<std::size_t>(size));
        for (int32_t i = 0; i < size; ++i) {
            new_stride->strides.push_back(static_cast<stride_type>(strides[i]));
        }
        *stride = new_stride;
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate tensor stride");
        return Tloat_Error_AllocationFailed;
    }
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_stride_get_ndim(
    const Tloat_TensorStride* stride,
    int64_t* out_ndim) {
    if (stride == nullptr) {
        set_error("the tensor stride to read is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (out_ndim == nullptr) {
        set_error("the output ndim of tensor stride is nullptr");
        return Tloat_Error_Nullptr;
    }

    const auto ndim = stride->strides.size();
    if (ndim > static_cast<std::size_t>(std::numeric_limits<int32_t>::max())) {
        set_error("the ndim of tensor stride overflows int32_t");
        return Tloat_Error_OutOfBound;
    }
    *out_ndim = static_cast<int32_t>(ndim);
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_stride_get_data(
    const Tloat_TensorStride* stride,
    int64_t* out_strides,
    int64_t max_size) {
    if (stride == nullptr) {
        set_error("the tensor stride to read is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (out_strides == nullptr) {
        set_error("the output strides of tensor stride are nullptr");
        return Tloat_Error_Nullptr;
    }
    if (max_size <= 0) {
        set_error(
            "the output strides buffer size must be positive");
        return Tloat_Error_InputInvalid;
    }
    if (stride->strides.size() > static_cast<std::size_t>(max_size)) {
        set_error(
            "the output strides buffer is too small for the stride");
        return Tloat_Error_OutOfBound;
    }

    for (std::size_t i = 0; i < stride->strides.size(); ++i) {
        if (!fits_in_int(stride->strides[i])) {
            set_error("a stride value overflows int32_t");
            return Tloat_Error_OutOfBound;
        }
        out_strides[i] = static_cast<int32_t>(stride->strides[i]);
    }
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_stride_set_dim(
    Tloat_TensorStride* stride,
    int64_t idx,
    int64_t stride_value) {
    if (stride == nullptr) {
        set_error("the tensor stride to modify is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (idx < 0 || static_cast<std::size_t>(idx) >= stride->strides.size()) {
        set_error(
            "the stride index is out of the tensor stride range");
        return Tloat_Error_OutOfBound;
    }

    stride->strides[static_cast<std::size_t>(idx)] =
        static_cast<stride_type>(stride_value);
    return Tloat_Success;
}

TloatM_Core_Abi Tloat_ReturnCodeT t_abi_tensor_stride_compare(
    const Tloat_TensorStride* lhs,
    const Tloat_TensorStride* rhs,
    int32_t* out_equal) {
    if (out_equal == nullptr) {
        set_error(
            "the output equal result while comparing tensor stride is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (lhs == nullptr || rhs == nullptr) {
        set_error("the tensor stride to compare is nullptr");
        return Tloat_Error_Nullptr;
    }

    *out_equal = lhs->strides == rhs->strides ? 1 : 0;
    return Tloat_Success;
}

#ifdef __cplusplus
}
#endif

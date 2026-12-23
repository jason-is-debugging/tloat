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

#include "core/tensor_stride_abi.h"

#include <limits>
#include <new>
#include <utility>

#include "internal/include/states.h"
#include "internal/include/tensor_stride_impl.h"

#ifdef __cplusplus
extern "C" {
#endif

namespace {

void set_tensor_stride_error(const char* message) {
    tloat::core::States::set_message(message);
}

using stride_type = Tloat_TensorStride::stride_type;

bool fits_in_int_stride(const stride_type value) {
    return value >= std::numeric_limits<int>::min() &&
           value <= std::numeric_limits<int>::max();
}

} // namespace

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_tensor_stride(
    Tloat_TensorStride** stride,
    const int size) {
    if (stride == nullptr) {
        set_tensor_stride_error("the output tensor stride of creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (size < 0) {
        set_tensor_stride_error("the size of tensor stride must not be negative");
        return Tloat_Error_InputInvalid;
    }

    try {
        auto* new_stride = new Tloat_TensorStride();
        new_stride->strides.assign(static_cast<std::size_t>(size), 0);
        *stride = new_stride;
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_tensor_stride_error("failed to allocate tensor stride");
        return Tloat_Error_AllocationFailed;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_destroy_tensor_stride(
    Tloat_TensorStride* stride) {
    delete stride;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_create_tensor_stride_from_data(
    Tloat_TensorStride** stride,
    const int size,
    const int* strides) {
    if (stride == nullptr) {
        set_tensor_stride_error("the output tensor stride of creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (size < 0) {
        set_tensor_stride_error("the size of tensor stride must not be negative");
        return Tloat_Error_InputInvalid;
    }
    if (size > 0 && strides == nullptr) {
        set_tensor_stride_error("the input strides of tensor stride are nullptr");
        return Tloat_Error_Nullptr;
    }

    try {
        auto* new_stride = new Tloat_TensorStride();
        new_stride->strides.reserve(static_cast<std::size_t>(size));
        for (int i = 0; i < size; ++i) {
            new_stride->strides.push_back(static_cast<stride_type>(strides[i]));
        }
        *stride = new_stride;
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_tensor_stride_error("failed to allocate tensor stride");
        return Tloat_Error_AllocationFailed;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_tensor_stride_ndim(
    const Tloat_TensorStride* stride,
    int* out_ndim) {
    if (stride == nullptr) {
        set_tensor_stride_error("the tensor stride to read is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (out_ndim == nullptr) {
        set_tensor_stride_error("the output ndim of tensor stride is nullptr");
        return Tloat_Error_Nullptr;
    }

    const auto ndim = stride->strides.size();
    if (ndim > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        set_tensor_stride_error("the ndim of tensor stride overflows int");
        return Tloat_Error_OutOfBound;
    }
    *out_ndim = static_cast<int>(ndim);
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_get_tensor_stride_data(
    const Tloat_TensorStride* stride,
    int* out_strides,
    const int max_size) {
    if (stride == nullptr) {
        set_tensor_stride_error("the tensor stride to read is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (out_strides == nullptr) {
        set_tensor_stride_error("the output strides of tensor stride are nullptr");
        return Tloat_Error_Nullptr;
    }
    if (max_size <= 0) {
        set_tensor_stride_error(
            "the output strides buffer size must be positive");
        return Tloat_Error_InputInvalid;
    }
    if (stride->strides.size() > static_cast<std::size_t>(max_size)) {
        set_tensor_stride_error(
            "the output strides buffer is too small for the stride");
        return Tloat_Error_OutOfBound;
    }

    for (std::size_t i = 0; i < stride->strides.size(); ++i) {
        if (!fits_in_int_stride(stride->strides[i])) {
            set_tensor_stride_error("a stride value overflows int");
            return Tloat_Error_OutOfBound;
        }
        out_strides[i] = static_cast<int>(stride->strides[i]);
    }
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_set_tensor_stride_dim(
    Tloat_TensorStride* stride,
    const int idx,
    const int stride_value) {
    if (stride == nullptr) {
        set_tensor_stride_error("the tensor stride to modify is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (idx < 0 || static_cast<std::size_t>(idx) >= stride->strides.size()) {
        set_tensor_stride_error(
            "the stride index is out of the tensor stride range");
        return Tloat_Error_OutOfBound;
    }

    stride->strides[static_cast<std::size_t>(idx)] =
        static_cast<stride_type>(stride_value);
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_compare_tensor_stride(
    const Tloat_TensorStride* lhs,
    const Tloat_TensorStride* rhs,
    int* out_equal) {
    if (out_equal == nullptr) {
        set_tensor_stride_error(
            "the output equal result while comparing tensor stride is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (lhs == nullptr || rhs == nullptr) {
        set_tensor_stride_error("the tensor stride to compare is nullptr");
        return Tloat_Error_Nullptr;
    }

    *out_equal = lhs->strides == rhs->strides ? 1 : 0;
    return Tloat_Success;
}

#ifdef __cplusplus
}
#endif

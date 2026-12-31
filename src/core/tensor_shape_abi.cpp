//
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
//
//

#include "core/tensor_shape_abi.h"

#include <algorithm>
#include <limits>
#include <new>
#include <utility>
#include <vector>

#include "internal/include/states.h"
#include "internal/include/tensor_shape_impl.h"
#include "internal/include/utils/error.h"

namespace {

using dim_type = Tloat_TensorShape_::dim_type;
using tloat::core::utils::fits_in_int;
using tloat::core::utils::set_error;

} // namespace

#ifdef __cplusplus
extern "C" {
#endif

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shape_create(
    Tloat_TensorShape** shape,
    const int64_t size) {
    if (shape == nullptr) {
        set_error(
            "the output tensor shape of creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (size < 0) {
        set_error("the size of tensor shape must not be negative");
        return Tloat_Error_InputInvalid;
    }

    try {
        auto* new_shape = new Tloat_TensorShape();
        new_shape->dims.assign(static_cast<std::size_t>(size), 0);
        *shape = new_shape;
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate tensor shape");
        return Tloat_Error_AllocationFailed;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shape_destroy(
    const Tloat_TensorShape* shape) {
    delete shape;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shape_create_from_data(
    Tloat_TensorShape** shape,
    const int64_t size,
    const int64_t* shapes) {
    if (shape == nullptr) {
        set_error(
            "the output tensor shape of creation is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (size < 0) {
        set_error("the size of tensor shape must not be negative");
        return Tloat_Error_InputInvalid;
    }
    if (size > 0 && shapes == nullptr) {
        set_error(
            "the input dimensions of tensor shape are nullptr");
        return Tloat_Error_Nullptr;
    }

    for (int32_t i = 0; i < size; ++i) {
        if (shapes[i] < 0) {
            set_error(
                "the dimension of tensor shape must not be negative");
            return Tloat_Error_InputInvalid;
        }
    }

    try {
        auto* new_shape = new Tloat_TensorShape();
        new_shape->dims.reserve(static_cast<std::size_t>(size));
        for (int32_t i = 0; i < size; ++i) {
            new_shape->dims.push_back(static_cast<dim_type>(shapes[i]));
        }
        *shape = new_shape;
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate tensor shape");
        return Tloat_Error_AllocationFailed;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shape_broadcast(
    const Tloat_TensorShape* src1,
    const Tloat_TensorShape* src2,
    Tloat_TensorShape* dst) {
    if (src1 == nullptr || src2 == nullptr) {
        set_error(
            "the source tensor shape of broadcast is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (dst == nullptr) {
        set_error(
            "the destination tensor shape of broadcast is nullptr");
        return Tloat_Error_Nullptr;
    }

    // NumPy-style broadcasting of src1 and src2 into dst. Dimensions are
    // aligned from the trailing side; a dimension of 1 (or a missing one) is
    // expanded to the other operand's size, otherwise the two dimensions must
    // match. dst is only modified on success.
    const auto& lhs = src1->dims;
    const auto& rhs = src2->dims;
    const auto ndim = std::max(lhs.size(), rhs.size());

    try {
        std::vector<dim_type> broadcasted(ndim, 0);
        for (std::size_t i = 0; i < ndim; ++i) {
            const auto lhs_dim = i < lhs.size() ? lhs[lhs.size() - 1 - i] : 1;
            const auto rhs_dim = i < rhs.size() ? rhs[rhs.size() - 1 - i] : 1;
            if (lhs_dim != rhs_dim && lhs_dim != 1 && rhs_dim != 1) {
                set_error(
                    "the tensor shapes are not broadcast compatible");
                return Tloat_Error_TensorShapeMismatch;
            }
            broadcasted[ndim - 1 - i] = std::max(lhs_dim, rhs_dim);
        }
        dst->dims = std::move(broadcasted);
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate tensor shape");
        return Tloat_Error_AllocationFailed;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shape_get_ndim(
    const Tloat_TensorShape* shape,
    int64_t* out_ndim) {
    if (shape == nullptr) {
        set_error("the tensor shape to read is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (out_ndim == nullptr) {
        set_error("the output ndim of tensor shape is nullptr");
        return Tloat_Error_Nullptr;
    }

    const auto ndim = shape->dims.size();
    if (ndim > static_cast<std::size_t>(std::numeric_limits<int32_t>::max())) {
        set_error("the ndim of tensor shape overflows int32_t");
        return Tloat_Error_OutOfBound;
    }
    *out_ndim = static_cast<int32_t>(ndim);
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shape_get_data(
    const Tloat_TensorShape* shape,
    int64_t* out_dims,
    int64_t max_size) {
    if (shape == nullptr) {
        set_error("the tensor shape to read is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (out_dims == nullptr) {
        set_error(
            "the output dimensions of tensor shape are nullptr");
        return Tloat_Error_Nullptr;
    }
    if (max_size <= 0) {
        set_error(
            "the output dimensions buffer size must be positive");
        return Tloat_Error_InputInvalid;
    }
    if (shape->dims.size() > static_cast<std::size_t>(max_size)) {
        set_error(
            "the output dimensions buffer is too small for the shape");
        return Tloat_Error_OutOfBound;
    }

    for (std::size_t i = 0; i < shape->dims.size(); ++i) {
        if (!fits_in_int(shape->dims[i])) {
            set_error("a dimension of tensor shape overflows int32_t");
            return Tloat_Error_OutOfBound;
        }
        out_dims[i] = static_cast<int32_t>(shape->dims[i]);
    }
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shape_set_dim(
    Tloat_TensorShape* shape,
    int64_t idx,
    int64_t dim_value) {
    if (shape == nullptr) {
        set_error("the tensor shape to modify is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (idx < 0 || static_cast<std::size_t>(idx) >= shape->dims.size()) {
        set_error(
            "the dimension index is out of the tensor shape range");
        return Tloat_Error_OutOfBound;
    }
    if (dim_value < 0) {
        set_error(
            "the dimension of tensor shape must not be negative");
        return Tloat_Error_InputInvalid;
    }

    shape->dims[static_cast<std::size_t>(idx)] =
        static_cast<dim_type>(dim_value);
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_tensor_shape_compare(
    const Tloat_TensorShape* lhs,
    const Tloat_TensorShape* rhs,
    int32_t* out_equal) {
    if (out_equal == nullptr) {
        set_error(
            "the output equal result while comparing tensor shape is "
            "nullptr");
        return Tloat_Error_Nullptr;
    }
    if (lhs == nullptr || rhs == nullptr) {
        set_error("the tensor shape to compare is nullptr");
        return Tloat_Error_Nullptr;
    }

    *out_equal = lhs->dims == rhs->dims ? 1 : 0;
    return Tloat_Success;
}

#ifdef __cplusplus
}
#endif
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

#include <algorithm>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

#include "tloat/cpp/core_bridge/tensor_stride_wrapper.h"

#include "tloat/cpp/error.h"

tloat::core_bridge::TensorStrideWrapper::TensorStrideWrapper(
    const std::vector<tensor_shape_dim_t>& dims) {
    if (dims.size() > static_cast<std::size_t>(std::numeric_limits<
        int64_t>::max())) {
        throw std::out_of_range(
            "TensorStrideWrapper: dimension count exceeds int64_t");
    }
    check_abi(t_abi_tensor_stride_create_from_data(&this->core_stride_ptr_,
                                                   static_cast<int64_t>(dims.
                                                       size()),
                                                   dims.data()),
              "t_abi_tensor_stride_create_from_data");
}

tloat::core_bridge::TensorStrideWrapper::~TensorStrideWrapper() noexcept {
    (void) t_abi_tensor_stride_destroy(
        std::exchange(this->core_stride_ptr_, nullptr));
}

tloat::core_bridge::TensorStrideWrapper& tloat::core_bridge::
TensorStrideWrapper::operator=(TensorStrideWrapper&& data) noexcept {
    if (this != &data) {
        (void) t_abi_tensor_stride_destroy(
            std::exchange(this->core_stride_ptr_, nullptr));
        this->core_stride_ptr_ = std::exchange(data.core_stride_ptr_, nullptr);
    }
    return *this;
}

tloat::core_bridge::TensorStrideWrapper::TensorStrideWrapper(
    TensorStrideWrapper&& data) noexcept
    : core_stride_ptr_(std::exchange(data.core_stride_ptr_, nullptr)) {
}

Tloat_TensorStride* tloat::core_bridge::TensorStrideWrapper::
get_abi_handler_pointer() const {
    return core_stride_ptr_;
}

tloat::core_bridge::tensor_shape_dim_t tloat::core_bridge::TensorStrideWrapper::
operator[](const std::int32_t index) const {
    return this->at(index);
}

tloat::core_bridge::tensor_shape_dim_t tloat::core_bridge::TensorStrideWrapper::
at(const int32_t index) const {
    int64_t dim = -1;
    check_abi(t_abi_tensor_stride_get_ndim(core_stride_ptr_, &dim),
              "t_abi_tensor_stride_get_ndim");
    if (index < 0 || static_cast<int64_t>(index) >= dim) {
        throw std::out_of_range("The index is out of the tensor stride range");
    }
    const auto dims = std::make_unique<tensor_shape_dim_t[]>(
        static_cast<std::size_t>(std::max<int64_t>(dim, 1)));
    check_abi(
        t_abi_tensor_stride_get_data(this->core_stride_ptr_, dims.get(), dim),
        "t_abi_tensor_stride_get_data");

    return dims[static_cast<std::size_t>(index)];
}

void tloat::core_bridge::
TensorStrideWrapper::set(const int32_t index,
                         const tensor_shape_dim_t value)
const {
    int64_t dim = -1;
    check_abi(t_abi_tensor_stride_get_ndim(core_stride_ptr_, &dim),
              "t_abi_tensor_stride_get_ndim");
    if (index < 0 || static_cast<int64_t>(index) >= dim) {
        throw std::out_of_range("The index is out of the tensor stride range");
    }
    check_abi(
        t_abi_tensor_stride_set_dim(this->core_stride_ptr_, index, value),
        "t_abi_tensor_stride_set_dim");
}
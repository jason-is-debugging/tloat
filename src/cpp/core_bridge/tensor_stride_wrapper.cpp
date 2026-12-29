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

#include <memory>
#include <utility>

#include "cpp/core_bridge/tensor_stride_wrapper.h"
#include "cpp/error.h"

tloat::core_bridge::TensorStrideWrapper::TensorStrideWrapper(
    const std::vector<tensor_shape_dim_t>& dims) {
    check_abi(t_abi_tensor_stride_create_from_data(&this->core_stride_ptr_,
                                                   static_cast<long>(dims.
                                                       size()),
                                                   dims.data()),
              t_abi_get_message());
}

tloat::core_bridge::TensorStrideWrapper::~TensorStrideWrapper() {
    check_abi(
        t_abi_tensor_stride_destroy(
            std::exchange(this->core_stride_ptr_, nullptr)),
        t_abi_get_message());

}


tloat::core_bridge::TensorStrideWrapper& tloat::core_bridge::TensorStrideWrapper
::operator=(TensorStrideWrapper&& data) noexcept {
    this->core_stride_ptr_ = data.core_stride_ptr_;
    data.core_stride_ptr_ = nullptr;
    return *this;
}

tloat::core_bridge::TensorStrideWrapper::TensorStrideWrapper(
    TensorStrideWrapper&& data) noexcept {
    core_stride_ptr_ = data.core_stride_ptr_;
    data.core_stride_ptr_ = nullptr;
}


tloat::core_bridge::tensor_shape_dim_t tloat::core_bridge::TensorStrideWrapper::
operator[](const std::int32_t index) const {
    return this->at(index);
}

tloat::core_bridge::tensor_shape_dim_t tloat::core_bridge::TensorStrideWrapper::
at(const int32_t index) const {
    long dim = -1;
    check_abi(t_abi_tensor_stride_get_ndim(core_stride_ptr_, &dim),
              t_abi_get_message());
    if (dim < index) {
        throw std::out_of_range("The index is too big");
    }
    const auto dims = std::make_unique<tensor_shape_dim_t[]>(dim);
    check_abi(
        t_abi_tensor_stride_get_data(this->core_stride_ptr_, dims.get(), dim),
        t_abi_get_message());

    return dims[index];
}

void tloat::core_bridge::
TensorStrideWrapper::set(const int32_t index,
                         const tensor_shape_dim_t value)
const {
    long dim = -1;
    check_abi(t_abi_tensor_stride_get_ndim(core_stride_ptr_, &dim),
              t_abi_get_message());
    if (dim < index) {
        throw std::out_of_range("The index is too big");
    }
    check_abi(
        t_abi_tensor_stride_set_dim(this->core_stride_ptr_, index, value),
        t_abi_get_message());
}
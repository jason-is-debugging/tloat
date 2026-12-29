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

#include "core/tensor_abi.h"
#include "cpp/core_bridge/tensor_shape_wrapper.h"
#include "cpp/error.h"

tloat::core_bridge::TensorShapeWrapper::TensorShapeWrapper(
    const std::vector<tensor_shape_dim_t>& dims) {
    check_abi(t_abi_tensor_shape_create_from_data(&this->core_shape_ptr_,
                                                  static_cast<long>(dims.
                                                      size()),
                                                  dims.data()),
              t_abi_get_message());
}

tloat::core_bridge::TensorShapeWrapper::~TensorShapeWrapper() {
    check_abi(
        t_abi_tensor_shape_destroy(
            std::exchange(this->core_shape_ptr_, nullptr)),
        t_abi_get_message());

}

tloat::core_bridge::TensorShapeWrapper& tloat::core_bridge::TensorShapeWrapper::
operator=(TensorShapeWrapper&& data) noexcept {
    this->core_shape_ptr_ = data.core_shape_ptr_;
    data.core_shape_ptr_ = nullptr;
    return *this;
}

tloat::core_bridge::TensorShapeWrapper::TensorShapeWrapper(
    TensorShapeWrapper&& data)  noexcept {
    this->core_shape_ptr_ = data.core_shape_ptr_;
    data.core_shape_ptr_ = nullptr;
}

tloat::core_bridge::tensor_shape_dim_t tloat::core_bridge::TensorShapeWrapper::
operator[](const std::int32_t index) const {
    return this->at(index);
}

tloat::core_bridge::tensor_shape_dim_t tloat::core_bridge::TensorShapeWrapper::
at(const int32_t index) const {
    long dim = -1;
    check_abi(t_abi_tensor_shape_get_ndim(core_shape_ptr_, &dim),
              t_abi_get_message());
    if (dim < index) {
        throw std::out_of_range("The index is too big");
    }
    const auto dims = std::make_unique<tensor_shape_dim_t[]>(dim);
    check_abi(
        t_abi_tensor_shape_get_data(this->core_shape_ptr_, dims.get(), dim),
        t_abi_get_message());

    return dims[index];
}

void tloat::core_bridge::TensorShapeWrapper::set(const int32_t index,
                                                 const tensor_shape_dim_t value)
const {
    long dim = -1;
    check_abi(t_abi_tensor_shape_get_ndim(core_shape_ptr_, &dim),
              t_abi_get_message());
    if (dim < index) {
        throw std::out_of_range("The index is too big");
    }
    check_abi(
        t_abi_tensor_shape_set_dim(this->core_shape_ptr_, index, value),
        t_abi_get_message());
}
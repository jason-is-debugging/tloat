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
//

#pragma once

#include <cstddef>
#include <cstdint>
#include <stdexcept>

#include "tloat/cpp/error.h"
#include "tloat/cpp/core_bridge/tensor_data_wrapper.h"

namespace tloat {

template <TensorElement T>
int64_t Tensor<T>::ndim() const {
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
        tensor_wrapper();
    return static_cast<int64_t>(tensor_data_wrapper.shape().size());
}

template <TensorElement T>
int64_t Tensor<T>::dim(const int32_t index) const {
    if (index < 0) {
        throw std::out_of_range("Tensor<T>::dim: negative dimension index");
    }
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
        tensor_wrapper();
    const auto shape = tensor_data_wrapper.shape();
    if (index >= static_cast<int32_t>(shape.size())) {
        throw std::out_of_range("Tensor<T>::dim: index out of range");
    }
    return static_cast<std::int64_t>(shape[static_cast<std::size_t>(index)]);
}

template <TensorElement T>
std::int64_t Tensor<T>::numel() const {
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
        tensor_wrapper();
    return tensor_data_wrapper.numel();
}

template <TensorElement T>
std::int64_t Tensor<T>::nbytes() const {
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
        tensor_wrapper();
    return tensor_data_wrapper.numel() *
        static_cast<std::int64_t>(tensor_data_wrapper.dtype().bytes());
}

template <TensorElement T>
Tloat_DataTypeId Tensor<T>::dtype_id() const {
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
        tensor_wrapper();

    return tensor_data_wrapper.dtype().id();
}

template <TensorElement T>
Datatype Tensor<T>::dtype() const {
    return {dtype_id()};
}

template <TensorElement T>
bool Tensor<T>::is_contiguous() const {
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
        tensor_wrapper();
    return tensor_data_wrapper.is_contiguous();
}

template <TensorElement T>
bool Tensor<T>::shares_storage(const Tensor& other) const {
    int32_t out_res = 0;
    core_bridge::check_abi(t_abi_tensor_shares_storage(
                               this->compute_node().tensor_ptr(),
                               other.compute_node().tensor_ptr(),
                               &out_res),
                           "Tensor::share_storage");
    return static_cast<bool>(out_res);
}

}
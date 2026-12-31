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

// Reserved for Tensor<T> typed host access definitions (data, at). All
// methods are currently declaration-only; definitions will land here when
// implemented.

namespace tloat {
template <TensorElement T>
Tensor<T>::Tensor() {
    compute_node_ = core_bridge::ComputeNodeWrapper();
}

template <TensorElement T>
Tensor<T>::Tensor(const core_bridge::ComputeNodeWrapper& node) {
    compute_node_ = node;
}

template <TensorElement T>
Tensor<T>::Tensor(const Tensor& other) {
    compute_node_ = other.compute_node_;
}

template <TensorElement T>
Tensor<T>::Tensor(Tensor&& other) noexcept {
    compute_node_ = std::move(other.compute_node_);
}

template <TensorElement T>
Tensor<T>::~Tensor() = default;

template <TensorElement T>
Tensor<T>& Tensor<T>::operator=(const Tensor& other) = default;

template <TensorElement T>
Tensor<T>& Tensor<T>::operator=(Tensor&& other) noexcept {
    compute_node_ = std::move(other.compute_node_);
    return *this;
}

template <TensorElement T>
const core_bridge::ComputeNodeWrapper& Tensor<T>::
compute_node() const noexcept {
    return compute_node_;
}

template <TensorElement T>
std::span<const T> Tensor<T>::data() const {

    T* output_ptr = nullptr;

    core_bridge::check_abi(
        t_abi_tensor_get_data(this->compute_node_.tensor_ptr(), &output_ptr),
        "Tensor::data");

    return std::span(
        output_ptr,
        output_ptr +
        this->compute_node_
            .tensor_wrapper()
            .storage()
            .get_nbytes());
}

template <TensorElement T>
std::span<T> Tensor<T>::data() {
    T* output_ptr = nullptr;
    core_bridge::check_abi(
        t_abi_tensor_get_data(this->compute_node_.tensor_ptr(), &output_ptr),
        "Tensor::data");

    return std::span(
        output_ptr,
        output_ptr +
        this->compute_node_
            .tensor_wrapper()
            .storage()
            .get_nbytes());
}

template <TensorElement T>
TensorItem<T> Tensor<T>::at(std::int64_t linear_index) const {
    return TensorItem<T>(
        this->compute_node_.tensor_wrapper(),
        linear_index);
}

template <TensorElement T>
TensorItem<T> Tensor<T>::at(std::int64_t linear_index) {
    return TensorItem<T>(
        this->compute_node_.tensor_wrapper(),
        linear_index);
}

}
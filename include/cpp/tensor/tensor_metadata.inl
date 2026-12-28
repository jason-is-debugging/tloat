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
#include "cpp/core_bridge/tensor_data_wrapper.h"

namespace tloat {

template <TensorElement T>
long Tensor<T>::ndim() const {
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
        tensor_wrapper();
    return static_cast<long>(tensor_data_wrapper.shape().size());
}

template <TensorElement T>
long Tensor<T>::dim(const int index) const {
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
        tensor_wrapper();
    return static_cast<long>(tensor_data_wrapper.shape()[index]);
}

template <TensorElement T>
std::int64_t Tensor<T>::numel() const {
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
        tensor_wrapper();
    return tensor_data_wrapper.numel();
}

template <TensorElement T>
std::size_t Tensor<T>::nbytes() const {
    const core_bridge::TensorDataWrapper tensor_data_wrapper = compute_node_.
       tensor_wrapper();
    return tensor_data_wrapper.numel() * tensor_data_wrapper.dtype();
}

}
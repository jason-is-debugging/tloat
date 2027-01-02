// Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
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

#pragma once

#include "tloat/cpp/tensor.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace tloat {

template <TensorElement T>
Tensor<T> Tensor<T>::from_host(
    const std::initializer_list<std::int64_t> shape,
    const std::span<const T> host_data,
    const core_bridge::DeviceWrapper& device) {
    std::int64_t numel = 1;
    for (const auto dim : shape) {
        if (dim < 0) {
            throw Error(Tloat_Error_InputInvalid,
                        "Tensor::from_host: negative shape dimension");
        }
        numel *= dim;
    }

    if (static_cast<std::int64_t>(host_data.size()) < numel) {
        throw Error(Tloat_Error_OutOfBound,
                    "Tensor::from_host: host buffer is smaller than shape");
    }

    const core_bridge::TensorShapeWrapper shape_wrapper(
        // ReSharper disable once CppTemplateArgumentsCanBeDeduced
        std::vector<std::int64_t>(shape.begin(), shape.end()));
    const auto dtype = core_bridge::DatatypeWrapper::by_name(
        ElementTraits<T>::dtype_name);

    core_bridge::StorageWrapper storage(
        device,
        numel * static_cast<std::int64_t>(sizeof(T)));
    if (numel > 0) {
        storage.copy_from_host_at(0,
                                  host_data.data(),
                                  numel * static_cast<std::int64_t>(
                                      sizeof(T)));
    }

    auto tensor = core_bridge::TensorDataWrapper::from_storage(
        storage, shape_wrapper, dtype);
    auto node = core_bridge::ComputeNodeWrapper::from_tensor(
        tensor.get_abi_handler_pointer());
    return Tensor(node);
}

template <TensorElement T>
Tensor<T> Tensor<T>::op(const std::string_view op_name,
                        const std::initializer_list<const Tensor*> inputs) {
    const auto op = core_bridge::OperatorWrapper::by_name(op_name);

    std::vector<core_bridge::ComputeNodeWrapper> nodes;
    nodes.reserve(inputs.size());
    for (const auto* input : inputs) {
        if (input == nullptr || input->compute_node_.empty()) {
            throw Error(Tloat_Error_Nullptr,
                        "Tensor::op: empty input tensor");
        }
        nodes.push_back(input->compute_node_);
    }
    return Tensor(core_bridge::ComputeNodeWrapper::from_inputs(
        op.id(), std::span<const core_bridge::ComputeNodeWrapper>(nodes)));
}

template <TensorElement T>
Tensor<T> Tensor<T>::binary_op(const std::string_view op_name,
                               const Tensor& rhs) const {
    return op(op_name, {this, &rhs});
}

template <TensorElement T>
Tensor<T> Tensor<T>::unary_op(const std::string_view op_name) const {
    return op(op_name, {this});
}

template <TensorElement T>
Tensor<T> Tensor<T>::reduce_op(const std::string_view op_name) const {
    return op(op_name, {this});
}

template <TensorElement T>
Tensor<T> Tensor<T>::inplace_op(const std::string_view op_name,
                                const Tensor& rhs) {
    return op(op_name, {this, &rhs});
}

template <TensorElement T>
Tensor<T> Tensor<T>::add(const Tensor& rhs) const {
    return binary_op(spec::op::Add, rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::sub(const Tensor& rhs) const {
    return binary_op(spec::op::Sub, rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::mul(const Tensor& rhs) const {
    return binary_op(spec::op::Mul, rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::div(const Tensor& rhs) const {
    return binary_op(spec::op::Div, rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::matmul(const Tensor& rhs) const {
    return binary_op(spec::op::Matmul, rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::add_inplace(const Tensor& rhs) {
    return inplace_op(spec::op::AddInplace, rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::sub_inplace(const Tensor& rhs) {
    return inplace_op(spec::op::SubInplace, rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::mul_inplace(const Tensor& rhs) {
    return inplace_op(spec::op::MulInplace, rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::div_inplace(const Tensor& rhs) {
    return inplace_op(spec::op::DivInplace, rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::neg() const {
    return unary_op(spec::op::Neg);
}

template <TensorElement T>
Tensor<T> Tensor<T>::abs() const {
    return unary_op(spec::op::Abs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::square() const {
    return unary_op(spec::op::Square);
}

template <TensorElement T>
Tensor<T> Tensor<T>::exp() const {
    return unary_op(spec::op::Exp);
}

template <TensorElement T>
Tensor<T> Tensor<T>::log() const {
    return unary_op(spec::op::Log);
}

template <TensorElement T>
Tensor<T> Tensor<T>::relu() const {
    return unary_op(spec::op::Relu);
}

template <TensorElement T>
Tensor<T> Tensor<T>::sigmoid() const {
    return unary_op(spec::op::Sigmoid);
}

template <TensorElement T>
Tensor<T> Tensor<T>::sum() const {
    return reduce_op(spec::op::Sum);
}

template <TensorElement T>
Tensor<T> Tensor<T>::mean() const {
    return reduce_op(spec::op::Mean);
}

template <TensorElement T>
Tensor<T> Tensor<T>::max() const {
    return reduce_op(spec::op::Max);
}

template <TensorElement T>
Tensor<T> Tensor<T>::min() const {
    return reduce_op(spec::op::Min);
}

template <TensorElement T>
Tensor<T> Tensor<T>::prod() const {
    return reduce_op(spec::op::Prod);
}

template <TensorElement T>
Tensor<T> Tensor<T>::operator+(const Tensor& rhs) const {
    return add(rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::operator-(const Tensor& rhs) const {
    return sub(rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::operator*(const Tensor& rhs) const {
    return mul(rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::operator/(const Tensor& rhs) const {
    return div(rhs);
}

template <TensorElement T>
Tensor<T> Tensor<T>::operator-() const {
    return neg();
}

template <TensorElement T>
Tensor<T>& Tensor<T>::operator+=(const Tensor& rhs) {
    compute_node_ = add_inplace(rhs).compute_node_;
    return *this;
}

template <TensorElement T>
Tensor<T>& Tensor<T>::operator-=(const Tensor& rhs) {
    compute_node_ = sub_inplace(rhs).compute_node_;
    return *this;
}

template <TensorElement T>
Tensor<T>& Tensor<T>::operator*=(const Tensor& rhs) {
    compute_node_ = mul_inplace(rhs).compute_node_;
    return *this;
}

template <TensorElement T>
Tensor<T>& Tensor<T>::operator/=(const Tensor& rhs) {
    compute_node_ = div_inplace(rhs).compute_node_;
    return *this;
}

} // namespace tloat

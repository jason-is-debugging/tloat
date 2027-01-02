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
//

#include "tloat/cpp/core_bridge/compute_node_wrapper.h"

#include <utility>
#include <vector>

#include "tloat/cpp/error.h"

namespace tloat::core_bridge {

ComputeNodeWrapper::ComputeNodeWrapper(Tloat_ComputeNode* node) noexcept
    : node_ptr_(node) {
}

ComputeNodeWrapper ComputeNodeWrapper::from_tensor(
    const Tloat_Tensor* tensor) {
    Tloat_ComputeNode* node = nullptr;
    check_abi(t_abi_graph_add_tensor_node(tensor, &node),
              "t_abi_graph_add_tensor_node");
    return ComputeNodeWrapper(node);
}

ComputeNodeWrapper ComputeNodeWrapper::from_inputs(
    const Tloat_OperatorId op_id,
    const std::span<const ComputeNodeWrapper> inputs) {
    std::vector<const Tloat_ComputeNode*> raw_inputs;
    raw_inputs.reserve(inputs.size());
    for (const auto& input : inputs) {
        if (input.empty()) {
            throw Error(Tloat_Error_Nullptr,
                        "ComputeNodeWrapper::from_inputs: empty input node");
        }
        raw_inputs.push_back(input.get_abi_handler_ptr());
    }

    Tloat_ComputeNode* node = nullptr;
    check_abi(t_abi_graph_add_node(op_id,
                                   raw_inputs.data(),
                                   static_cast<int32_t>(raw_inputs.size()),
                                   &node),
              "t_abi_graph_add_node");
    return ComputeNodeWrapper(node);
}

ComputeNodeWrapper::ComputeNodeWrapper(const ComputeNodeWrapper& other) {
    if (other.node_ptr_ != nullptr) {
        check_abi(t_abi_graph_copy_node(other.node_ptr_, &node_ptr_),
                  "t_abi_graph_copy_node");
    }
}

ComputeNodeWrapper::ComputeNodeWrapper(ComputeNodeWrapper&& other) noexcept
    : node_ptr_(std::exchange(other.node_ptr_, nullptr)) {
}

ComputeNodeWrapper::~ComputeNodeWrapper() {
    reset();
}

ComputeNodeWrapper& ComputeNodeWrapper::operator=(
    const ComputeNodeWrapper& other) {
    if (this != &other) {
        Tloat_ComputeNode* new_node = nullptr;
        if (other.node_ptr_ != nullptr) {
            check_abi(t_abi_graph_copy_node(other.node_ptr_, &new_node),
                      "t_abi_graph_copy_node");
        }
        std::swap(node_ptr_, new_node);
        if (new_node != nullptr) {
            t_abi_graph_destroy_node(new_node);
        }
    }
    return *this;
}

ComputeNodeWrapper& ComputeNodeWrapper::operator=(
    ComputeNodeWrapper&& other) noexcept {
    if (this != &other) {
        reset();
        node_ptr_ = std::exchange(other.node_ptr_, nullptr);
    }
    return *this;
}

Tloat_ComputeNode* ComputeNodeWrapper::get_abi_handler_ptr() const noexcept {
    return node_ptr_;
}

bool ComputeNodeWrapper::empty() const noexcept {
    return node_ptr_ == nullptr;
}

void ComputeNodeWrapper::reset() noexcept {
    if (node_ptr_ != nullptr) {
        (void)t_abi_graph_destroy_node(std::exchange(node_ptr_, nullptr));
    }
}

const Tloat_Tensor* ComputeNodeWrapper::tensor_ptr() const {
    if (node_ptr_ == nullptr) {
        throw Error(Tloat_Error_Nullptr,
                    "ComputeNodeWrapper::tensor: empty node");
    }
    Tloat_Tensor* out_tensor = nullptr;
    const Tloat_ReturnCodeT code =
        t_abi_graph_get_node_tensor(const_cast<Tloat_ComputeNode*>(node_ptr_),
                                    &out_tensor);
    if (code == Tloat_Error_Unevaluated) {
        return nullptr;
    }
    check_abi(code, "t_abi_graph_get_node_tensor");
    return out_tensor;
}

Tloat_Tensor* ComputeNodeWrapper::tensor_ptr() {
    if (node_ptr_ == nullptr) {
        throw Error(Tloat_Error_Nullptr,
                    "ComputeNodeWrapper::tensor: empty node");
    }
    Tloat_Tensor* out_tensor = nullptr;
    const Tloat_ReturnCodeT code =
        t_abi_graph_get_node_tensor(node_ptr_, &out_tensor);
    if (code == Tloat_Error_Unevaluated) {
        return nullptr;
    }
    check_abi(code, "t_abi_graph_get_node_tensor");
    return out_tensor;
}

Tloat_OperatorId ComputeNodeWrapper::op_id() const {
    if (node_ptr_ == nullptr) {
        throw Error(Tloat_Error_Nullptr,
                    "ComputeNodeWrapper::op_id: empty node");
    }
    Tloat_OperatorId out_op_id = -1;
    check_abi(t_abi_graph_get_node_op(node_ptr_, &out_op_id),
              "t_abi_graph_get_node_op");
    return out_op_id;
}

int32_t ComputeNodeWrapper::num_inputs() const {
    if (node_ptr_ == nullptr) {
        throw Error(Tloat_Error_Nullptr,
                    "ComputeNodeWrapper::num_inputs: empty node");
    }
    int32_t out_count = 0;
    check_abi(t_abi_graph_get_node_num_inputs(node_ptr_, &out_count),
              "t_abi_graph_get_node_num_inputs");
    return out_count;
}

ComputeNodeWrapper ComputeNodeWrapper::input(const int32_t index) const {
    if (node_ptr_ == nullptr) {
        throw Error(Tloat_Error_Nullptr,
                    "ComputeNodeWrapper::input: empty node");
    }
    const Tloat_ComputeNode* out_input = nullptr;
    check_abi(t_abi_graph_get_node_input(node_ptr_, index, &out_input),
              "t_abi_graph_get_node_input");
    return ComputeNodeWrapper(const_cast<Tloat_ComputeNode*>(out_input));
}

void ComputeNodeWrapper::set_op_id(const Tloat_OperatorId op_id) const {
    if (node_ptr_ == nullptr) {
        throw Error(Tloat_Error_Nullptr,
                    "ComputeNodeWrapper::set_op_id: empty node");
    }
    check_abi(t_abi_graph_set_node_op(node_ptr_, op_id),
              "t_abi_graph_set_node_op");
}

void ComputeNodeWrapper::set_inputs(
    const std::span<const ComputeNodeWrapper> inputs) const {
    if (node_ptr_ == nullptr) {
        throw Error(Tloat_Error_Nullptr,
                    "ComputeNodeWrapper::set_inputs: empty node");
    }
    std::vector<const Tloat_ComputeNode*> raw_inputs;
    raw_inputs.reserve(inputs.size());
    for (const auto& input : inputs) {
        if (input.empty()) {
            throw Error(Tloat_Error_Nullptr,
                        "ComputeNodeWrapper::set_inputs: empty input node");
        }
        raw_inputs.push_back(input.get_abi_handler_ptr());
    }

    check_abi(t_abi_graph_set_node_inputs(node_ptr_,
                                          raw_inputs.data(),
                                          static_cast<int32_t>(raw_inputs.size())),
              "t_abi_graph_set_node_inputs");
}

TensorDataWrapper ComputeNodeWrapper::tensor_wrapper() const {
    Tloat_Tensor* copied = nullptr;
    check_abi(t_abi_tensor_copy(&copied, tensor_ptr()),
              "ComputeNodeWrapper::tensor_wrapper");
    return TensorDataWrapper(copied);
}

} // namespace tloat::core_bridge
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

#include "core/compute_graph_abi.h"

#include <memory>
#include <new>
#include <unordered_set>
#include <utility>
#include <vector>

#include "internal/include/compute_graph_impl.h"
#include "internal/include/registry/registry_types.h"
#include "internal/include/utils/error.h"

namespace {

using NodeBody = Tloat_ComputeGraph_;
using tloat::core::registry::operator_registry;
using tloat::core::utils::set_error;

// Validate a caller-supplied input array and return the failure code, or
// Tloat_Success after filling `out_inputs`.
Tloat_ReturnCodeT
validate_inputs(const Tloat_ComputeNode** inputs,
                const int n_inputs,
                std::vector<const Tloat_ComputeNode*>& out_inputs) {
    if (n_inputs <= 0) {
        set_error("invalid input count for compute node");
        return Tloat_Error_InputInvalid;
    }
    if (inputs == nullptr) {
        set_error("the input compute nodes are nullptr");
        return Tloat_Error_Nullptr;
    }
    for (int i = 0; i < n_inputs; ++i) {
        if (inputs[i] == nullptr || !inputs[i]->body) {
            set_error("an input compute node is null or released");
            return Tloat_Error_InputInvalid;
        }
    }
    try {
        out_inputs.assign(inputs, inputs + n_inputs);
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate compute node inputs");
        return Tloat_Error_AllocationFailed;
    }
    return Tloat_Success;
}

// Check whether `target` is reachable from `node` by following input links.
// Used to reject structural mutations that would introduce a cycle.
bool is_reachable(const NodeBody* node,
                  const NodeBody* target,
                  std::unordered_set<const NodeBody*>& visited) {
    if (node == nullptr || !visited.insert(node).second) {
        return false;
    }
    if (node == target) {
        return true;
    }
    for (const Tloat_ComputeNode* input : node->inputs) {
        if (input && input->body
            && is_reachable(input->body.get(), target, visited)) {
            return true;
        }
    }
    return false;
}

} // namespace

#ifdef __cplusplus
extern "C" {
#endif

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_add_tensor_node(
    const Tloat_Tensor* tensor,
    Tloat_ComputeNode** out_node) {
    if (tensor == nullptr || out_node == nullptr) {
        set_error("the tensor or output compute node is nullptr");
        return Tloat_Error_Nullptr;
    }
    try {
        auto body = std::make_shared<NodeBody>();
        body->leaf_tensor = *tensor; // acquires an owning storage reference
        *out_node = new Tloat_ComputeNode{std::move(body)};
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate compute node");
        return Tloat_Error_AllocationFailed;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_add_node(
    const Tloat_OperatorId op_id,
    const Tloat_ComputeNode** inputs,
    const int n_inputs,
    Tloat_ComputeNode** out_node) {
    if (out_node == nullptr) {
        set_error("the output compute node is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (n_inputs <= 0) {
        set_error("invalid input count for compute node");
        return Tloat_Error_InputInvalid;
    }
    try {
        std::vector<const Tloat_ComputeNode*> input_handles;
        const Tloat_ReturnCodeT rc =
            validate_inputs(inputs, n_inputs, input_handles);
        if (rc != Tloat_Success) {
            return rc;
        }
        auto body = std::make_shared<NodeBody>();
        body->op_id = op_id;
        body->inputs = std::move(input_handles);
        *out_node = new Tloat_ComputeNode{std::move(body)};
        return Tloat_Success;
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate compute node");
        return Tloat_Error_AllocationFailed;
    }
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_destroy_node(
    const Tloat_ComputeNode* node) {
    delete node;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_tensor(
    const Tloat_ComputeNode* node,
    const Tloat_Tensor** out_tensor) {
    if (node == nullptr || !node->body || out_tensor == nullptr) {
        set_error("the compute node or output tensor is nullptr");
        return Tloat_Error_Nullptr;
    }
    const auto& body = *node->body;
    if (!body.inputs.empty()) {
        if (!body.has_result) {
            set_error("the operator node has not been evaluated yet");
            return Tloat_Error_Unevaluated;
        }
        *out_tensor = &body.result_tensor;
        return Tloat_Success;
    }
    *out_tensor = &body.leaf_tensor;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_op(
    const Tloat_ComputeNode* node,
    Tloat_OperatorId* out_op_id) {
    if (node == nullptr || !node->body || out_op_id == nullptr) {
        set_error("the compute node or output operator id is nullptr");
        return Tloat_Error_Nullptr;
    }
    *out_op_id = node->body->op_id;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_num_inputs(
    const Tloat_ComputeNode* node,
    int* out_count) {
    if (node == nullptr || !node->body || out_count == nullptr) {
        set_error("the compute node or output count is nullptr");
        return Tloat_Error_Nullptr;
    }
    *out_count = static_cast<int>(node->body->inputs.size());
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_input(
    const Tloat_ComputeNode* node,
    const int index,
    const Tloat_ComputeNode** out_input) {
    if (node == nullptr || !node->body || out_input == nullptr) {
        set_error("the compute node or output input node is nullptr");
        return Tloat_Error_Nullptr;
    }
    const auto& inputs = node->body->inputs;
    if (index < 0 || static_cast<std::size_t>(index) >= inputs.size()) {
        set_error("the compute node input index is out of range");
        return Tloat_Error_OutOfBound;
    }
    *out_input = inputs[static_cast<std::size_t>(index)];
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_set_node_op(
    const Tloat_ComputeNode* node,
    const Tloat_OperatorId op_id) {
    if (node == nullptr || !node->body) {
        set_error("the compute node is nullptr or released");
        return Tloat_Error_Nullptr;
    }
    if (!operator_registry::get_static_instance().contains_id(op_id)) {
        set_error("the operator id is not registered");
        return Tloat_Error_NotFound;
    }
    node->body->op_id = op_id;
    node->body->has_result = false;
    node->body->result_tensor = Tloat_Tensor{};
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_set_node_inputs(
    const Tloat_ComputeNode* node,
    const Tloat_ComputeNode** inputs,
    const int n_inputs) {
    if (node == nullptr || !node->body) {
        set_error("the compute node is nullptr or released");
        return Tloat_Error_Nullptr;
    }
    std::vector<const Tloat_ComputeNode*> new_inputs;
    if (const Tloat_ReturnCodeT rc = validate_inputs(
        inputs,
        n_inputs,
        new_inputs); rc != Tloat_Success) {
        return rc;
    }

    // Reject any new input that can already reach `node`, which would form a
    // cycle in the expression DAG.
    const NodeBody* target = node->body.get();
    for (const Tloat_ComputeNode* input : new_inputs) {
        if (std::unordered_set<const NodeBody*> visited; is_reachable(
            input->body.get(),
            target,
            visited)) {
            set_error("the replacement inputs introduce a cycle");
            return Tloat_Error_GraphBuildFailed;
        }
    }

    // Commit atomically: swap in the validated links before releasing the old
    // ones, so destroying an old input chain cannot invalidate `node->body`.
    std::vector<const Tloat_ComputeNode*> old_inputs;
    old_inputs.swap(node->body->inputs);
    node->body->inputs = std::move(new_inputs);
    node->body->has_result = false;
    node->body->result_tensor = Tloat_Tensor{};
    return Tloat_Success;
}

#ifdef __cplusplus
}
#endif
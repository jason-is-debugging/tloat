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

#include <algorithm>
#include <cstdlib>
#include <cstddef>
#include <new>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "internal/include/compute_graph_impl.h"
#include "internal/include/registry/registry_types.h"
#include "internal/include/utils/error.h"

namespace {

using Node = Tloat_ComputeNode_;
using tloat::core::registry::operator_registry;
using tloat::core::utils::set_error;

void retain(const Node* node) {
    node->ref_count.fetch_add(1, std::memory_order_relaxed);
}

// Remove one downstream reference to `consumer` from `input->outputs`.
void remove_output(Node* input, Node* consumer) {
    auto& outputs = input->outputs;
    if (const auto it = std::ranges::find(outputs, consumer); it != outputs.
        end()) {
        outputs.erase(it);
    }
}

// Release one core reference to `node`, iteratively releasing core-owned
// input links when the last reference goes away. Each dying node removes
// itself from its inputs' `outputs` lists and drops one reference per input
// slot (repeated links naturally drop multiple references).
void release(Node* node) {
    if (node == nullptr) {
        return;
    }
    if (node->ref_count.fetch_sub(1, std::memory_order_acq_rel) != 1) {
        return;
    }

    std::vector<Node*> dying;
    dying.push_back(node);
    std::vector<Node*> next;
    while (!dying.empty()) {
        next.clear();
        for (Node* current : dying) {
            for (Node* input : current->inputs) {
                remove_output(input, current);
                if (input->ref_count.fetch_sub(1, std::memory_order_acq_rel)
                    == 1) {
                    next.push_back(input);
                }
            }
            delete current;
        }
        dying.swap(next);
    }
}

// Validate the caller-supplied input array and retain one core reference per
// slot, recording the link in both `out_inputs` and each input's `outputs`.
Tloat_ReturnCodeT acquire_inputs(const Tloat_ComputeNode** inputs,
                                 const int n_inputs,
                                 Node* consumer,
                                 std::vector<Node*>& out_inputs) {
    if (n_inputs <= 0) {
        set_error("invalid input count for compute node");
        return Tloat_Error_InputInvalid;
    }
    if (inputs == nullptr) {
        set_error("the input compute nodes are nullptr");
        return Tloat_Error_Nullptr;
    }
    for (int i = 0; i < n_inputs; ++i) {
        if (inputs[i] == nullptr) {
            set_error("an input compute node is null or released");
            return Tloat_Error_InputInvalid;
        }
    }
    try {
        out_inputs.clear();
        out_inputs.reserve(static_cast<std::size_t>(n_inputs));
        for (int i = 0; i < n_inputs; ++i) {
            auto* input = const_cast<Node*>(inputs[i]);
            retain(input);
            try {
                input->outputs.push_back(consumer);
                try {
                    out_inputs.push_back(input);
                } catch (...) {
                    remove_output(input, consumer);
                    throw;
                }
            } catch (...) {
                release(input);
                throw;
            }
        }
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate compute node inputs");
        return Tloat_Error_AllocationFailed;
    }
    return Tloat_Success;
}

// Check whether `target` is reachable from `node` by following input links.
// Used to reject structural mutations that would introduce a cycle.
bool is_reachable(const Node* node,
                  const Node* target,
                  std::unordered_set<const Node*>& visited) {
    if (node == nullptr || !visited.insert(node).second) {
        return false;
    }
    if (node == target) {
        return true;
    }
    for (const Node* input : node->inputs) {
        if (is_reachable(input, target, visited)) {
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
        auto* node = new Node();
        node->tensor = *tensor; // Tloat_Tensor owns a shared Tloat_Storage ref
        *out_node = node;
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
    Node* node = nullptr;
    try {
        node = new Node();
    } catch (const std::bad_alloc&) {
        set_error("failed to allocate compute node");
        return Tloat_Error_AllocationFailed;
    }
    node->op_id = op_id;
    const Tloat_ReturnCodeT rc =
        acquire_inputs(inputs, n_inputs, node, node->inputs);
    if (rc != Tloat_Success) {
        release(node);
        return rc;
    }
    *out_node = node;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_destroy_node(
    const Tloat_ComputeNode* node) {
    release(const_cast<Node*>(node));
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_copy_node(
    const Tloat_ComputeNode* node,
    Tloat_ComputeNode** out_node) {
    if (node == nullptr || out_node == nullptr) {
        set_error("the compute node or output compute node is nullptr");
        return Tloat_Error_Nullptr;
    }
    auto* handle = const_cast<Node*>(node);
    retain(handle);
    *out_node = handle;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_tensor(
    const Tloat_ComputeNode* node,
    const Tloat_Tensor** out_tensor) {
    if (node == nullptr || out_tensor == nullptr) {
        set_error("the compute node or output tensor is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (!node->inputs.empty() && !node->has_result) {
        set_error("the operator node has not been evaluated yet");
        return Tloat_Error_Unevaluated;
    }
    *out_tensor = &node->tensor;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_op(
    const Tloat_ComputeNode* node,
    Tloat_OperatorId* out_op_id) {
    if (node == nullptr || out_op_id == nullptr) {
        set_error("the compute node or output operator id is nullptr");
        return Tloat_Error_Nullptr;
    }
    *out_op_id = node->op_id;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_num_inputs(
    const Tloat_ComputeNode* node,
    int* out_count) {
    if (node == nullptr || out_count == nullptr) {
        set_error("the compute node or output count is nullptr");
        return Tloat_Error_Nullptr;
    }
    *out_count = static_cast<int>(node->inputs.size());
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_input(
    const Tloat_ComputeNode* node,
    const int index,
    const Tloat_ComputeNode** out_input) {
    if (node == nullptr || out_input == nullptr) {
        set_error("the compute node or output input node is nullptr");
        return Tloat_Error_Nullptr;
    }
    if (index < 0 || static_cast<std::size_t>(index) >= node->inputs.size()) {
        set_error("the compute node input index is out of range");
        return Tloat_Error_OutOfBound;
    }
    Node* input = node->inputs[static_cast<std::size_t>(index)];
    retain(input);
    *out_input = input;
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_set_node_op(
    const Tloat_ComputeNode* node,
    const Tloat_OperatorId op_id) {
    if (node == nullptr) {
        set_error("the compute node is nullptr or released");
        return Tloat_Error_Nullptr;
    }
    if (!operator_registry::get_static_instance().contains_id(op_id)) {
        set_error("the operator id is not registered");
        return Tloat_Error_NotFound;
    }
    auto* handle = const_cast<Node*>(node);
    handle->op_id = op_id;
    if (!handle->inputs.empty()) {
        handle->has_result = false;
        handle->tensor = Tloat_Tensor{};
    }
    return Tloat_Success;
}

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_set_node_inputs(
    const Tloat_ComputeNode* node,
    const Tloat_ComputeNode** inputs,
    const int n_inputs) {
    if (node == nullptr) {
        set_error("the compute node is nullptr or released");
        return Tloat_Error_Nullptr;
    }
    if (n_inputs <= 0) {
        set_error("invalid input count for compute node");
        return Tloat_Error_InputInvalid;
    }
    if (inputs == nullptr) {
        set_error("the input compute nodes are nullptr");
        return Tloat_Error_Nullptr;
    }
    for (int i = 0; i < n_inputs; ++i) {
        if (inputs[i] == nullptr) {
            set_error("an input compute node is null or released");
            return Tloat_Error_InputInvalid;
        }
    }

    auto* handle = const_cast<Node*>(node);
    std::unordered_set<const Node*> visited;
    for (int i = 0; i < n_inputs; ++i) {
        visited.clear();
        if (is_reachable(const_cast<Node*>(inputs[i]), handle, visited)) {
            set_error("the replacement inputs introduce a cycle");
            return Tloat_Error_GraphBuildFailed;
        }
    }

    std::vector<Node*> new_inputs;
    const Tloat_ReturnCodeT rc =
        acquire_inputs(inputs, n_inputs, handle, new_inputs);
    if (rc != Tloat_Success) {
        return rc;
    }

    std::vector<Node*> old_inputs;
    old_inputs.swap(handle->inputs);
    // Remove one `outputs` entry per old link before releasing the old
    // reference; `new_inputs` already added one entry per new link.
    for (Node* old : old_inputs) {
        remove_output(old, handle);
    }
    handle->inputs = std::move(new_inputs);
    handle->has_result = false;
    handle->tensor = Tloat_Tensor{};
    for (Node* old : old_inputs) {
        release(old);
    }
    return Tloat_Success;
}

#ifdef __cplusplus
}
#endif
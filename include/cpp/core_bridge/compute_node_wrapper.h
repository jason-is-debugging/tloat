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

#pragma once

#include <cstddef>
#include <span>
#include <utility>
#include <vector>

#include "core/compute_graph_abi.h"
#include "core/tensor_abi.h"

namespace tloat::core_bridge {

// RAII owner of one core compute-node handle.
//
// Core refcount semantics (see core/compute_graph_abi.h):
//  - Every Tloat_ComputeNode* handed out by core is a distinct caller handle;
//    this wrapper owns exactly one such handle and releases it on destruction.
//  - Copying uses t_abi_graph_copy_node (retains the same node body); moving
//    transfers the handle without touching the core refcount.
//  - A node body stays alive while any handle or parent input link references
//    it, so releasing an intermediate wrapper does not invalidate a sink.
//
// This class is intentionally a pure graph-node wrapper: no dtype-specific
// logic, no operator dispatch, no autograd. Those belong on Tensor<T> and
// the dispatcher/graph execution layer.
class ComputeNodeWrapper {
public:
    // ---------------------- Construction / lifecycle ----------------------
    ComputeNodeWrapper() = default;

    // Adopt an existing core handle. Takes ownership of one reference:
    // callers must not destroy `node` themselves afterwards. A null handle
    // produces an empty wrapper.
    explicit ComputeNodeWrapper(Tloat_ComputeNode* node) noexcept;

    // Construct a leaf node from a core tensor (t_abi_graph_add_tensor_node).
    // The core node retains a reference to the tensor's storage; the caller
    // may release its own tensor handle afterwards.
    static ComputeNodeWrapper from_tensor(const Tloat_Tensor* tensor);

    // Construct an operator node with the given input nodes
    // (t_abi_graph_add_node). Repeated input wrappers are legal.
    static ComputeNodeWrapper from_inputs(Tloat_OperatorId op_id,
                                          std::span<const ComputeNodeWrapper> inputs);

    ComputeNodeWrapper(const ComputeNodeWrapper& other);
    ComputeNodeWrapper(ComputeNodeWrapper&& other) noexcept;
    ~ComputeNodeWrapper();

    ComputeNodeWrapper& operator=(const ComputeNodeWrapper& other);
    ComputeNodeWrapper& operator=(ComputeNodeWrapper&& other) noexcept;

    // ---------------------- Handle / state ----------------------
    [[nodiscard]] Tloat_ComputeNode* get_abi_handler_ptr() const noexcept;
    [[nodiscard]] bool empty() const noexcept;
    explicit operator bool() const noexcept { return !empty(); }

    // Release the owned handle explicitly; subsequent calls leave the
    // wrapper empty. Idempotent.
    void reset() noexcept;

    // ---------------------- Inspection ----------------------
    // Returns nullptr for a node whose result has not been evaluated yet
    // (core reports Tloat_Error_Unevaluated). The returned tensor is a
    // borrowed view whose lifetime is tied to this node.
    [[nodiscard]] const Tloat_Tensor* tensor() const;

    // Leaf nodes return -1.
    [[nodiscard]] Tloat_OperatorId op_id() const;
    [[nodiscard]] int num_inputs() const;

    // Returns an independent handle (owned wrapper) for the input at `index`.
    [[nodiscard]] ComputeNodeWrapper input(int index) const;

    // ---------------------- Mutation ----------------------
    // In-place operator/input replacement; all handles to the same node body
    // observe the change. Structural mutation must not be done concurrently
    // with traversal of the same nodes.
    void set_op_id(Tloat_OperatorId op_id) const;
    void set_inputs(std::span<const ComputeNodeWrapper> inputs) const;

private:
    Tloat_ComputeNode* node_ptr_ = nullptr;
};

} // namespace tloat::core_bridge

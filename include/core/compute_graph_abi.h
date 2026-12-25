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

#pragma once

#include "core/abi_spec.h"
#include "core/operator_abi.h"
#include "core/tensor_abi.h"

// Compute graph ABI (node-level only).
//
// There is no graph object: a "graph" is only the conceptual set of nodes
// reachable from a sink handle. Callers build expression DAGs by combining
// existing node handles, and the core keeps every input link alive so a sink
// alone is sufficient to traverse or evaluate the whole expression:
//
//   x = t_abi_graph_add_node(Mul, {a, b}, 2, &x)
//   y = t_abi_graph_add_node(Mul, {x, x}, 2, &y)   // repeated inputs are legal
//
// Semantics:
//   - The graph is conceptual: there is only the node struct in core. Each
//     node holds `inputs` (owned references to upstream nodes) and `outputs`
//     (references to downstream nodes), plus its Tloat_Tensor (a value
//     reference whose Tloat_Storage is shared).
//   - Node inputs / op_id are mutable (see set_node_op / set_node_inputs).
//   - t_abi_graph_destroy_node releases only one core handle; a node and its
//     reachable subgraph stay alive as long as any handle or parent input
//     link still references them.
//   - Modifying the structure while another thread traverses the same nodes
//     is the caller's responsibility (execution assumes no concurrent
//     structural mutation, or takes a snapshot first).

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Tloat_ComputeNode_ Tloat_ComputeNode;

// ---------------------------- Construction ----------------------------

// Create a leaf node bound to `tensor`. The core retains a reference to the
// tensor's storage; the caller may destroy its own tensor handle afterwards.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_add_tensor_node(
    const Tloat_Tensor* tensor,
    Tloat_ComputeNode** out_node);

// Create an operator node whose operands are `inputs` (n_inputs >= 1).
// The same handle may appear multiple times in
// `inputs` (e.g. {x, x} for x * x): the core keeps one reference per slot,
// without copying the referenced node body.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_add_node(
    Tloat_OperatorId op_id,
    const Tloat_ComputeNode** inputs,
    int n_inputs,
    Tloat_ComputeNode** out_node);

// Release one node handle. The input links held by parent nodes keep their
// referenced bodies alive, so releasing an intermediate handle does not
// invalidate any sink that still reaches it.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_destroy_node(
    const Tloat_ComputeNode* node);

// Create an independent handle referring to the same node body as `node`.
// The core increments its internal reference count; neither the node body
// nor the underlying tensor/storage is copied. The returned handle must be
// released with t_abi_graph_destroy_node.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_copy_node(
    const Tloat_ComputeNode* node,
    Tloat_ComputeNode** out_node);

// ---------------------------- Inspection ----------------------------

// Extract the tensor backing `node`. For a leaf node this is the tensor
// passed to t_abi_graph_add_tensor_node (its storage stays owned by the node).
// For an operator node, execution is not wired up yet; this returns
// Tloat_Error_Unevaluated until graph evaluation is added.
// The returned tensor is a borrowed view; keep `node` alive while using it.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_tensor(
    const Tloat_ComputeNode* node,
    const Tloat_Tensor** out_tensor);

// Query the operator of `node`; leaf nodes return -1.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_op(
    const Tloat_ComputeNode* node,
    Tloat_OperatorId* out_op_id);

// Query the number of input slots of `node`; leaf nodes return 0.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_num_inputs(
    const Tloat_ComputeNode* node,
    int* out_count);

// Query the input handle at `index` (0 <= index < num_inputs).
// The returned handle is retained by core; the caller must release it with
// t_abi_graph_destroy_node. Repeated input slots return the same handle.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_input(
    const Tloat_ComputeNode* node,
    int index,
    const Tloat_ComputeNode** out_input);

// ---------------------------- Mutation ----------------------------

// Replace the operator of `node` in place. No copy of the node is made;
// any other handle referring to the same body sees the new operator.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_set_node_op(
    const Tloat_ComputeNode* node,
    Tloat_OperatorId op_id);

// Atomically replace all input links of `node` (n_inputs >= 1; repeated
// handles are allowed). Previous input
// links are released and the new ones are retained. The caller must ensure
// the replacement does not introduce a cycle.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_set_node_inputs(
    const Tloat_ComputeNode* node,
    const Tloat_ComputeNode** inputs,
    int n_inputs);

#ifdef __cplusplus
}
#endif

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

#pragma once

#include "core/abi_spec.h"
#include "core/operator_abi.h"
#include "core/tensor_abi.h"

// Compute graph ABI (minimal).
//
// A Tloat_ComputeNode is an opaque handle to one node owned by the core-managed
// graph. A node is either a leaf created from a tensor (including scalars such
// as 10 promoted to a tensor) or an operator node combining existing nodes:
//
//   t2 + t3 -> mul = t_abi_graph_add_node(Mul, {t2, t3})
//   t1 + mul -> ...  etc.
//
// Node ids, subgraph bitmaps, revisions, caching and execution are all core
// internals; the caller only builds the expression DAG by combining nodes and
// passes the final sink node to the core.

#ifdef __cplusplus
extern "C" {
#endif

#define TLOAT_GRAPH_MAX_NODE_INPUTS 64

typedef struct Tloat_ComputeNode_ Tloat_ComputeNode;

// Create a leaf node holding `tensor`. The core keeps a reference to the
// tensor's storage; the caller may destroy its own tensor handle afterwards.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_add_tensor_node(
    const Tloat_Tensor* tensor,
    Tloat_ComputeNode** out_node);

// Create an operator node whose operands are `inputs` (n_inputs >= 1).
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_add_node(
    Tloat_OperatorId op_id,
    const Tloat_ComputeNode** inputs,
    int n_inputs,
    Tloat_ComputeNode** out_node);

// Release a handle. Caller keeps input handles alive while the graph uses them.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_destroy_node(
    Tloat_ComputeNode* node);

// Extract the tensor backing a node. For a leaf node this is the tensor passed
// to t_abi_graph_add_tensor_node (its storage stays owned by the node).
// For an operator node, execution is not wired up yet; this returns
// Tloat_Error_Unevaluated until the graph/dispatcher evaluation is added.
// The returned tensor is a borrowed view; destroy this node only after using it.
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_tensor(
    const Tloat_ComputeNode* node,
    const Tloat_Tensor** out_tensor);

// Inspect a node (debugging / dispatcher-only single-op execution).
Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_op(
    const Tloat_ComputeNode* node,
    Tloat_OperatorId* out_op_id);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_num_inputs(
    const Tloat_ComputeNode* node,
    int* out_count);

Tloat_ReturnCodeT TLOAT_CORE_API t_abi_graph_get_node_input(
    const Tloat_ComputeNode* node,
    int index,
    const Tloat_ComputeNode** out_input);

#ifdef __cplusplus
}
#endif

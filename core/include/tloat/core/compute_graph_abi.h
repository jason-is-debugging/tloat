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

#include "tloat/core/abi_spec.h"
#include "tloat/core/operator_abi.h"
#include "tloat/core/tensor_abi.h"


#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Opaque compute-graph node handle.
 * @ingroup tloat_core_abi
 * @details There is no graph object: a "graph" is only the conceptual set of
 * nodes reachable from a sink handle. Callers build expression DAGs by
 * combining existing node handles, and the core keeps every input link alive
 * so a sink alone is sufficient to traverse or evaluate the whole expression:
 * @note Illustration: query @c "Mul" via t_abi_operator_lookup, then pass
 * its operator ID to t_abi_graph_add_node; repeated input handles (such as
 * `x, x` for `x * x`) are legal and each slot retains one core reference.
 * Semantics:
 *   - The graph is conceptual: there is only the node struct in core. Each
 *     node holds `inputs` (core references to upstream nodes) and `outputs`
 *     (non-owning references to downstream nodes), plus its Tloat_Tensor
 *     (a value reference whose Tloat_Storage is shared).
 *   - Node inputs and op_id are mutable (see @ref
 *     t_abi_graph_set_node_op and @ref t_abi_graph_set_node_inputs).
 *   - t_abi_graph_destroy_node releases only one core handle; a node and its
 *     reachable subgraph stay alive as int64_t as any handle or parent input
 *     link still references them.
 *   - Modifying the structure while another thread traverses the same nodes
 *     is the caller's responsibility (execution assumes no concurrent
 *     structural mutation, or takes a snapshot first).
 * @note Destroy a handle with t_abi_graph_destroy_node; the core reference
 * count tracks caller handles plus core input links.
 * @see t_abi_graph_destroy_node
 */
typedef struct Tloat_ComputeNode_ Tloat_ComputeNode;

// ---------------------------- Construction ----------------------------

/** @brief Create a leaf node bound to @p tensor, retaining a shared storage
 *  reference.
 *  @ingroup tloat_core_abi
 *  @details The core retains a reference to the tensor's storage; the caller
 *  may destroy its own tensor handle afterwards.
 *  @param[in] tensor (in-borrowed) Non-null tensor whose value is copied into
 *  the new node; the copy holds its own shared storage reference.
 *  @param[out] out_node (out-retained-caller-owned) New leaf handle; release
 *  with t_abi_graph_destroy_node.
 *  @pre @p tensor != nullptr and @p out_node != nullptr.
 *  @post New node has ref_count=1, op_id=-1, no inputs and has_result=false.
 *  @return @c Tloat_Success, @c Tloat_Error_Nullptr, or
 *  @c Tloat_Error_AllocationFailed.
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_add_tensor_node(
    const Tloat_Tensor* tensor,
    Tloat_ComputeNode** out_node);

/** @brief Create an operator node retaining one core reference per input slot.
 *  @ingroup tloat_core_abi
 *  @details The same handle may appear multiple times in @p inputs
 *  (e.g. {x, x} for x * x): the core keeps one reference per slot,
 *  without copying the referenced node body.
 *  @param[in] op_id Registered operator ID for the new node.
 *  @param[in] inputs (in-borrowed) Non-null array of @p n_inputs non-null
 *  node handles; the core retains one reference per slot.
 *  @param[in] n_inputs Number of input slots; must be >= 1.
 *  @param[out] out_node (out-retained-caller-owned) New operator node handle;
 *  release with t_abi_graph_destroy_node.
 *  @pre @p out_node != nullptr, @p n_inputs >= 1, @p inputs != nullptr,
 *  @p inputs[i] != nullptr for all slots;
 *  @post @p op_id is set and input links are recorded; on failure the
 *  partially built node is rolled back. Caller keeps its own input handles.
 *  @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 *  @c Tloat_Error_InputInvalid, or @c Tloat_Error_AllocationFailed.
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_add_node(
    Tloat_OperatorId op_id,
    const Tloat_ComputeNode** inputs,
    int32_t n_inputs,
    Tloat_ComputeNode** out_node);

/** @brief Release one caller node handle.
 *  @ingroup tloat_core_abi
 *  @details The input links held by parent nodes keep their referenced bodies
 *  alive, so releasing an intermediate handle does not invalidate any sink
 *  that still reaches it. When the last core reference goes away, reachable
 *  input links are released in cascade.
 *  @param[in,out] node (in-out-mutable) Live node handle to release; nullptr
 *  is a no-op.
 *  @pre @p node is nullptr or a live handle; no concurrent structural
 *  mutation against traversal of the same nodes.
 *  @post Core reference count decreases by one; sinks reaching the node stay
 *  valid.
 *  @return @c Tloat_Success.
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_destroy_node(
    const Tloat_ComputeNode* node);

/** @brief Create an independent handle sharing the same node body as @p node.
 *  @ingroup tloat_core_abi
 *  @details The core increments its internal reference count; neither the
 *  node body nor the underlying tensor/storage is copied. The returned
 *  handle must be released with t_abi_graph_destroy_node.
 *  @param[in] node (in-borrowed) Non-null handle whose body is shared.
 *  @param[out] out_node (out-retained-caller-owned) Independent alias handle;
 *  release with t_abi_graph_destroy_node.
 *  @pre @p node != nullptr and @p out_node != nullptr.
 *  @post Core reference count increases by one; no body, tensor or storage
 *  copy occurs.
 *  @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_copy_node(
    Tloat_ComputeNode* node,
    Tloat_ComputeNode** out_node);

// ---------------------------- Inspection ----------------------------

/** @brief Retrieve the tensor backing @p node.
 *  @ingroup tloat_core_abi
 *  @details For a leaf node this is the tensor passed to
 *  t_abi_graph_add_tensor_node (its storage stays owned by the node).
 *  For an operator node, execution is not wired up yet; this returns
 *  Tloat_Error_Unevaluated until graph evaluation is added.
 *  The returned tensor aliases @p node's stored tensor; keep @p node alive
 *  while using it and do not destroy the returned pointer.
 *  @param[in] node (in-borrowed) Non-null node to inspect.
 *  @param[out] out_tensor (out-borrowed-view) Mutable alias of the node's
 *  bound tensor; no retain occurs, so keep @p node alive while using it.
 *  @pre @p node != nullptr and @p out_tensor != nullptr; operator nodes
 *  require `inputs.empty() || has_result`.
 *  @post @p *out_tensor aliases the node's stored tensor.
 *  @return @c Tloat_Success, @c Tloat_Error_Nullptr, or
 *  @c Tloat_Error_Unevaluated.
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_get_node_tensor(
    Tloat_ComputeNode* node,
    Tloat_Tensor** out_tensor);

/** @brief Query the operator ID of @p node (-1 for leaves).
 *  @ingroup tloat_core_abi
 *  @param[in] node (in-borrowed) Non-null node to inspect.
 *  @param[out] out_op_id (in-out-mutable) Caller storage receiving the
 *  node's operator ID.
 *  @pre @p node != nullptr and @p out_op_id != nullptr.
 *  @post @p *out_op_id equals the node's operator ID.
 *  @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_get_node_op(
    const Tloat_ComputeNode* node,
    Tloat_OperatorId* out_op_id);

/** @brief Query the number of input slots of @p node (0 for leaves).
 *  @ingroup tloat_core_abi
 *  @param[in] node (in-borrowed) Non-null node to inspect.
 *  @param[out] out_count (in-out-mutable) Caller storage receiving the
 *  input slot count.
 *  @pre @p node != nullptr and @p out_count != nullptr.
 *  @return @c Tloat_Success or @c Tloat_Error_Nullptr.
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_get_node_num_inputs(
    const Tloat_ComputeNode* node,
    int32_t* out_count);

/** @brief Retrieve the retained handle for the input at @p index.
 *  @ingroup tloat_core_abi
 *  @details The returned handle is retained by core; the caller must release
 *  it with t_abi_graph_destroy_node. Repeated input slots return the same
 *  handle.
 *  @param[in] node (in-borrowed) Non-null node to inspect.
 *  @param[in] index Zero-based input slot index.
 *  @param[out] out_input (out-retained-caller-owned) Retained upstream node
 *  handle; release with t_abi_graph_destroy_node.
 *  @pre @p node != nullptr, @p out_input != nullptr and
 *  `0 <= index < num_inputs`.
 *  @post The upstream node's core reference count increases by one.
 *  @return @c Tloat_Success, @c Tloat_Error_Nullptr, or
 *  @c Tloat_Error_OutOfBound.
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_get_node_input(
    const Tloat_ComputeNode* node,
    int32_t index,
    const Tloat_ComputeNode** out_input);

// ---------------------------- Mutation ----------------------------

/** @brief Replace the operator of @p node in place.
 *  @ingroup tloat_core_abi
 *  @details No copy of the node is made; any other handle referring to the
 *  same body sees the new operator.
 *  @param[in,out] node (in-out-mutable) Non-null node to modify.
 *  @param[in] op_id Registered operator ID to install.
 *  @pre @p node != nullptr and @p op_id is registered.
 *  @post @p op_id is written; if input nodes exist, has_result becomes false
 *  and the bound tensor is reset, invalidating any prior
 *  t_abi_graph_get_node_tensor result. All alias handles see the change.
 *  @return @c Tloat_Success, @c Tloat_Error_Nullptr, or
 *  @c Tloat_Error_NotFound.
 *  @see t_abi_graph_get_node_tensor
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_set_node_op(
    const Tloat_ComputeNode* node,
    Tloat_OperatorId op_id);

/** @brief Atomically replace all input links of @p node.
 *  @ingroup tloat_core_abi
 *  @details Previous input links are released and the new ones are retained.
 *  The caller must ensure the replacement does not introduce a cycle; the
 *  core checks reachability and rejects cycles with
 *  @c Tloat_Error_GraphBuildFailed.
 *  @param[in,out] node (in-out-mutable) Non-null node whose links are
 *  replaced.
 *  @param[in] inputs (in-borrowed) Non-null array of @p n_inputs non-null
 *  handles (repeated handles allowed); one core reference is retained per
 *  slot.
 *  @param[in] n_inputs Number of input slots; must be >= 1.
 *  @pre @p node != nullptr, @p n_inputs >= 1, @p inputs != nullptr,
 *  @p inputs[i] != nullptr for all slots, replacement introduces no cycle,
 *  and no concurrent structural mutation of the same nodes occurs.
 *  @post New links are retained before old links are released;
 *  has_result becomes false and the bound tensor is reset, invalidating any
 *  prior t_abi_graph_get_node_tensor result; an unreachable old subgraph
 *  may be freed.
 *  @return @c Tloat_Success, @c Tloat_Error_Nullptr,
 *  @c Tloat_Error_InputInvalid, @c Tloat_Error_GraphBuildFailed, or
 *  @c Tloat_Error_AllocationFailed.
 *  @see t_abi_graph_get_node_tensor
 */
TloatM_Core_Abi Tloat_ReturnCodeT t_abi_graph_set_node_inputs(
    const Tloat_ComputeNode* node,
    const Tloat_ComputeNode** inputs,
    int32_t n_inputs);

#ifdef __cplusplus
}
#endif
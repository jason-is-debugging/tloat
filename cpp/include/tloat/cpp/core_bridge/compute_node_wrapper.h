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

#include "tloat/cpp/core_bridge/tensor_data_wrapper.h"
#include "tloat/core/compute_graph_abi.h"
#include "tloat/core/tensor_abi.h"

namespace tloat::core_bridge {
/** @defgroup tloat_cpp_core_bridge C++ core bridge
 *  @brief RAII bridge wrappers over Tloat core C ABI handles.
 */

/** @brief RAII owner of one core compute-node handle.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Owns exactly one `Tloat_ComputeNode*` caller handle, released via
 *  t_abi_graph_destroy_node on destruction or reset
 *  (`cpp/core_bridge/compute_node_wrapper.cpp:106-110`).
 *  Core refcount semantics (see core/compute_graph_abi.h):
 *  - Every Tloat_ComputeNode* handed out by core is a distinct caller handle;
 *    this wrapper owns exactly one such handle and releases it on destruction.
 *  - Copying uses t_abi_graph_copy_node (retains the same node body);
 *    moving transfers the handle without touching the core refcount.
 *  - A node body stays alive while any handle or parent input link references
 *    it, so releasing an intermediate wrapper does not invalidate a sink.
 *
 *  This class is intentionally a pure graph-node wrapper: no dtype-specific
 *  logic, no operator dispatch, no autograd. Those belong on Tensor<T> and
 *  the dispatcher/graph execution layer.
 *  Exception policy: core ABI status codes are converted to tloat::Error via
 *  check_abi or thrown directly for pre-checks, except the adopting
 *  constructor, move operations, get_abi_handler_ptr, empty, operator
 *  bool and reset, which are noexcept.
 *  @note Structural mutation must not be performed concurrently with
 *  traversal of the same nodes (core/compute_graph_abi.h).
 *  @see tloat::Error, t_abi_graph_destroy_node
 */
class ComputeNodeWrapper {
public:
    /** @brief Construct an empty wrapper with no core handle.
     *  @post `empty()` is true; no core call or retain/release occurs.
     */
    ComputeNodeWrapper() = default;

    /** @brief Adopt an existing core handle with transfer of ownership.
     *  @param[in] node (in-out-mutable) Caller-owned handle whose ownership
     *  is transferred to this wrapper; no retain/release call occurs
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:28-30`). A null handle
     *  produces an empty wrapper.
     *  @pre @p node is nullptr or a live `Tloat_ComputeNode*` handle
     *  returned by core.
     *  @warning Transfer is irrevocable: do not pass the same handle to
     *  another wrapper or destroy it separately.
     *  @post This wrapper owns `node` and releases it via
     *  t_abi_graph_destroy_node on destruction or reset; the caller must not
     *  destroy `node` afterwards.
     */
    explicit ComputeNodeWrapper(Tloat_ComputeNode* node) noexcept;

    /** @brief Construct a leaf node from a core tensor.
     *  @details Calls t_abi_graph_add_tensor_node; the core copies the tensor
     *  value and retains a reference to the tensor's storage, so the caller
     *  may release its own tensor handle afterwards.
     *  @param[in] tensor (in-borrowed) Core tensor read by
     *  t_abi_graph_add_tensor_node (`core/src/compute_graph_abi.cpp:164`);
     *  no retain of the caller's handle occurs.
     *  @post Owns one new `Tloat_ComputeNode*` caller handle; release it via
     *  t_abi_graph_destroy_node.
     *  @throws tloat::Error For @c Tloat_Error_Nullptr
     *  (`core/src/compute_graph_abi.cpp:159-160` via check_abi at
     *  `cpp/src/core_bridge/compute_node_wrapper.cpp:35-36`) or
     *  @c Tloat_Error_AllocationFailed
     *  (`core/src/compute_graph_abi.cpp:167-169`).
     */
    static ComputeNodeWrapper from_tensor(const Tloat_Tensor* tensor);

    /** @brief Construct an operator node with the given input wrappers.
     *  @details Calls t_abi_graph_add_node; repeated input wrappers are legal,
     *  with one core input link retained per slot.
     *  @param[in] op_id Registered core operator ID.
     *  @param[in] inputs (in-borrowed) Input wrappers whose handles are read
     *  for the call (`cpp/src/core_bridge/compute_node_wrapper.cpp:41-53`,
     *  `core/src/compute_graph_abi.cpp:109`); core retains one reference per
     *  slot, the wrappers themselves are not retained or modified.
     *  @pre `inputs` must be non-empty, every element non-empty, `op_id`
     *  must be registered, and the links must not introduce a cycle
     *  (`core/src/compute_graph_abi.cpp:114-115,192-193`).
     *  @post On success owns one new `Tloat_ComputeNode*` caller handle;
     *  release it via t_abi_graph_destroy_node. On failure partially
     *  retained input links are rolled back
     *  (`core/src/compute_graph_abi.cpp:192-193`)
     *  and the caller keeps its own input handles.
     *  @throws tloat::Error For @c Tloat_Error_Nullptr on an empty input
     *  wrapper (`cpp/src/core_bridge/compute_node_wrapper.cpp:47-48`) or from
     *  t_abi_graph_add_node (`core/src/compute_graph_abi.cpp:93-94` via
     *  check_abi at `cpp/src/core_bridge/compute_node_wrapper.cpp:54-56`);
     *  for @c Tloat_Error_InputInvalid
     *  (`core/src/compute_graph_abi.cpp:90-91,99-100`) or
     *  @c Tloat_Error_AllocationFailed
     *  (`core/src/compute_graph_abi.cpp:85-87,122-125,183-186`).
     */
    static ComputeNodeWrapper from_inputs(Tloat_OperatorId op_id,
                                          std::span<const ComputeNodeWrapper>
                                          inputs);

    /** @brief Copy-construct a wrapper sharing the same node body.
     *  @details Uses t_abi_graph_copy_node when `other` is non-empty; no node
     *  body, tensor or storage copy occurs. But a `retain` happens. A new
     *  reference will link the inner-core storage (node)
     *  @param[in] other (in-borrowed) Wrapper whose handle is read and
     *  retained by core (`cpp/src/core_bridge/compute_node_wrapper.cpp:62-63`,
     *  `core/src/compute_graph_abi.cpp:213-215`).
     *  @post This wrapper owns a distinct caller handle; `other` keeps its
     *  own handle.
     *  @throws tloat::Error For @c Tloat_Error_Nullptr from
     *  t_abi_graph_copy_node (`core/src/compute_graph_abi.cpp:209-210` via
     *  check_abi at `cpp/src/core_bridge/compute_node_wrapper.cpp:64-65`).
     */
    ComputeNodeWrapper(const ComputeNodeWrapper& other);
    /** @brief Move-construct by transferring the owned handle.
     *  @param[in,out] other (in-out-mutable) Wrapper left empty; core
     *  refcount is unchanged
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:68-69`).
     *  @post `other.empty()` is true; this wrapper owns the previous handle
     *  of `other`.
     */
    ComputeNodeWrapper(ComputeNodeWrapper&& other) noexcept;
    /** @brief Release the owned core handle, if any.
     *  @post Calls t_abi_graph_destroy_node
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:106-110`).
     */
    ~ComputeNodeWrapper();

    /** @brief Copy-assign a shared handle to this wrapper.
     *  @details Copies via t_abi_graph_copy_node before releasing the old
     *  handle, so self-assignment and aliasing node bodies are safe.
     *  @param[in] other (in-borrowed) Wrapper whose handle is read and
     *  retained by core (`cpp/src/core_bridge/compute_node_wrapper.cpp:78-80`,
     *  `core/src/compute_graph_abi.cpp:213-215`).
     *  @post This wrapper owns a distinct handle; its previous handle is
     *  released with t_abi_graph_destroy_node
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:83-85`).
     *  @throws tloat::Error For @c Tloat_Error_Nullptr from
     *  t_abi_graph_copy_node (`core/src/compute_graph_abi.cpp:209-210` via
     *  check_abi at `cpp/src/core_bridge/compute_node_wrapper.cpp:79-81`).
     */
    ComputeNodeWrapper& operator=(const ComputeNodeWrapper& other);
    /** @brief Move-assign by releasing the current handle and adopting `other`.
     *  @param[in,out] other (in-out-mutable) Wrapper left empty; core
     *  refcount is unchanged
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:93-95`).
     *  @post Previous handle is released; this wrapper owns the previous
     *  handle of `other`.
     */
    ComputeNodeWrapper& operator=(ComputeNodeWrapper&& other) noexcept;

    // ---------------------- Handle / state ----------------------
    /** @brief Return the core handle without retaining.
     *  @return (out-borrowed-view) The internal `node_ptr_` alias bound to
     *  `*this`, or nullptr when empty; no retain occurs
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:98-100`).
     *  @warning The getter does not retain the handle. The alias is
     *  invalidated by reset(), destruction or move-from
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:106-110`); keep the
     *  node body alive and do not destroy the pointer via
     *  t_abi_graph_destroy_node.
     */
    [[nodiscard]] Tloat_ComputeNode* get_abi_handler_ptr() const noexcept;
    /** @brief Query whether the wrapper holds no core handle.
     *  @return true when `node_ptr_` is nullptr
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:103-105`).
     */
    [[nodiscard]] bool empty() const noexcept;
    /** @brief Query whether the wrapper holds a core handle.
     *  @return `!empty()`.
     */
    explicit operator bool() const noexcept {
        return !empty();
    }

    /** @brief Release the owned handle explicitly.
     *  @details Idempotent: subsequent calls leave the wrapper empty.
     *  @post Calls t_abi_graph_destroy_node and sets `node_ptr_` to nullptr
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:107-110`).
     */
    void reset() noexcept;

    // ---------------------- Inspection ----------------------
    /** @brief Return the node's bound tensor without retaining.
     *  @details Returns nullptr for an unevaluated operator node (core reports
     *  @c Tloat_Error_Unevaluated), which is mapped to nullptr rather than
     *  thrown (`cpp/src/core_bridge/compute_node_wrapper.cpp:119-122`).
     *  @pre The wrapper must be non-empty.
     *  @return (out-borrowed-view) Pointer to the node's tensor bound to
     *  the node body referenced by `node_ptr_`
     *  (`core/src/compute_graph_abi.cpp:230`), or nullptr when unevaluated;
     *  no retain occurs, so keep that node body alive while using the
     *  tensor and do not destroy it through this pointer.
     *  @throws tloat::Error For @c Tloat_Error_Nullptr only, on an empty
     *  wrapper (`cpp/src/core_bridge/compute_node_wrapper.cpp:114-116`,
     *  `core/src/compute_graph_abi.cpp:221-222`).
     *  @note Any prior pointer from tensor() is invalidated by set_op_id or
     *  set_inputs (`core/src/compute_graph_abi.cpp:287-289,342-343`).
     */
    [[nodiscard]] const Tloat_Tensor* tensor_ptr() const;

    /** @brief Return a mutable borrowed pointer to the node's bound tensor.
     *  @pre The wrapper must be non-empty.
     *  @return (out-borrowed-view) Mutable pointer to the node's tensor bound
     *  to the node body referenced by `node_ptr_`, or nullptr when
     *  unevaluated; no retain occurs, so keep that node body alive while
     *  using the tensor and do not destroy it through this pointer.
     *  @throws tloat::Error For @c Tloat_Error_Nullptr on an empty wrapper.
     *  @note Any prior pointer from tensor_ptr() is invalidated by set_op_id
     *  or set_inputs.
     */
    [[nodiscard]] Tloat_Tensor* tensor_ptr();

    /** @brief Return a shared-ownership wrapper of the node's bound tensor.
     *  @return (out-retained-caller-owned) `TensorDataWrapper` holding a new
     *  tensor handle copied via t_abi_tensor_copy (shares the same storage with
     *  independent metadata), or an empty wrapper for an unevaluated operator
     *  node. The returned wrapper does not depend on the node's lifetime beyond
     *  its storage block.
     */
    [[nodiscard]] TensorDataWrapper tensor_wrapper() const;

    /** @brief Query the node's operator ID.
     *  @pre The wrapper must be non-empty.
     *  @return The core operator ID; leaf nodes return -1
     *  (`core/src/compute_graph_abi.cpp:240`).
     *  @throws tloat::Error For @c Tloat_Error_Nullptr on an empty wrapper
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:128-130`) or from
     *  t_abi_graph_get_node_op (`core/src/compute_graph_abi.cpp:237-238` via
     *  check_abi at `cpp/src/core_bridge/compute_node_wrapper.cpp:134-135`).
     */
    [[nodiscard]] Tloat_OperatorId op_id() const;
    /** @brief Query the number of input slots of the node.
     *  @pre The wrapper must be non-empty.
     *  @return Number of input slots; leaf nodes return 0
     *  (`core/src/compute_graph_abi.cpp:251`).
     *  @throws tloat::Error For @c Tloat_Error_Nullptr on an empty wrapper
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:140-142`) or from
     *  t_abi_graph_get_node_num_inputs
     *  (`core/src/compute_graph_abi.cpp:248-249` via check_abi at
     *  `cpp/src/core_bridge/compute_node_wrapper.cpp:145-146`).
     */
    [[nodiscard]] int32_t num_inputs() const;

    /** @brief Return a distinct wrapper retaining the input at `index`.
     *  @pre The wrapper must be non-empty and `0 <= index < num_inputs()`
     *  (`core/src/compute_graph_abi.cpp:263-264`).
     *  @return A wrapper owning one retained core handle for the input
     *  (`out-retained-caller-owned` obtained at
     *  `core/src/compute_graph_abi.cpp:268`, destroy with
     *  t_abi_graph_destroy_node); repeated slots yield distinct wrappers
     *  (each retaining one reference) whose underlying `Tloat_ComputeNode*`
     *  values are equal (`core/tests/compute_graph_abi_test.cpp:273`).
     *  @throws tloat::Error For @c Tloat_Error_Nullptr on an empty wrapper
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:152-154`) or from
     *  t_abi_graph_get_node_input
     *  (`core/src/compute_graph_abi.cpp:260-261` via check_abi at
     *  `cpp/src/core_bridge/compute_node_wrapper.cpp:157-158`), and for
     *  @c Tloat_Error_OutOfBound (`core/src/compute_graph_abi.cpp:263-264`).
     */
    [[nodiscard]] ComputeNodeWrapper input(int32_t index) const;

    // ---------------------- Mutation ----------------------
    /** @brief Replace the node's operator ID in place.
     *  @details All handles to the same node body observe the change; no copy
     *  of the node is made. Structural mutation must not be done concurrently
     *  with traversal of the same nodes.
     *  @param[in] op_id Registered core operator ID.
     *  @pre The wrapper must be non-empty and `op_id` must be registered
     *  (`core/src/compute_graph_abi.cpp:277-281`).
     *  @post `op_id` is written; if the node has input links, `has_result` is
     *  cleared and `tensor` is reset
     *  (`core/src/compute_graph_abi.cpp:285-289`),
     *  invalidating `has_result` and any previously returned tensor() pointer.
     *  @throws tloat::Error For @c Tloat_Error_Nullptr on an empty wrapper
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:162-164`) or from
     *  t_abi_graph_set_node_op (`core/src/compute_graph_abi.cpp:277-278` via
     *  check_abi at `cpp/src/core_bridge/compute_node_wrapper.cpp:167-168`),
     *  and for @c Tloat_Error_NotFound
     *  (`core/src/compute_graph_abi.cpp:280-281`).
     */
    void set_op_id(Tloat_OperatorId op_id) const;
    /** @brief Atomically replace all input links of the node in place.
     *  @details New input links are retained before old links are released;
     *  all handles to the same node body observe the change. Structural
     *  mutation must not be done concurrently with traversal of the same
     *  nodes.
     *  @param[in] inputs (in-borrowed) Non-empty wrappers whose handles are
     *  read for the call
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:176-188`,
     *  `core/src/compute_graph_abi.cpp:329`); core retains one reference per
     *  slot, the wrappers themselves are not retained or modified.
     *  @pre This wrapper and every element of `inputs` must be non-empty,
     *  and the replacement links must not introduce a cycle
     *  (`core/src/compute_graph_abi.cpp:297-322`).
     *  @post `has_result` is cleared and `tensor` is reset
     *  (`core/src/compute_graph_abi.cpp:342-343`), invalidating `has_result`
     *  and any previously returned tensor() pointer; unreachable old
     *  subgraph nodes may be released.
     *  @throws tloat::Error For @c Tloat_Error_Nullptr on an empty wrapper or
     *  empty input
     *  (`cpp/src/core_bridge/compute_node_wrapper.cpp:172-174,179-181`)
     *  or from t_abi_graph_set_node_inputs
     *  (`core/src/compute_graph_abi.cpp:297-298,303-304` via check_abi at
     *  `cpp/src/core_bridge/compute_node_wrapper.cpp:186-188`); for
     *  @c Tloat_Error_InputInvalid
     *  (`core/src/compute_graph_abi.cpp:300-301,309-310,90-91,99-100`),
     *  @c Tloat_Error_GraphBuildFailed
     *  (`core/src/compute_graph_abi.cpp:320-322`), or
     *  @c Tloat_Error_AllocationFailed
     *  (`core/src/compute_graph_abi.cpp:123-124`).
     */
    void set_inputs(std::span<const ComputeNodeWrapper> inputs) const;


private:
    Tloat_ComputeNode* node_ptr_ = nullptr;
};

} // namespace tloat::core_bridge
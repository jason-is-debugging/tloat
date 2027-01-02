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
#include <initializer_list>
#include <span>
#include <string>
#include <type_traits>

#include "tloat/cpp/datatype.h"
#include "tloat/cpp/tensor_item.h"
#include "tloat/cpp/core_bridge/compute_node_wrapper.h"
#include "tloat/cpp/core_bridge/operator_wrapper.h"
#include "tloat/cpp/core_bridge/device_wrapper.h"
#include "tloat/cpp/tensor_traits.h"

namespace tloat {

// ---------------------------- Tensor ----------------------------
//
// An autograd-capable tensor: the object itself is a handle to a core compute
// graph node (ComputeNodeWrapper), not a plain value buffer. Leaf nodes carry
// the bound Tloat_Tensor (data + shape + stride + dtype + device); operator
// nodes carry their inputs and op_id, and their result tensor becomes visible
// once graph evaluation runs. The element type T is a compile-time assertion
// about how to interpret the node's raw bytes, checked against the runtime
// dtype via ElementTraits<T>::dtype_name.

/** @brief Typed handle to an autograd-capable core compute graph node.
 *  You can consider it as another wrapper of ComputeNodeWrapper.
 *  @ingroup tloat_cpp_frontend
 *  @details The object itself is a handle to a core compute graph node
 *  (@c tloat::core_bridge::ComputeNodeWrapper), not a plain value buffer. Leaf
 *  nodes carry the bound Tloat_Tensor (data + shape + stride + dtype +
 *  device); operator nodes carry their inputs and op_id, and their result
 *  tensor becomes visible once graph evaluation runs. The element type T is
 *  a compile-time assertion about how to interpret the node's raw bytes,
 *  checked against the runtime dtype via @c ElementTraits<T>::dtype_name.
 *  Constructors are declared only; their runtime behavior is unspecified.
 *  @tparam T Element type satisfying @c TensorElement and
 *  @c HasElementTraits.
 */
template <TensorElement T>
class Tensor {
    static_assert(HasElementTraits<T>,
                  "Tensor<T> requires an ElementTraits<T> specialization "
                  "mapping T to a registered core datatype name");

public:
    using element_type = T;
    using value_type = std::remove_cv_t<T>;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;

    // ---------------------- Construction / lifecycle ----------------------
    Tensor();
    /** @brief Construct a Tensor from a core compute node wrapper.
     *  @ingroup tloat_cpp_frontend
     *  @param[in] node core_bridge::ComputeNodeWrapper bound to the node
     *  carrying this tensor's data.
     *  @details Declared only: constructors verify that
     *  @c ElementTraits<T>::dtype_name resolves to the node tensor's dtype and
     *  that @c sizeof(T) / @c alignof(T) match the registered metadata.
     */
    explicit Tensor(const core_bridge::ComputeNodeWrapper& node);
    /** @brief Copy-construct a Tensor.
     *  @ingroup tloat_cpp_frontend
     *  @param[in] other Tensor to copy.
     *  @details Declared only: constructors verify that
     *  @c ElementTraits<T>::dtype_name resolves to the node tensor's dtype and
     *  that @c sizeof(T) / @c alignof(T) match the registered metadata.
     */
    Tensor(const Tensor& other);
    /** @brief Move-construct a Tensor.
     *  @ingroup tloat_cpp_frontend
     *  @param[in] other Tensor to move from.
     *  @details Declared only: constructors verify that
     *  @c ElementTraits<T>::dtype_name resolves to the node tensor's dtype and
     *  that @c sizeof(T) / @c alignof(T) match the registered metadata.
     */
    Tensor(Tensor&& other) noexcept;
    /** @brief Destroy a Tensor.
     *  @ingroup tloat_cpp_frontend
     */
    ~Tensor();

    /** @brief Copy-assign another Tensor.
     *  @ingroup tloat_cpp_frontend
     *  @param[in] other Tensor to copy.
     *  @return @c *this.
     */
    Tensor& operator=(const Tensor& other);
    /** @brief Move-assign another Tensor.
     *  @ingroup tloat_cpp_frontend
     *  @param[in] other Tensor to move from.
     *  @return @c *this.
     */
    Tensor& operator=(Tensor&& other) noexcept;

    // ---------------------- Core handle access ----------------------
    /** @brief Access the underlying core compute node wrapper.
     *  @ingroup tloat_cpp_frontend
     *  @return @c const core_bridge::ComputeNodeWrapper& aliasing the member
     *  held by @c *this (out-borrowed-view; lifetime tied to @c *this).
     */
    [[nodiscard]] const core_bridge::ComputeNodeWrapper&
    compute_node() const noexcept;

    // ---------------------- Metadata ----------------------
    /** @brief Query the number of dimensions of the node tensor.
     *  @ingroup tloat_cpp_frontend
     *  @return Tensor rank as @c int32_t.
     */
    [[nodiscard]] int64_t ndim() const;
    /** @brief Query the value of the given dimension.
     *  @ingroup tloat_cpp_frontend
     *  @param[in] index Dimension index.
     *  @return Value of dimension @p index as @c int32_t.
     */
    [[nodiscard]] int64_t dim(int32_t index) const;
    /** @brief Query the total number of elements.
     *  @ingroup tloat_cpp_frontend
     *  @return Element count as @c std::int64_t.
     */
    [[nodiscard]] std::int64_t numel() const;
    /** @brief Query the total byte size of the tensor data.
     *  @ingroup tloat_cpp_frontend
     *  @return Byte count as @c std::int64_t.
     */
    [[nodiscard]] std::int64_t nbytes() const;
    /** @brief Query the core datatype identifier of the node tensor.
     *  @ingroup tloat_cpp_frontend
     *  @return @c Tloat_DataTypeId of the node tensor.
     */
    [[nodiscard]] Tloat_DataTypeId dtype_id() const;

    [[nodiscard]] Datatype dtype() const;

    /** @brief Query whether the node tensor is contiguous.
     *  @ingroup tloat_cpp_frontend
     *  @return @c true if contiguous, @c false otherwise.
     */
    [[nodiscard]] bool is_contiguous() const;
    /** @brief Query whether two Tensors share core storage.
     *  @ingroup tloat_cpp_frontend
     *  @param[in] other Tensor to compare against.
     *  @return @c true if storage is shared with @p other, @c false otherwise.
     */
    [[nodiscard]] bool shares_storage(const Tensor& other) const;

    // ---------------------- Typed host access ----------------------
    // Reads/writes the node's underlying tensor; available only after the
    // node has a result (leaf nodes always do). Assumes host-accessible
    // storage; device-resident tensors require an explicit transfer first.
    /** @brief Obtain a typed span over the node's underlying tensor data.
     *  @ingroup tloat_cpp_frontend
     *  @details Reads/writes the node's underlying tensor; available only
     *  after the node has a result (leaf nodes always do). Assumes
     *  host-accessible storage; device-resident tensors require an explicit
     *  transfer first.
     *  @pre The node has a result (leaf nodes always do) and its storage is
     *  host-accessible.
     *  @return @c std::span<const T> aliasing the node's tensor data
     *  (out-borrowed-view).
     */
    [[nodiscard]] std::span<const T> data() const;
    /** @brief Obtain a mutable typed span over the node's tensor data.
     *  @ingroup tloat_cpp_frontend
     *  @details Reads/writes the node's underlying tensor; available only
     *  after the node has a result (leaf nodes always do). Assumes
     *  host-accessible storage; device-resident tensors require an explicit
     *  transfer first.
     *  @pre The node has a result (leaf nodes always do) and its storage is
     *  host-accessible.
     *  @return @c std::span<T> aliasing the node's tensor data
     *  (out-borrowed-view).
     */
    [[nodiscard]] std::span<T> data();

    /** @brief Access the element at a linear index (read-only).
     *  @ingroup tloat_cpp_frontend
     *  @param[in] linear_index Linear element index.
     *  @pre The node has a result and its storage is host-accessible.
     *  @note Runtime index range and error behavior are UNKNOWN
     *  (declared only).
     *  @return @c const T& aliasing the element at @p linear_index
     *  (out-borrowed-view).
     */
    [[nodiscard]] TensorItem<T> at(std::int64_t linear_index) const;
    /** @brief Access the element at a linear index (mutable).
     *  @ingroup tloat_cpp_frontend
     *  @param[in] linear_index Linear element index.
     *  @pre The node has a result and its storage is host-accessible.
     *  @note Runtime index range and error behavior are UNKNOWN
     *  (declared only).
     *  @return @c T& aliasing the element at @p linear_index
     *  (out-borrowed-view).
     */
    [[nodiscard]] TensorItem<T> at(std::int64_t linear_index);

    // ---------------------- Factory helpers ----------------------
    /** @brief Create a leaf tensor whose storage is filled from host data.
     *  @ingroup tloat_cpp_frontend
     *  @details Allocates core storage via @c StorageWrapper of `shape` and `T`,
     *  copies `host_data` into it, creates a core tensor via
     *  @c TensorDataWrapper, and wraps it as a leaf compute node.
     *  @param[in] shape Logical dimensions; empty means a scalar tensor.
     *  @param[in] host_data Host source buffer holding `numel()` elements.
     *  @param[in] device Target device; defaults to CPU index 0.
     *  @return Leaf tensor bound to the copied data.
     */
    static Tensor from_host(std::initializer_list<std::int64_t> shape,
                            std::span<const T> host_data,
                            const core_bridge::DeviceWrapper& device =
                                core_bridge::DeviceWrapper(
                                    std::string(spec::device::CPU), 0));

    // ---------------------- Graph operators ----------------------
    /** @brief Build a registered core operator node with @p inputs.
     *  @details Looks up @p op_name through @c OperatorWrapper and calls
     *  ComputeNodeWrapper::from_inputs. The result is a new graph node;
     *  evaluation is not triggered here.
     */
    static Tensor op(std::string_view op_name,
                     std::initializer_list<const Tensor*> inputs);

    /** @brief Element-wise binary operator with another tensor. */
    [[nodiscard]] Tensor binary_op(std::string_view op_name,
                                   const Tensor& rhs) const;
    /** @brief Element-wise unary operator. */
    [[nodiscard]] Tensor unary_op(std::string_view op_name) const;
    /** @brief Reduction operator over the whole tensor. */
    [[nodiscard]] Tensor reduce_op(std::string_view op_name) const;
    /** @brief Build an in-place operator node with @p rhs as its operand. */
    Tensor inplace_op(std::string_view op_name, const Tensor& rhs);

    [[nodiscard]] Tensor add(const Tensor& rhs) const;
    [[nodiscard]] Tensor sub(const Tensor& rhs) const;
    [[nodiscard]] Tensor mul(const Tensor& rhs) const;
    [[nodiscard]] Tensor div(const Tensor& rhs) const;
    [[nodiscard]] Tensor matmul(const Tensor& rhs) const;

    Tensor add_inplace(const Tensor& rhs);
    Tensor sub_inplace(const Tensor& rhs);
    Tensor mul_inplace(const Tensor& rhs);
    Tensor div_inplace(const Tensor& rhs);

    [[nodiscard]] Tensor neg() const;
    [[nodiscard]] Tensor abs() const;
    [[nodiscard]] Tensor square() const;
    [[nodiscard]] Tensor exp() const;
    [[nodiscard]] Tensor log() const;
    [[nodiscard]] Tensor relu() const;
    [[nodiscard]] Tensor sigmoid() const;

    [[nodiscard]] Tensor sum() const;
    [[nodiscard]] Tensor mean() const;
    [[nodiscard]] Tensor max() const;
    [[nodiscard]] Tensor min() const;
    [[nodiscard]] Tensor prod() const;

    [[nodiscard]] Tensor operator+(const Tensor& rhs) const;
    [[nodiscard]] Tensor operator-(const Tensor& rhs) const;
    [[nodiscard]] Tensor operator*(const Tensor& rhs) const;
    [[nodiscard]] Tensor operator/(const Tensor& rhs) const;
    [[nodiscard]] Tensor operator-() const;

    Tensor& operator+=(const Tensor& rhs);
    Tensor& operator-=(const Tensor& rhs);
    Tensor& operator*=(const Tensor& rhs);
    Tensor& operator/=(const Tensor& rhs);

private:
    core_bridge::ComputeNodeWrapper compute_node_{};
};


} // namespace tloat

#include "tloat/cpp/tensor/tensor_core.inl"
#include "tloat/cpp/tensor/tensor_metadata.inl"
#include "tloat/cpp/tensor/tensor_access.inl"
#include "tloat/cpp/tensor/tensor_ops.inl"
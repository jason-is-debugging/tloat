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
//
//


#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>

#include "cpp/core_bridge/compute_node_wrapper.h"
#include "cpp/core_bridge/datatype.h"

namespace tloat {

// ---------------------------- Element concepts ----------------------------
//

/** @brief Compile-time constraint for types storable in a core buffer.
 *  @ingroup tloat_cpp_frontend
 *  @details T can be stored in a core buffer and read back via memcpy.
 *  Requires a non-cv-qualified, trivially copyable object type.
 *  @tparam T Element type to test.
 */
// T can be stored in a core buffer and read back via memcpy.
template <typename T>
concept TensorElement =
    std::is_object_v<T> &&
    !std::is_const_v<T> && !std::is_volatile_v<T> &&
    std::is_trivially_copyable_v<T>;

/** @brief Compile-time constraint for elements with a canonical bit pattern.
 *  @ingroup tloat_cpp_frontend
 *  @details Tightened variant for operations requiring a canonical bit
 *  pattern (hashing, exact serialization). Adds standard-layout and unique
 *  object representation requirements to @c TensorElement.
 *  @tparam T Element type to test.
 */
// Tightened variant for operations requiring a canonical bit pattern
// (hashing, exact serialization).
template <typename T>
concept BitExactElement =
    TensorElement<T> &&
    std::is_standard_layout_v<T> &&
    std::has_unique_object_representations_v<T>;

/** @brief Optional numeric convenience constraint for frontend helpers.
 *  @ingroup tloat_cpp_frontend
 *  @details Intended for frontend-only numeric helpers (scalar fills,
 *  literal overloads); never constrains @c Tensor itself.
 *  @tparam T Element type to test.
 */
// Optional convenience constraint for frontend-only numeric helpers
// (scalar fills, literal overloads); never constrains Tensor itself.
template <typename T>
concept ArithmeticElement = TensorElement<T> && std::is_arithmetic_v<T>;

// ---------------------------- Element traits ----------------------------
//
// Maps a C++ element type to the datatype registered with core. Users may
// specialize this for their own TensorElement types; no operator definitions
// are needed, only a name and an alignment requirement. Example:
//
//   struct QF16 { std::uint16_t bits; };
//   template <> struct tloat::ElementTraits<QF16> {
//       static constexpr const char* dtype_name = "float16";
//       static constexpr std::size_t alignment = alignof(std::uint16_t);
//   };

/** @brief Mapping from a C++ element type to a core-registered datatype.
 *  @ingroup tloat_cpp_frontend
 *  @details Maps a C++ element type to the datatype registered with core.
 *  Users may specialize this for their own @c TensorElement types; no
 *  operator definitions are needed, only a name and an alignment requirement:
 *  @code
 *  struct QF16 { std::uint16_t bits; };
 *  template <> struct tloat::ElementTraits<QF16> {
 *      static constexpr const char* dtype_name = "float16";
 *      static constexpr std::size_t alignment = alignof(std::uint16_t);
 *  };
 *  @endcode
 *  @tparam T Element type satisfying @c TensorElement.
 */
template <TensorElement T>
struct ElementTraits;

/** @brief ElementTraits specialization mapping float to core "float32".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "float32" and @c alignment =
 *  @c alignof(float).
 */
template <>
struct ElementTraits<float> {
    static constexpr const char* dtype_name = "float32";
    static constexpr std::size_t alignment = alignof(float);
};

/** @brief ElementTraits specialization mapping double to core "float64".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "float64" and @c alignment =
 *  @c alignof(double).
 */
template <>
struct ElementTraits<double> {
    static constexpr const char* dtype_name = "float64";
    static constexpr std::size_t alignment = alignof(double);
};

/** @brief ElementTraits specialization mapping int8_t to core "int8".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "int8" and @c alignment =
 *  @c alignof(std::int8_t).
 */
template <>
struct ElementTraits<std::int8_t> {
    static constexpr const char* dtype_name = "int8";
    static constexpr std::size_t alignment = alignof(std::int8_t);
};

/** @brief ElementTraits specialization mapping int16_t to core "int16".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "int16" and @c alignment =
 *  @c alignof(std::int16_t).
 */
template <>
struct ElementTraits<std::int16_t> {
    static constexpr const char* dtype_name = "int16";
    static constexpr std::size_t alignment = alignof(std::int16_t);
};

/** @brief ElementTraits specialization mapping int32_t to core "int32".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "int32" and @c alignment =
 *  @c alignof(std::int32_t).
 */
template <>
struct ElementTraits<std::int32_t> {
    static constexpr const char* dtype_name = "int32";
    static constexpr std::size_t alignment = alignof(std::int32_t);
};

/** @brief ElementTraits specialization mapping int64_t to core "int64".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "int64" and @c alignment =
 *  @c alignof(std::int64_t).
 */
template <>
struct ElementTraits<std::int64_t> {
    static constexpr const char* dtype_name = "int64";
    static constexpr std::size_t alignment = alignof(std::int64_t);
};

/** @brief ElementTraits specialization mapping uint8_t to core "uint8".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "uint8" and @c alignment =
 *  @c alignof(std::uint8_t).
 */
template <>
struct ElementTraits<std::uint8_t> {
    static constexpr const char* dtype_name = "uint8";
    static constexpr std::size_t alignment = alignof(std::uint8_t);
};

/** @brief ElementTraits specialization mapping uint16_t to core "uint16".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "uint16" and @c alignment =
 *  @c alignof(std::uint16_t).
 */
template <>
struct ElementTraits<std::uint16_t> {
    static constexpr const char* dtype_name = "uint16";
    static constexpr std::size_t alignment = alignof(std::uint16_t);
};

/** @brief ElementTraits specialization mapping uint32_t to core "uint32".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "uint32" and @c alignment =
 *  @c alignof(std::uint32_t).
 */
template <>
struct ElementTraits<std::uint32_t> {
    static constexpr const char* dtype_name = "uint32";
    static constexpr std::size_t alignment = alignof(std::uint32_t);
};

/** @brief ElementTraits specialization mapping uint64_t to core "uint64".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "uint64" and @c alignment =
 *  @c alignof(std::uint64_t).
 */
template <>
struct ElementTraits<std::uint64_t> {
    static constexpr const char* dtype_name = "uint64";
    static constexpr std::size_t alignment = alignof(std::uint64_t);
};

/** @brief ElementTraits specialization mapping bool to core "bool".
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = "bool" and @c alignment =
 *  @c alignof(bool).
 */
template <>
struct ElementTraits<bool> {
    static constexpr const char* dtype_name = "bool";
    static constexpr std::size_t alignment = alignof(bool);
};

/** @brief Requires @c TensorElement T to have a core datatype mapping.
 *  @ingroup tloat_cpp_frontend
 *  @details Checks that @c ElementTraits<T> exposes @c dtype_name
 *  convertible to @c const char* and @c alignment convertible to
 *  @c std::size_t.
 *  @tparam T Element type to test.
 */
template <typename T>
concept HasElementTraits =
    TensorElement<T> && requires {
        { ElementTraits<T>::dtype_name } -> std::convertible_to<const char*>;
        { ElementTraits<T>::alignment } -> std::convertible_to<std::size_t>;
    };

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
    // Declared only: constructors verify that ElementTraits<T>::dtype_name
    // resolves to the node tensor's dtype and that sizeof(T) / alignof(T)
    // match the registered metadata.
    /** @brief Default-construct a Tensor.
     *  @ingroup tloat_cpp_frontend
     *  @details Declared only: constructors verify that
     *  @c ElementTraits<T>::dtype_name resolves to the node tensor's dtype and
     *  that @c sizeof(T) / @c alignof(T) match the registered metadata.
     */
    Tensor();
    /** @brief Construct a Tensor from a core compute node wrapper.
     *  @ingroup tloat_cpp_frontend
     *  @param[in] node core_bridge::ComputeNodeWrapper bound to the node
     *  carrying this tensor's data.
     *  @details Declared only: constructors verify that
     *  @c ElementTraits<T>::dtype_name resolves to the node tensor's dtype and
     *  that @c sizeof(T) / @c alignof(T) match the registered metadata.
     */
    explicit Tensor(core_bridge::ComputeNodeWrapper node);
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
    [[nodiscard]] const core_bridge::ComputeNodeWrapper& compute_node() const noexcept;

    // ---------------------- Metadata ----------------------
    /** @brief Query the number of dimensions of the node tensor.
     *  @ingroup tloat_cpp_frontend
     *  @return Tensor rank as @c int.
     */
    [[nodiscard]] int ndim() const;
    /** @brief Query the extent of the given dimension.
     *  @ingroup tloat_cpp_frontend
     *  @param[in] index Dimension index.
     *  @return Extent of dimension @p index as @c int.
     */
    [[nodiscard]] int dim(int index) const;
    /** @brief Query the total number of elements.
     *  @ingroup tloat_cpp_frontend
     *  @return Element count as @c std::int64_t.
     */
    [[nodiscard]] std::int64_t numel() const;
    /** @brief Query the total byte size of the tensor data.
     *  @ingroup tloat_cpp_frontend
     *  @return Byte count as @c std::size_t.
     */
    [[nodiscard]] std::size_t nbytes() const;
    /** @brief Query the core datatype identifier of the node tensor.
     *  @ingroup tloat_cpp_frontend
     *  @return @c Tloat_DataTypeId of the node tensor.
     */
    [[nodiscard]] Tloat_DataTypeId dtype_id() const;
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
    [[nodiscard]] const T& at(std::int64_t linear_index) const;
    /** @brief Access the element at a linear index (mutable).
     *  @ingroup tloat_cpp_frontend
     *  @param[in] linear_index Linear element index.
     *  @pre The node has a result and its storage is host-accessible.
     *  @note Runtime index range and error behavior are UNKNOWN
     *  (declared only).
     *  @return @c T& aliasing the element at @p linear_index
     *  (out-borrowed-view).
     */
    [[nodiscard]] T& at(std::int64_t linear_index);

private:
    core_bridge::ComputeNodeWrapper compute_node_{};
};

} // namespace tloat

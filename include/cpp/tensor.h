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

// T can be stored in a core buffer and read back via memcpy.
template <typename T>
concept TensorElement =
    std::is_object_v<T> &&
    !std::is_const_v<T> && !std::is_volatile_v<T> &&
    std::is_trivially_copyable_v<T>;

// Tightened variant for operations requiring a canonical bit pattern
// (hashing, exact serialization).
template <typename T>
concept BitExactElement =
    TensorElement<T> &&
    std::is_standard_layout_v<T> &&
    std::has_unique_object_representations_v<T>;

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

template <TensorElement T>
struct ElementTraits;

template <>
struct ElementTraits<float> {
    static constexpr const char* dtype_name = "float32";
    static constexpr std::size_t alignment = alignof(float);
};

template <>
struct ElementTraits<double> {
    static constexpr const char* dtype_name = "float64";
    static constexpr std::size_t alignment = alignof(double);
};

template <>
struct ElementTraits<std::int8_t> {
    static constexpr const char* dtype_name = "int8";
    static constexpr std::size_t alignment = alignof(std::int8_t);
};

template <>
struct ElementTraits<std::int16_t> {
    static constexpr const char* dtype_name = "int16";
    static constexpr std::size_t alignment = alignof(std::int16_t);
};

template <>
struct ElementTraits<std::int32_t> {
    static constexpr const char* dtype_name = "int32";
    static constexpr std::size_t alignment = alignof(std::int32_t);
};

template <>
struct ElementTraits<std::int64_t> {
    static constexpr const char* dtype_name = "int64";
    static constexpr std::size_t alignment = alignof(std::int64_t);
};

template <>
struct ElementTraits<std::uint8_t> {
    static constexpr const char* dtype_name = "uint8";
    static constexpr std::size_t alignment = alignof(std::uint8_t);
};

template <>
struct ElementTraits<std::uint16_t> {
    static constexpr const char* dtype_name = "uint16";
    static constexpr std::size_t alignment = alignof(std::uint16_t);
};

template <>
struct ElementTraits<std::uint32_t> {
    static constexpr const char* dtype_name = "uint32";
    static constexpr std::size_t alignment = alignof(std::uint32_t);
};

template <>
struct ElementTraits<std::uint64_t> {
    static constexpr const char* dtype_name = "uint64";
    static constexpr std::size_t alignment = alignof(std::uint64_t);
};

template <>
struct ElementTraits<bool> {
    static constexpr const char* dtype_name = "bool";
    static constexpr std::size_t alignment = alignof(bool);
};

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
    Tensor();
    explicit Tensor(core_bridge::ComputeNodeWrapper node);
    Tensor(const Tensor& other);
    Tensor(Tensor&& other) noexcept;
    ~Tensor();

    Tensor& operator=(const Tensor& other);
    Tensor& operator=(Tensor&& other) noexcept;

    // ---------------------- Core handle access ----------------------
    [[nodiscard]] const core_bridge::ComputeNodeWrapper& compute_node() const noexcept;

    // ---------------------- Metadata ----------------------
    [[nodiscard]] int ndim() const;
    [[nodiscard]] int dim(int index) const;
    [[nodiscard]] std::int64_t numel() const;
    [[nodiscard]] std::size_t nbytes() const;
    [[nodiscard]] Tloat_DataTypeId dtype_id() const;
    [[nodiscard]] bool is_contiguous() const;
    [[nodiscard]] bool shares_storage(const Tensor& other) const;

    // ---------------------- Typed host access ----------------------
    // Reads/writes the node's underlying tensor; available only after the
    // node has a result (leaf nodes always do). Assumes host-accessible
    // storage; device-resident tensors require an explicit transfer first.
    [[nodiscard]] std::span<const T> data() const;
    [[nodiscard]] std::span<T> data();

    [[nodiscard]] const T& at(std::int64_t linear_index) const;
    [[nodiscard]] T& at(std::int64_t linear_index);

private:
    core_bridge::ComputeNodeWrapper compute_node_{};
};

} // namespace tloat

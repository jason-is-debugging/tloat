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
#include <string_view>
#include <type_traits>

#include "cpp/core_bridge/constants.h"
#include "cpp/core_bridge/datatype_wrapper.h"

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
// are needed, only a name and an alignment requirement. Bridged constants
// from core_bridge::dtype are recommended for builtin names. Example:
//
//   struct QF16 { std::uint16_t bits; };
//   template <> struct tloat::ElementTraits<QF16> {
//       static constexpr std::string_view dtype_name =
//           tloat::core_bridge::dtype::Float16;
//       static constexpr std::size_t alignment = alignof(std::uint16_t);
//   };

/** @brief Mapping from a C++ element type to a core-registered datatype.
 *  @ingroup tloat_cpp_frontend
 *  @details Maps a C++ element type to the datatype registered with core.
 *  Users may specialize this for their own @c TensorElement types; no
 *  operator definitions are needed, only a name and an alignment requirement.
 *  Builtin core names are available as @c core_bridge::dtype constants:
 *  @code
 *  struct QF16 { std::uint16_t bits; };
 *  template <> struct tloat::ElementTraits<QF16> {
 *      static constexpr std::string_view dtype_name =
 *          tloat::core_bridge::dtype::Float16;
 *      static constexpr std::size_t alignment = alignof(std::uint16_t);
 *  };
 *  @endcode
 *  @tparam T Element type satisfying @c TensorElement.
 */
template <TensorElement T>
struct ElementTraits;

/** @brief ElementTraits specialization mapping float
 *  to @c core_bridge::dtype::Float32.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::Float32
 *  and @c alignment = @c alignof(float).
 */
template <>
struct ElementTraits<float> {
    static constexpr auto dtype_name = core_bridge::dtype::Float32;
    static constexpr std::size_t alignment = alignof(float);
};

/** @brief ElementTraits specialization mapping double
 *  to @c core_bridge::dtype::Float64.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::Float64
 *  and @c alignment = @c alignof(double).
 */
template <>
struct ElementTraits<double> {
    static constexpr auto dtype_name = core_bridge::dtype::Float64;
    static constexpr std::size_t alignment = alignof(double);
};

/** @brief ElementTraits specialization mapping int8_t
 *  to @c core_bridge::dtype::Int8.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::Int8
 *  and @c alignment = @c alignof(std::int8_t).
 */
template <>
struct ElementTraits<std::int8_t> {
    static constexpr auto dtype_name = core_bridge::dtype::Int8;
    static constexpr std::size_t alignment = alignof(std::int8_t);
};

/** @brief ElementTraits specialization mapping int16_t
 *  to @c core_bridge::dtype::Int16.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::Int16
 *  and @c alignment = @c alignof(std::int16_t).
 */
template <>
struct ElementTraits<std::int16_t> {
    static constexpr auto dtype_name = core_bridge::dtype::Int16;
    static constexpr std::size_t alignment = alignof(std::int16_t);
};

/** @brief ElementTraits specialization mapping int32_t
 *  to @c core_bridge::dtype::Int32.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::Int32
 *  and @c alignment = @c alignof(std::int32_t).
 */
template <>
struct ElementTraits<std::int32_t> {
    static constexpr auto dtype_name = core_bridge::dtype::Int32;
    static constexpr std::size_t alignment = alignof(std::int32_t);
};

/** @brief ElementTraits specialization mapping int64_t
 *  to @c core_bridge::dtype::Int64.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::Int64
 *  and @c alignment = @c alignof(std::int64_t).
 */
template <>
struct ElementTraits<std::int64_t> {
    static constexpr auto dtype_name = core_bridge::dtype::Int64;
    static constexpr std::size_t alignment = alignof(std::int64_t);
};

/** @brief ElementTraits specialization mapping uint8_t
 *  to @c core_bridge::dtype::UInt8.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::UInt8
 *  and @c alignment = @c alignof(std::uint8_t).
 */
template <>
struct ElementTraits<std::uint8_t> {
    static constexpr auto dtype_name = core_bridge::dtype::UInt8;
    static constexpr std::size_t alignment = alignof(std::uint8_t);
};

/** @brief ElementTraits specialization mapping uint16_t
 *  to @c core_bridge::dtype::UInt16.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::UInt16
 *  and @c alignment = @c alignof(std::uint16_t).
 */
template <>
struct ElementTraits<std::uint16_t> {
    static constexpr auto dtype_name = core_bridge::dtype::UInt16;
    static constexpr std::size_t alignment = alignof(std::uint16_t);
};

/** @brief ElementTraits specialization mapping uint32_t
 *  to @c core_bridge::dtype::UInt32.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::UInt32
 *  and @c alignment = @c alignof(std::uint32_t).
 */
template <>
struct ElementTraits<std::uint32_t> {
    static constexpr auto dtype_name = core_bridge::dtype::UInt32;
    static constexpr std::size_t alignment = alignof(std::uint32_t);
};

/** @brief ElementTraits specialization mapping uint64_t
 *  to @c core_bridge::dtype::UInt64.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::UInt64
 *  and @c alignment = @c alignof(std::uint64_t).
 */
template <>
struct ElementTraits<std::uint64_t> {
    static constexpr auto dtype_name = core_bridge::dtype::UInt64;
    static constexpr std::size_t alignment = alignof(std::uint64_t);
};

/** @brief ElementTraits specialization mapping bool
 *  to @c core_bridge::dtype::Bool.
 *  @ingroup tloat_cpp_frontend
 *  @details Provides @c dtype_name = @c core_bridge::dtype::Bool
 *  and @c alignment = @c alignof(bool).
 */
template <>
struct ElementTraits<bool> {
    static constexpr auto dtype_name = core_bridge::dtype::Bool;
    static constexpr std::size_t alignment = alignof(bool);
};

/** @brief Requires @c TensorElement T to have a core datatype mapping.
 *  @ingroup tloat_cpp_frontend
 *  @details Checks that @c ElementTraits<T> exposes @c dtype_name
 *  convertible to @c std::string_view (e.g. a @c core_bridge::dtype
 *  constant or a @c const char* literal) and @c alignment convertible to
 *  @c std::size_t.
 *  @tparam T Element type to test.
 */
template <typename T>
concept HasElementTraits =
    TensorElement<T> && requires
    {
        { ElementTraits<T>::dtype_name }
            -> std::convertible_to<std::string_view>;
        { ElementTraits<T>::alignment } -> std::convertible_to<std::size_t>;
    };

} // namespace tloat

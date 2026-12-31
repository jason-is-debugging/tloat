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

#include <string_view>

#include "core/constants.h"

namespace tloat::core_bridge {

/** @brief Metadata layout version of registered builtin datatypes.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time integer from @c Tloat_CoreVersion (1).
 */
inline constexpr int32_t CoreVersion = Tloat_CoreVersion;

namespace dtype {

/** @brief Core datatype name "float32" from @c Tloat_DTypeName_Float32.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_Float32
 *  ("float32"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view Float32 = Tloat_DTypeName_Float32;

/** @brief Core datatype name "float64" from @c Tloat_DTypeName_Float64.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_Float64
 *  ("float64"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view Float64 = Tloat_DTypeName_Float64;

/** @brief Core datatype name "float16" from @c Tloat_DTypeName_Float16.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_Float16
 *  ("float16"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view Float16 = Tloat_DTypeName_Float16;

/** @brief Core datatype name "bfloat16" from @c Tloat_DTypeName_BFloat16.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_BFloat16
 *  ("bfloat16"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view BFloat16 = Tloat_DTypeName_BFloat16;

/** @brief Core datatype name "int8" from @c Tloat_DTypeName_Int8.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_Int8
 *  ("int8"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view Int8 = Tloat_DTypeName_Int8;

/** @brief Core datatype name "int16" from @c Tloat_DTypeName_Int16.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_Int16
 *  ("int16"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view Int16 = Tloat_DTypeName_Int16;

/** @brief Core datatype name "int32" from @c Tloat_DTypeName_Int32.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_Int32
 *  ("int32"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view Int32 = Tloat_DTypeName_Int32;

/** @brief Core datatype name "int64" from @c Tloat_DTypeName_Int64.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_Int64
 *  ("int64"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view Int64 = Tloat_DTypeName_Int64;

/** @brief Core datatype name "uint8" from @c Tloat_DTypeName_UInt8.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_UInt8
 *  ("uint8"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view UInt8 = Tloat_DTypeName_UInt8;

/** @brief Core datatype name "uint16" from @c Tloat_DTypeName_UInt16.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_UInt16
 *  ("uint16"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view UInt16 = Tloat_DTypeName_UInt16;

/** @brief Core datatype name "uint32" from @c Tloat_DTypeName_UInt32.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_UInt32
 *  ("uint32"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view UInt32 = Tloat_DTypeName_UInt32;

/** @brief Core datatype name "uint64" from @c Tloat_DTypeName_UInt64.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_UInt64
 *  ("uint64"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view UInt64 = Tloat_DTypeName_UInt64;

/** @brief Core datatype name "bool" from @c Tloat_DTypeName_Bool.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Compile-time name literal from @c Tloat_DTypeName_Bool
 *  ("bool"); no runtime error channel or handle ownership is involved.
 */
inline constexpr std::string_view Bool = Tloat_DTypeName_Bool;

} // namespace dtype

} // namespace tloat::core_bridge

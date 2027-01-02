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

#include <string>
#include <string_view>

#include "tloat/core/datatype_abi.h"

namespace tloat::core_bridge {

/** @brief Core datatype identifier; aliases Tloat_DataTypeId.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Integer value identifying a registered core datatype; no handle
 *  ownership or retain/release is involved.
 */
using datatype_id = Tloat_DataTypeId;
/** @brief Core datatype promotion rank; aliases Tloat_DataTypeRank.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Integer rank value used by core datatype promotion; no handle
 *  ownership or retain/release is involved.
 */
using datatype_rank = Tloat_DataTypeRank;

/** @brief Wrapper around a core datatype id resolved by name.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Stores one `datatype_id` value; no core handle is retained or
 *  released. Core ABI failures are converted to tloat::Error via check_abi
 *  (`cpp/src/core_bridge/datatype.cpp:27-30,33-37`).
 *  @see tloat::Error, check_abi
 */
class DatatypeWrapper {
public:
    /** @brief Construct a wrapper from an existing core datatype id.
     *  @param[in] id Core datatype id to store; no core call is made.
     *  @post `id()` returns `id`.
     */
    explicit DatatypeWrapper(const datatype_id id) : id_(id) {}

    /** @brief Resolve a registered datatype name to its core id.
     *  @details Calls t_abi_datatype_lookup and converts non-success codes
     *  through check_abi (`cpp/src/core_bridge/datatype.cpp:26-30`).
     *  @param[in] name Registered core datatype name; passed as a C string
     *  (in-borrowed) and not retained.
     *  @return A DatatypeWrapper holding the resolved core datatype id.
     *  @throws tloat::Error For @c Tloat_Error_InputInvalid
     *  (`core/src/datatype_abi.cpp:82-83`), @c Tloat_Error_Nullptr
     *  (`core/src/datatype_abi.cpp:87-88`), or @c Tloat_Error_NotFound
     *  (`core/src/datatype_abi.cpp:96-97`).
     */
    static DatatypeWrapper by_name(const std::string& name);

    /** @brief Resolve a registered datatype name view to its core id.
     *  @details Copies @p name into a NUL-terminated std::string before
     *  calling t_abi_datatype_lookup and converts non-success codes through
     *  check_abi (`cpp/src/core_bridge/datatype.cpp:32-38`). Accepts
     *  non-null-terminated views, such as @c core_bridge::dtype constants.
     *  @param[in] name Registered core datatype name view; copied for the
     *  C ABI call (in-borrowed) and not retained.
     *  @return A DatatypeWrapper holding the resolved core datatype id.
     *  @throws tloat::Error For @c Tloat_Error_InputInvalid
     *  (`core/src/datatype_abi.cpp:82-83`), @c Tloat_Error_Nullptr
     *  (`core/src/datatype_abi.cpp:87-88`), or @c Tloat_Error_NotFound
     *  (`core/src/datatype_abi.cpp:96-97`).
     */
    static DatatypeWrapper by_name(std::string_view name);

    /** @brief Return the stored core datatype id.
     *  @return The `datatype_id` passed at construction; no core call is made.
     */
    [[nodiscard]] datatype_id id() const { return id_; }
    /** @brief Query the byte size of this datatype from core.
     *  @details Calls t_abi_datatype_get_bytes and converts non-success codes
     *  through check_abi (`cpp/src/core_bridge/datatype.cpp:32-37`).
     *  @return Byte size reported by core for `id()`.
     *  @throws tloat::Error For @c Tloat_Error_Nullptr
     *  (`core/src/datatype_abi.cpp:105-106`) or @c Tloat_Error_NotFound
     *  (`core/src/datatype_abi.cpp:117-118`).
     */
    [[nodiscard]] int32_t bytes() const;

private:
    datatype_id id_;
};

} // namespace tloat::core_bridge

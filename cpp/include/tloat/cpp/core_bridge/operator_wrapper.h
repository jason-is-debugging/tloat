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

#include <memory>
#include <string>
#include <string_view>

#include "tloat/core/operator_abi.h"
#include "tloat/cpp/error.h"

namespace tloat::core_bridge {
/** @defgroup tloat_cpp_core_bridge C++ core bridge
 *  @brief RAII bridge wrappers over Tloat core C ABI handles.
 */

using operator_id = Tloat_OperatorId;

/** @brief Registered core operator identifier wrapper.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Stores one core @c operator_id resolved by name; no core handle
 *  is retained or released. This is the operator counterpart of
 *  @c DatatypeWrapper, so frontend code can build graph nodes without
 *  calling the operator ABI directly.
 */
class OperatorWrapper {
public:
    explicit OperatorWrapper(const operator_id id) : id_(id) {}

    /** @brief Resolve a registered operator name to its core ID.
     *  @param[in] name Registered core operator name view; copied for the
     *  C ABI call.
     *  @return Wrapper holding the resolved operator ID.
     *  @throws tloat::Error When the lookup fails.
     */
    static OperatorWrapper by_name(std::string_view name) {
        const std::string tmp(name);
        operator_id id = -1;
        check_abi(t_abi_operator_lookup(tmp.c_str(), &id),
                  "t_abi_operator_lookup");
        return OperatorWrapper(id);
    }

    [[nodiscard]] operator_id id() const noexcept { return id_; }

private:
    operator_id id_ = -1;
};

} // namespace tloat::core_bridge

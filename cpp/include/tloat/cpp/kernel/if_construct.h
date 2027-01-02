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

#pragma once

#include "tloat/cpp/kernel/construct.h"
#include "tloat/cpp/kernel/region_scope.h"

namespace tloat::kernel {

/**
 * A structured conditional in a custom kernel definition.
 *
 * Obtained from `If(condition)`. Call `then_scope()` to open the then branch
 * and `else_scope()` to open the else branch; statements written while the
 * returned `RegionScope` is alive belong to that branch.
 *
 * @code
 * auto branch = If(x.ge(limit));
 * {
 *     auto s = branch.then_scope();
 *     out = x;
 * }
 * {
 *     auto s = branch.else_scope();
 *     out = limit;
 * }
 * @endcode
 */
class IfConstruct {
public:
    /// Open the then branch as the active block.
    [[nodiscard]] RegionScope then_scope();

    /// Open the else branch as the active block.
    [[nodiscard]] RegionScope else_scope();
};

/**
 * Declare a conditional branch in the currently active block.
 *
 * @param condition A bool scalar expression (for example `a.ge(b)`).
 * @return Handle used to open the then/else scopes.
 */
IfConstruct If(const Construct& condition);

} // namespace tloat::kernel

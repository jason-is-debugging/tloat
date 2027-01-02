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

namespace tloat::kernel {

/**
 * RAII guard that selects the active block of a kernel.
 *
 * On construction, `RegionScope` remembers the previously active block and
 * switches to the branch's block. On destruction, it restores the previous
 * block automatically, so nested branches compose naturally:
 *
 * @code
 * auto branch = If(condition);
 * {
 *     auto then_block = branch.then_scope();
 *     output = a + b;
 * } // back to the enclosing block
 * @endcode
 *
 * Keep the guard alive for as long as you want statements to go into that
 * branch. The guard must not outlive its kernel. It is intentionally marked
 * `[[nodiscard]]`: discarding the returned guard immediately would leave the
 * branch empty.
 */
class [[nodiscard]] RegionScope {
public:
    RegionScope(const RegionScope&) = delete;
    RegionScope& operator=(const RegionScope&) = delete;

    /// Transfer ownership of the active-block restoration to `other`.
    RegionScope(RegionScope&& other) noexcept;

    RegionScope& operator=(RegionScope&&) = delete;

    /// Restore the active block that was in effect before this scope began.
    ~RegionScope();

private:
    friend class IfConstruct;
    RegionScope(/* saved active block, new active block */);
};

} // namespace tloat::kernel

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

#include "tloat/cpp/kernel/types.h"

namespace tloat::kernel {

class RegionScope;

/**
 * A handle to a value or a statement inside a custom kernel definition.
 *
 * `Construct` is a lightweight reference to storage managed by TLOAT. Copying
 * a handle shares the same underlying construct; no tensor data is copied.
 *
 * Assignment writes a rebinding statement into the kernel's currently active
 * block. For example, `out = a + b;` declares that `out` should be rebound to
 * `a + b` in the current block. Use a `RegionScope` (from `If`) to direct
 * statements into a branch.
 *
 * Whether a variable is an input, an output, or both is determined solely by
 * the kernel's parameter lists, not by any field on `Construct`.
 */
class Construct {
public:
    /// Create an empty handle.
    Construct();

    /// Copying shares the underlying construct.
    Construct(const Construct&) = default;

    /// Moving shares the underlying construct; no ownership transfer occurs.
    Construct(Construct&&) noexcept = default;

    /// Rebind the left-hand variable to `rhs` in the active block.
    Construct& operator=(const Construct& rhs);

    /// Rebind the left-hand variable to `rhs` in the active block.
    Construct& operator=(Construct&& rhs);

    /// Expression: element-wise addition.
    Construct add(const Construct& rhs) const;

    /// Expression: element-wise subtraction.
    Construct sub(const Construct& rhs) const;

    /// Expression: element-wise multiplication.
    Construct mul(const Construct& rhs) const;

    /// Expression: element-wise division.
    Construct div(const Construct& rhs) const;

    /// Expression: greater-than-or-equal comparison; produces a bool scalar
    /// suitable as the condition of `If`.
    Construct ge(const Construct& rhs) const;

    /// Expression: equality comparison; produces a bool scalar suitable as
    /// the condition of `If`.
    Construct eq(const Construct& rhs) const;

    /// Statement: fill this variable with `value` (`target = value;`).
    Construct& fill(const Construct& value);

    /// Statement: fill this variable with a numeric literal.
    Construct& fill(double value);

    /// Statement: add `rhs` to this variable (`target += rhs;`).
    Construct& operator+=(const Construct& rhs);

    /// Statement: subtract `rhs` from this variable (`target -= rhs;`).
    Construct& operator-=(const Construct& rhs);

    /// Append a statement to the active block.
    Construct& push_statement(const Construct& stmt);

    /// Return the kind of this construct.
    [[nodiscard]] ConstructType type() const noexcept;

    /// Return true if this handle refers to a declared kernel variable.
    [[nodiscard]] bool is_variable() const noexcept;

    /// Return true if this handle is empty.
    [[nodiscard]] bool empty() const noexcept;

    /// Return the stable ID assigned to this construct inside its kernel.
    [[nodiscard]] std::int64_t id() const noexcept;

private:
    ConstructType construct_type_ = Unknown;
    void* exact_ptr_ = nullptr;
};

} // namespace tloat::kernel

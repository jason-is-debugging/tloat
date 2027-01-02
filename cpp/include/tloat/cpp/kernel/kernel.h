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

#include <span>
#include <string>

#include "tloat/cpp/kernel/construct.h"
#include "tloat/cpp/kernel/types.h"

namespace tloat::kernel {

/**
 * A custom kernel defined declaratively as a computation flow.
 *
 * A `Kernel` corresponds to one conceptual function `void name(...)`.
 * `declare_input` and `declare_output` append parameters to that function's
 * signature; `declare_variables` declares a local variable. Input and output
 * parameters are ordinary variables: adding the same variable to both lists
 * gives an in/out (in-place) parameter, so no separate mutation annotation is
 * needed.
 *
 * When created, the kernel's body block is the active block. Statements are
 * appended to the active block; `RegionScope` objects switch it for branches.
 * Call `complete()` after the last statement to finalize the definition.
 */
class Kernel {
public:
    explicit Kernel(std::string name);

    /// Declare an input parameter. `assign_once` restricts it to one binding.
    Construct declare_input(KernelValueType type, bool assign_once = false);

    /// Declare an output parameter. `assign_once` restricts it to one binding.
    Construct declare_output(KernelValueType type, bool assign_once = false);

    /// Declare a local variable (`Tloat_Tensor* temp = nullptr;`).
    Construct declare_variables(bool assign_once = false);

    /// Add an existing variable to the input parameter list.
    void add_input(const Construct& var);

    /// Add an existing variable to the output parameter list.
    void add_output(const Construct& var);

    /// Create a scalar constant expression.
    Construct constant(double value);

    /// Create a standalone region (reserved for future control-flow constructs).
    Construct declare_region();

    /// Finalize the kernel definition and validate the computation flow.
    void complete();

    /// Return the kernel's name.
    [[nodiscard]] const std::string& name() const noexcept;

    /// Return the declared input parameters.
    [[nodiscard]] std::span<const Construct> inputs() const noexcept;

    /// Return the declared output parameters.
    [[nodiscard]] std::span<const Construct> outputs() const noexcept;

    /// Return all declared variables.
    [[nodiscard]] std::span<const Construct> variables() const noexcept;

private:
    // Internal representation (active block stack, IR nodes, passes).
};

} // namespace tloat::kernel

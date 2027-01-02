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

#include "tloat/cpp/kernel/kernel.h"

#include "kernel_stub.h"

namespace tloat::kernel {

Kernel::Kernel(std::string /*name*/) {
    detail::not_implemented("Kernel::Kernel");
}

Construct Kernel::declare_input(KernelValueType /*type*/, bool /*assign_once*/) {
    detail::not_implemented("Kernel::declare_input");
}

Construct Kernel::declare_output(KernelValueType /*type*/, bool /*assign_once*/) {
    detail::not_implemented("Kernel::declare_output");
}

Construct Kernel::declare_variables(bool /*assign_once*/) {
    detail::not_implemented("Kernel::declare_variables");
}

void Kernel::add_input(const Construct& /*var*/) {
    detail::not_implemented("Kernel::add_input");
}

void Kernel::add_output(const Construct& /*var*/) {
    detail::not_implemented("Kernel::add_output");
}

Construct Kernel::constant(double /*value*/) {
    detail::not_implemented("Kernel::constant");
}

Construct Kernel::declare_region() {
    detail::not_implemented("Kernel::declare_region");
}

void Kernel::complete() {
    detail::not_implemented("Kernel::complete");
}

const std::string& Kernel::name() const noexcept {
    static const std::string empty;
    return empty;
}

std::span<const Construct> Kernel::inputs() const noexcept {
    return {};
}

std::span<const Construct> Kernel::outputs() const noexcept {
    return {};
}

std::span<const Construct> Kernel::variables() const noexcept {
    return {};
}

} // namespace tloat::kernel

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

#include "tloat/cpp/kernel/construct.h"

#include "kernel_stub.h"

namespace tloat::kernel {

Construct::Construct() = default;

Construct& Construct::operator=(const Construct& /*rhs*/) {
    detail::not_implemented("Construct::operator=(const Construct&)");
}

Construct& Construct::operator=(Construct&& /*rhs*/) {
    detail::not_implemented("Construct::operator=(Construct&&)");
}

Construct Construct::add(const Construct& /*rhs*/) const {
    detail::not_implemented("Construct::add");
}

Construct Construct::sub(const Construct& /*rhs*/) const {
    detail::not_implemented("Construct::sub");
}

Construct Construct::mul(const Construct& /*rhs*/) const {
    detail::not_implemented("Construct::mul");
}

Construct Construct::div(const Construct& /*rhs*/) const {
    detail::not_implemented("Construct::div");
}

Construct Construct::ge(const Construct& /*rhs*/) const {
    detail::not_implemented("Construct::ge");
}

Construct Construct::eq(const Construct& /*rhs*/) const {
    detail::not_implemented("Construct::eq");
}

Construct& Construct::fill(const Construct& /*value*/) {
    detail::not_implemented("Construct::fill(const Construct&)");
}

Construct& Construct::fill(double /*value*/) {
    detail::not_implemented("Construct::fill(double)");
}

Construct& Construct::operator+=(const Construct& /*rhs*/) {
    detail::not_implemented("Construct::operator+=");
}

Construct& Construct::operator-=(const Construct& /*rhs*/) {
    detail::not_implemented("Construct::operator-=");
}

Construct& Construct::push_statement(const Construct& /*stmt*/) {
    detail::not_implemented("Construct::push_statement");
}

ConstructType Construct::type() const noexcept {
    return construct_type_;
}

bool Construct::is_variable() const noexcept {
    return construct_type_ == Value;
}

bool Construct::empty() const noexcept {
    return construct_type_ == Unknown;
}

std::int64_t Construct::id() const noexcept {
    return 0;
}

} // namespace tloat::kernel

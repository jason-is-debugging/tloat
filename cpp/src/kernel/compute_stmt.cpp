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

#include "tloat/cpp/kernel/if_construct.h"

#include "kernel_stub.h"

namespace tloat::kernel {

RegionScope IfConstruct::then_scope() {
    detail::not_implemented("IfConstruct::then_scope");
}

RegionScope IfConstruct::else_scope() {
    detail::not_implemented("IfConstruct::else_scope");
}

IfConstruct If(const Construct& /*condition*/) {
    detail::not_implemented("If");
}

} // namespace tloat::kernel

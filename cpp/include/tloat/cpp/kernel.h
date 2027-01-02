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

/**
 * @file kernel.h
 * @brief Public interface for defining composed custom kernels.
 *
 * A custom kernel is declared as a computation flow that maps to a conceptual
 * C++ function:
 *
 * @code
 * auto kernel = KernelBuilder{}.create_empty_kernel("my_kernel");
 * auto a = kernel.declare_input(TensorType);
 * auto b = kernel.declare_input(TensorType);
 * auto out = kernel.declare_output(TensorType);
 *
 * out = a.add(b);
 * kernel.complete();
 * @endcode
 *
 * Statements are appended to the kernel's currently active block. `If(cond)`
 * returns a handle whose `then_scope()` / `else_scope()` methods yield RAII
 * guards that temporarily switch the active block, so branches can be written
 * as ordinary straight-line C++ statements.
 *
 * Include `<tloat/cpp/kernel.h>` for the complete API, or include individual
 * headers under `<tloat/cpp/kernel/>` for specific constructs.
 */

#include "tloat/cpp/kernel/types.h"
#include "tloat/cpp/kernel/construct.h"
#include "tloat/cpp/kernel/region_scope.h"
#include "tloat/cpp/kernel/if_construct.h"
#include "tloat/cpp/kernel/kernel.h"
#include "tloat/cpp/kernel/kernel_builder.h"

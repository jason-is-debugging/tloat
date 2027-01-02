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
//


#pragma once

#include <cstdint>
#include <vector>

#include "tloat/core/tensor_abi.h"
#include "internal/include/storage_impl.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Tloat_Tensor_ {
    // Owning handle to the storage block (refcounted).
    Tloat_Storage storage;

    // Element-wise metadata. dims/strides are copies, never shared with the
    // TensorShape/TensorStride objects they were created from.
    std::vector<std::int64_t> dims;
    std::vector<std::int64_t> strides;
    Tloat_DataTypeId dtype = 0;
    std::int64_t offset = 0;
};

#ifdef __cplusplus
}
#endif

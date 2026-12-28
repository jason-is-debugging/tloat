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
//
#pragma once
#include "datatype_wrapper.h"
#include "storage_wrapper.h"
#include "tensor_shape_wrapper.h"
#include "tensor_stride_wrapper.h"
#include "core/tensor_abi.h"

namespace tloat::core_bridge {
class TensorDataWrapper {
public:
    TensorDataWrapper(
        storage_wrapper storage,
        DeviceWrapper device,
        TensorShapeWrapper shape,
        TensorStrideWrapper stride,
        DatatypeWrapper datatype,
        std::int64_t offset
        );

    explicit TensorDataWrapper(Tloat_Tensor* tensor_ptr);

    [[nodiscard]] std::vector<tensor_shape_dim_t> shape() const;
    [[nodiscard]] std::vector<tensor_shape_dim_t> stride() const;
    [[nodiscard]] int64_t numel() const;
    [[nodiscard]] DatatypeWrapper dtype() const;


private:
    Tloat_Tensor* tensor_ptr_ = nullptr;
};
}
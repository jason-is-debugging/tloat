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
#include <cstdint>
#include <vector>

#include "tloat/cpp/core_bridge/tensor_shape_wrapper.h"
#include "tloat/core/tensor_stride_abi.h"

namespace tloat::core_bridge {

using core_bridge::tensor_shape_dim_t;

class TensorStrideWrapper {
public:
    explicit TensorStrideWrapper(const std::vector<tensor_shape_dim_t>& dims);

    ~TensorStrideWrapper() noexcept;

    TensorStrideWrapper& operator=(const TensorStrideWrapper&) = delete;
    TensorStrideWrapper(const TensorStrideWrapper&) = delete;

    TensorStrideWrapper& operator=(TensorStrideWrapper&& data) noexcept;
    TensorStrideWrapper(TensorStrideWrapper&& data) noexcept;

    [[nodiscard]] Tloat_TensorStride* get_abi_handler_pointer() const;

    tensor_shape_dim_t operator[](std::int32_t index) const;

    [[nodiscard]] tensor_shape_dim_t at(int32_t index) const;

    void set(int32_t index, tensor_shape_dim_t value) const;

private:
    Tloat_TensorStride* core_stride_ptr_ = nullptr;
};

}
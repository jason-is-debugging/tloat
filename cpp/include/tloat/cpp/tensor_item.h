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
//

#pragma once

#include "tloat/cpp/core_bridge/tensor_data_wrapper.h"

namespace tloat {

template <typename T>
class TensorItem {
public:
    explicit TensorItem(const core_bridge::TensorDataWrapper& tensor_data,
                        const std::int64_t offset) : tensor_(tensor_data),
        offset_(offset) {
    }

    template <typename U>
    TensorItem& operator=(const U& value) {
        T target = static_cast<T>(value);
        tensor_.set_data_at(offset_, &target, sizeof(T));
        return *this;
    }

    template <typename U>
    // ReSharper disable once CppNonExplicitConversionOperator
    operator U() const {
        U value;
        auto value_ptr = tensor_.get_data_at(offset_);
        value = *static_cast<U*>(value_ptr);

        return value;
    }

private:
    core_bridge::TensorDataWrapper tensor_;
    std::int64_t offset_ = 0;
};


}
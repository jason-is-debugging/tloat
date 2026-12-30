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

#include "cpp/core_bridge/tensor_data_wrapper.h"

#include <algorithm>
#include <cstdint>

#include "cpp/error.h"

namespace tloat::core_bridge {

TensorDataWrapper::TensorDataWrapper(const StorageWrapper& storage,
                                     const TensorShapeWrapper& shape,
                                     const TensorStrideWrapper& stride,
                                     const DatatypeWrapper datatype,
                                     const std::int64_t offset) {

    check_abi(t_abi_tensor_create(
                  &(this->tensor_ptr_),
                  storage.get_abi_handler_pointer(),
                  shape.get_abi_handler_pointer(),
                  stride.get_abi_handler_pointer(),
                  datatype.id(),
                  offset
                  ),
              "TensorDataWrapper::TensorDataWrapper");
}

TensorDataWrapper::~TensorDataWrapper() noexcept {
    t_abi_tensor_destroy(this->tensor_ptr_);
    this->tensor_ptr_ = nullptr;
}


TensorDataWrapper::TensorDataWrapper(Tloat_Tensor* tensor_ptr)
    : tensor_ptr_(tensor_ptr) {
}

std::vector<tensor_shape_dim_t> TensorDataWrapper::shape() const {
    long ndim = -1;
    check_abi(t_abi_tensor_get_ndim(tensor_ptr_, &ndim),
              "t_abi_tensor_get_ndim");
    std::vector<tensor_shape_dim_t> shape(static_cast<std::size_t>(ndim));
    if (ndim > 0) {
        check_abi(t_abi_tensor_get_shape(tensor_ptr_, shape.data(), ndim),
                  "t_abi_tensor_get_shape");
    }
    return shape;
}


std::vector<tensor_shape_dim_t> TensorDataWrapper::stride() const {
    long ndim = -1;
    check_abi(t_abi_tensor_get_ndim(tensor_ptr_, &ndim),
              "t_abi_tensor_get_ndim");
    std::vector<int> raw_strides(
        static_cast<std::size_t>(std::max<long>(ndim, 1)));
    if (ndim > 0) {
        check_abi(t_abi_tensor_get_stride(tensor_ptr_,
                                          raw_strides.data(),
                                          static_cast<int>(ndim)),
                  "t_abi_tensor_get_stride");
    }
    std::vector<tensor_shape_dim_t> stride(static_cast<std::size_t>(ndim));
    for (long i = 0; i < ndim; ++i) {
        stride[static_cast<std::size_t>(i)] =
            static_cast<tensor_shape_dim_t>(raw_strides[static_cast<std::size_t>
                (i)]);
    }
    return stride;
}

int64_t TensorDataWrapper::numel() const {
    long numel = -1;
    check_abi(t_abi_tensor_get_numel(tensor_ptr_, &numel),
              "t_abi_tensor_get_numel");
    return numel;
}

DatatypeWrapper TensorDataWrapper::dtype() const {
    datatype_id id = -1;
    check_abi(t_abi_tensor_get_dtype(tensor_ptr_, &id),
              "t_abi_tensor_get_dtype");
    return DatatypeWrapper(id);
}

std::int64_t TensorDataWrapper::offset() const {
    std::int64_t offset = 0;
    check_abi(t_abi_tensor_get_offset(tensor_ptr_, &offset),
              "t_abi_tensor_get_offset");
    return offset;
}

DeviceWrapper TensorDataWrapper::device() const {
    device_id_t id = -1;
    device_index_t index = -1;
    check_abi(t_abi_tensor_get_device(tensor_ptr_, &id, &index),
              "t_abi_tensor_get_device");
    return {id, index};
}

bool TensorDataWrapper::is_contiguous() const {
    std::int32_t out = 0;
    check_abi(t_abi_tensor_is_contiguous(this->tensor_ptr_, &out),
              "Tensor Data Wrapper");
    return static_cast<bool>(out);
}

StorageWrapper TensorDataWrapper::storage() const {
    Tloat_Storage* res;
    check_abi(t_abi_tensor_get_storage(tensor_ptr_, &res),
              "TensorDataWrapper::storage()");
    return StorageWrapper(res);
}


}
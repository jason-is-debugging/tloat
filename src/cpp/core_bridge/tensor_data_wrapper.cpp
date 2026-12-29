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

#include "cpp/error.h"
#include "cpp/tensor_shape.h"

namespace tloat::core_bridge {

TensorDataWrapper::TensorDataWrapper(StorageWrapper storage,
                                     DeviceWrapper device,
                                     TensorShapeWrapper shape,
                                     TensorStrideWrapper stride,
                                     DatatypeWrapper datatype,
                                     std::int64_t offset) {

}


TensorDataWrapper::TensorDataWrapper(Tloat_Tensor* tensor_ptr) {
    tensor_ptr_ = tensor_ptr;
}

std::vector<tensor_shape_dim_t> TensorDataWrapper::shape() const {
    std::vector<tensor_shape_dim_t> shape;
    long ndim = -1;
    check_abi(t_abi_tensor_get_ndim(tensor_ptr_, &ndim), t_abi_get_message());
    shape.resize(ndim);
    check_abi(t_abi_tensor_get_shape(tensor_ptr_, shape.data(), ndim),
              t_abi_get_message());
    return shape;
}


std::vector<tensor_shape_dim_t> TensorDataWrapper::stride() const {
    std::vector<tensor_shape_dim_t> stride;
    long ndim = -1;
    check_abi(t_abi_tensor_get_ndim(tensor_ptr_, &ndim), t_abi_get_message());
    stride.resize(ndim);
    check_abi(t_abi_tensor_get_shape(tensor_ptr_, stride.data(), ndim),
              t_abi_get_message());
    return stride;
}

int64_t TensorDataWrapper::numel() const {
    long numel = -1;
    check_abi(t_abi_tensor_get_numel(tensor_ptr_, &numel), t_abi_get_message());
    return numel;
}

DatatypeWrapper TensorDataWrapper::dtype() const {
    datatype_id id;
    t_abi_tensor_get_dtype(tensor_ptr_, &id);
    return DatatypeWrapper(id);
}

std::int64_t TensorDataWrapper::offset() const {
    std::int64_t offset = 0;
    t_abi_tensor_get_offset(tensor_ptr_, &offset);
    return offset;
}

DeviceWrapper TensorDataWrapper::device() const {
    device_id_t id = -1;
    device_index_t index = -1;
    check_abi(
        t_abi_tensor_get_device(tensor_ptr_, &id, &index),
        t_abi_get_message());
    return {id, index};
}


}
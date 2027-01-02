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

#include "tloat/cpp/core_bridge/tensor_data_wrapper.h"

#include <algorithm>
#include <cstdint>
#include <utility>

#include "tloat/cpp/error.h"
namespace tloat::core_bridge {

TensorDataWrapper TensorDataWrapper::from_storage(
    const StorageWrapper& storage,
    const TensorShapeWrapper& shape,
    const DatatypeWrapper& dtype,
    const TensorStrideWrapper* stride,
    const std::int64_t offset) {
    Tloat_Tensor* tensor = nullptr;
    check_abi(t_abi_tensor_create(&tensor,
                                  storage.get_abi_handler_pointer(),
                                  shape.get_abi_handler_pointer(),
                                  stride == nullptr
                                      ? nullptr
                                      : stride->get_abi_handler_pointer(),
                                  dtype.id(),
                                  offset),
              "t_abi_tensor_create");
    return TensorDataWrapper(tensor);
}

TensorDataWrapper::TensorDataWrapper(Tloat_Tensor* tensor_ptr)
    : tensor_ptr_(tensor_ptr,
                  [](Tloat_Tensor* p) {
                      (void) t_abi_tensor_destroy(p);
                  }) {
}

TensorDataWrapper::TensorDataWrapper(const TensorDataWrapper& other) = default;

TensorDataWrapper& TensorDataWrapper::operator=(
    const TensorDataWrapper& other) = default;

TensorDataWrapper::TensorDataWrapper(TensorDataWrapper&& other) noexcept
= default;

TensorDataWrapper& TensorDataWrapper::operator=(
    TensorDataWrapper&& other) noexcept = default;

TensorDataWrapper::~TensorDataWrapper() noexcept = default;

std::vector<tensor_shape_dim_t> TensorDataWrapper::shape() const {
    int64_t ndim = -1;
    check_abi(t_abi_tensor_get_ndim(tensor_ptr_.get(), &ndim),
              "t_abi_tensor_get_ndim");
    std::vector<tensor_shape_dim_t> shape(static_cast<std::size_t>(ndim));
    if (ndim > 0) {
        check_abi(t_abi_tensor_get_shape(tensor_ptr_.get(), shape.data(), ndim),
                  "t_abi_tensor_get_shape");
    }
    return shape;
}


std::vector<tensor_shape_dim_t> TensorDataWrapper::stride() const {
    int64_t ndim = -1;
    check_abi(t_abi_tensor_get_ndim(tensor_ptr_.get(), &ndim),
              "t_abi_tensor_get_ndim");
    std::vector<int32_t> raw_strides(
        static_cast<std::size_t>(std::max<int64_t>(ndim, 1)));
    if (ndim > 0) {
        check_abi(t_abi_tensor_get_stride(tensor_ptr_.get(),
                                          raw_strides.data(),
                                          static_cast<int32_t>(ndim)),
                  "t_abi_tensor_get_stride");
    }
    std::vector<tensor_shape_dim_t> stride(static_cast<std::size_t>(ndim));
    for (int64_t i = 0; i < ndim; ++i) {
        stride[static_cast<std::size_t>(i)] =
            static_cast<tensor_shape_dim_t>(raw_strides[static_cast<std::size_t>
                (i)]);
    }
    return stride;
}

int64_t TensorDataWrapper::numel() const {
    int64_t numel = -1;
    check_abi(t_abi_tensor_get_numel(tensor_ptr_.get(), &numel),
              "t_abi_tensor_get_numel");
    return numel;
}

DatatypeWrapper TensorDataWrapper::dtype() const {
    datatype_id id = -1;
    check_abi(t_abi_tensor_get_dtype(tensor_ptr_.get(), &id),
              "t_abi_tensor_get_dtype");
    return DatatypeWrapper(id);
}

std::int64_t TensorDataWrapper::offset() const {
    std::int64_t offset = 0;
    check_abi(t_abi_tensor_get_offset(tensor_ptr_.get(), &offset),
              "t_abi_tensor_get_offset");
    return offset;
}

DeviceWrapper TensorDataWrapper::device() const {
    device_id_t id = -1;
    device_index_t index = -1;
    check_abi(t_abi_tensor_get_device(tensor_ptr_.get(), &id, &index),
              "t_abi_tensor_get_device");
    return {id, index};
}

bool TensorDataWrapper::is_contiguous() const {
    std::int32_t out = 0;
    check_abi(t_abi_tensor_is_contiguous(this->tensor_ptr_.get(), &out),
              "Tensor Data Wrapper");
    return static_cast<bool>(out);
}

StorageWrapper TensorDataWrapper::storage() const {
    Tloat_Storage* res;
    check_abi(t_abi_tensor_get_storage(tensor_ptr_.get(), &res),
              "TensorDataWrapper::storage()");
    return StorageWrapper(res);
}

const Tloat_Tensor* TensorDataWrapper::get_abi_handler_pointer() const {
    return tensor_ptr_.get();
}

void* TensorDataWrapper::get_data_at(const int64_t index_offset) const {
    return reinterpret_cast<void*>(storage().get().data()
        + (index_offset + offset()) * dtype().bytes());
}

void TensorDataWrapper::set_data_at(const int64_t index_offset,
                                    const void* data,
                                    const int64_t nbytes) const {
    if (nbytes != dtype().bytes()) {
        throw std::runtime_error(
            "the width of element does not fit the datatype in core");
    }
    storage().copy_from_host_at(
        (offset() + index_offset) * dtype().bytes(),
        data,
        dtype().bytes());
}

// ReSharper disable once CppMemberFunctionMayBeConst
Tloat_Tensor* TensorDataWrapper::get_mutable_abi_handler_pointer() {
    return tensor_ptr_.get();
}

}
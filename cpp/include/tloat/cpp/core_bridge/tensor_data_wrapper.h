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
#include <memory>

#include "tloat/core/tensor_abi.h"

#include "tloat/cpp/core_bridge/datatype_wrapper.h"
#include "tloat/cpp/core_bridge/storage_wrapper.h"
#include "tloat/cpp/core_bridge/tensor_shape_wrapper.h"
#include "tloat/cpp/core_bridge/tensor_stride_wrapper.h"

namespace tloat::core_bridge {
/** @brief Shared-ownership wrapper around a core `Tloat_Tensor*` handle.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Every `TensorDataWrapper` shares ownership of one core tensor
 *  handle (its metadata: shape/stride/offset/dtype) via a shared control
 *  block; copying yields another alias to the same handle, and the handle is
 *  destroyed once the last alias goes away. Distinct metadata corresponds to
 *  distinct tensor handles created through the core ABI; different handles
 *  share the same underlying `Storage` block. Only `Storage` has an
 *  owning/view distinction; a tensor handle is never a view.
 */
class TensorDataWrapper {
public:
    static TensorDataWrapper from_storage(
        const StorageWrapper& storage,
        const TensorShapeWrapper& shape,
        const DatatypeWrapper& dtype,
        const TensorStrideWrapper* stride = nullptr,
        std::int64_t offset = 0);

    /** @brief Adopt a newly created core tensor handle (out-retained-caller-owned).
     *  @param[in] tensor_ptr (in-out-mutable) Core tensor handle created by
     *  t_abi_tensor_copy or t_abi_tensor_create; nullptr yields an empty
     *  wrapper. Ownership transfers to this wrapper, which calls
     *  t_abi_tensor_destroy when the last alias is destroyed.
     */
    explicit TensorDataWrapper(Tloat_Tensor* tensor_ptr);

    /** @brief Share ownership with @p other without creating a new handle. */
    TensorDataWrapper(const TensorDataWrapper& other);
    TensorDataWrapper& operator=(const TensorDataWrapper& other);

    TensorDataWrapper(TensorDataWrapper&& other) noexcept;
    TensorDataWrapper& operator=(TensorDataWrapper&& other) noexcept;
    ~TensorDataWrapper() noexcept;

    [[nodiscard]] std::vector<tensor_shape_dim_t> shape() const;
    [[nodiscard]] std::vector<tensor_shape_dim_t> stride() const;
    [[nodiscard]] int64_t numel() const;
    [[nodiscard]] DatatypeWrapper dtype() const;
    [[nodiscard]] std::int64_t offset() const;
    [[nodiscard]] DeviceWrapper device() const;
    [[nodiscard]] bool is_contiguous() const;
    [[nodiscard]] StorageWrapper storage() const;
    [[nodiscard]] const Tloat_Tensor* get_abi_handler_pointer() const;
    [[nodiscard]] void* get_data_at(int64_t index_offset) const;
    void set_data_at(int64_t index_offset, const void* data, int64_t nbytes) const;

    // ---------------------- Mutable access (non-const only) ----------------------
    [[nodiscard]] Tloat_Tensor* get_mutable_abi_handler_pointer();

private:
    std::shared_ptr<Tloat_Tensor> tensor_ptr_;
};
}
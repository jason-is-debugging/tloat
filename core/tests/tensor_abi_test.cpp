//  Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
//  Licensed under the Apache License, Version 2.0 (the "License");
//  you may not use this file except in compliance with the License.
//  You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
//
//  Unless required by applicable law or agreed to in writing, software
//  distributed under the License is distributed on an "AS IS" BASIS,
//  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//  See the License for the specific language governing permissions and
//  limitations under the License.
//
//  Contributors:
//  Jason Shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//
//

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <string>

#include "tloat/core/abi_spec.h"
#include "tloat/core/constants.h"
#include "tloat/core/tensor_abi.h"
#include "internal/include/device_impl.h"

namespace {

Tloat_DataTypeId float32_id() {
    Tloat_DataTypeId id = -1;
    EXPECT_EQ(t_abi_datatype_lookup(
                  std::string(Tloat_DTypeName_Float32)
                  .c_str(),
                  &id),
              Tloat_Success);
    return id;
}

Tloat_Device* make_cpu_device() {
    Tloat_Device* device = nullptr;
    EXPECT_EQ(t_abi_device_create(&device, 0, 0), Tloat_Success);
    return device;
}

Tloat_Storage* make_storage(const std::int64_t nbytes) {
    Tloat_Device* device = make_cpu_device();
    Tloat_Storage* storage = nullptr;
    EXPECT_EQ(t_abi_storage_create(&storage, nbytes, 64, device),
              Tloat_Success);
    EXPECT_EQ(t_abi_device_destroy(device), Tloat_Success);
    return storage;
}

Tloat_TensorShape* make_shape(const std::initializer_list<std::int64_t> dims) {
    Tloat_TensorShape* shape = nullptr;
    EXPECT_EQ(t_abi_tensor_shape_create_from_data(
                  &shape, (dims.size()), dims.begin()),
              Tloat_Success);
    return shape;
}

} // namespace

TEST(TensorAbiTest, CreateTensorWithExplicitShapeUsesCompactStrides) {
    Tloat_Storage* storage = make_storage(24 * 4);
    Tloat_TensorShape* shape = make_shape({2, 3, 4});
    const auto dtype = float32_id();

    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, shape, nullptr, dtype, 0),
              Tloat_Success);
    ASSERT_NE(tensor, nullptr);

    std::int64_t ndim = -1;
    ASSERT_EQ(t_abi_tensor_get_ndim(tensor, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 3);

    std::array<std::int64_t, 3> dims{};
    ASSERT_EQ(t_abi_tensor_get_shape(tensor, dims.data(), 3), Tloat_Success);
    EXPECT_EQ(dims, (std::array<std::int64_t, 3>{2, 3, 4}));

    std::array<int, 3> strides{};
    ASSERT_EQ(t_abi_tensor_get_stride(tensor, strides.data(), 3),
              Tloat_Success);
    EXPECT_EQ(strides, (std::array{12, 4, 1}));

    std::int64_t numel = 0;
    ASSERT_EQ(t_abi_tensor_get_numel(tensor, &numel), Tloat_Success);
    EXPECT_EQ(numel, 24u);

    std::int64_t nbytes = 0;
    ASSERT_EQ(t_abi_tensor_get_nbytes(tensor, &nbytes), Tloat_Success);
    EXPECT_EQ(nbytes, 96);

    int contiguous = 0;
    ASSERT_EQ(t_abi_tensor_is_contiguous(tensor, &contiguous), Tloat_Success);
    EXPECT_EQ(contiguous, 1);

    Tloat_DataTypeId out_dtype = -1;
    ASSERT_EQ(t_abi_tensor_get_dtype(tensor, &out_dtype), Tloat_Success);
    EXPECT_EQ(out_dtype, dtype);

    EXPECT_EQ(t_abi_tensor_validate(tensor), Tloat_Success);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, CopySharesStorageAndOutlivesSource) {
    Tloat_Storage* storage = make_storage(16);
    Tloat_TensorShape* shape = make_shape({2});
    const auto dtype = float32_id();

    Tloat_Tensor* src = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&src, storage, shape, nullptr, dtype, 0),
              Tloat_Success);
    ASSERT_NE(src, nullptr);

    Tloat_Tensor* dst = nullptr;
    ASSERT_EQ(t_abi_tensor_copy(&dst, src), Tloat_Success);
    ASSERT_NE(dst, nullptr);
    EXPECT_NE(dst, src);

    int shares = 0;
    ASSERT_EQ(t_abi_tensor_shares_storage(src, dst, &shares), Tloat_Success);
    EXPECT_EQ(shares, 1);

    std::int64_t numel = -1;
    ASSERT_EQ(t_abi_tensor_get_numel(dst, &numel), Tloat_Success);
    EXPECT_EQ(numel, 2);
    EXPECT_EQ(t_abi_tensor_validate(dst), Tloat_Success);

    EXPECT_EQ(t_abi_tensor_destroy(src), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_validate(dst), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_destroy(dst), Tloat_Success);

    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, CopyRejectsNullArguments) {
    Tloat_Tensor* dst = nullptr;
    EXPECT_EQ(t_abi_tensor_copy(&dst, nullptr), Tloat_Error_Nullptr);
    EXPECT_EQ(dst, nullptr);

    Tloat_Tensor* dummy = nullptr;
    EXPECT_EQ(t_abi_tensor_copy(nullptr, dummy), Tloat_Error_Nullptr);
}

TEST(TensorAbiTest, ScalarTensorWithNullShape) {
    const Tloat_Storage* storage = make_storage(4);
    const auto dtype = float32_id();

    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, nullptr, nullptr, dtype, 0),
              Tloat_Success);

    std::int64_t ndim = -1;
    ASSERT_EQ(t_abi_tensor_get_ndim(tensor, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 0);

    std::int64_t numel = 0;
    ASSERT_EQ(t_abi_tensor_get_numel(tensor, &numel), Tloat_Success);
    EXPECT_EQ(numel, 1u);

    int contiguous = 0;
    ASSERT_EQ(t_abi_tensor_is_contiguous(tensor, &contiguous), Tloat_Success);
    EXPECT_EQ(contiguous, 1);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, NonCompactStridesAreNotContiguous) {
    const Tloat_Storage* storage = make_storage(6 * 4);
    const Tloat_TensorShape* shape = make_shape({2, 3});
    Tloat_TensorStride* stride = nullptr;
    constexpr std::array<std::int64_t, 2> stride_data = {1, 2};
    ASSERT_EQ(t_abi_tensor_stride_create_from_data(&stride, 2,
                  stride_data.data()),
              Tloat_Success);
    const auto dtype = float32_id();

    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, shape, stride, dtype, 0),
              Tloat_Success);

    int contiguous = 1;
    ASSERT_EQ(t_abi_tensor_is_contiguous(tensor, &contiguous), Tloat_Success);
    EXPECT_EQ(contiguous, 0);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_stride_destroy(stride), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, ShapeStrideNdimMismatchReturnsShapeMismatch) {
    const Tloat_Storage* storage = make_storage(24 * 4);
    const Tloat_TensorShape* shape = make_shape({2, 3});
    Tloat_TensorStride* stride = nullptr;
    constexpr std::array<std::int64_t, 3> stride_data = {3, 1, 1};
    ASSERT_EQ(t_abi_tensor_stride_create_from_data(&stride, 3,
                  stride_data.data()),
              Tloat_Success);

    Tloat_Tensor* tensor = nullptr;
    EXPECT_EQ(t_abi_tensor_create(&tensor, storage, shape, stride,
                  float32_id(), 0),
              Tloat_Error_TensorShapeMismatch);
    EXPECT_EQ(tensor, nullptr);

    EXPECT_EQ(t_abi_tensor_stride_destroy(stride), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, CreateRejectsNullInputs) {
    const Tloat_Storage* storage = make_storage(16);
    Tloat_Tensor* tensor = nullptr;

    EXPECT_EQ(t_abi_tensor_create(nullptr, storage, nullptr, nullptr,
                  float32_id(), -1),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_create(&tensor, nullptr, nullptr, nullptr,
                  float32_id(), 0),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_create(&tensor, storage, nullptr, nullptr,
                  float32_id(), -1),
              Tloat_Error_InputInvalid);

    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, CreateRejectsUnregisteredDtype) {
    const Tloat_Storage* storage = make_storage(16);
    Tloat_Tensor* tensor = nullptr;
    constexpr Tloat_DataTypeId unknown_dtype = 0xFFFFFFF;

    EXPECT_EQ(t_abi_tensor_create(&tensor, storage, nullptr, nullptr,
                  unknown_dtype, 0),
              Tloat_Error_NotFound);

    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, CreateRejectsRegionBeyondStorage) {
    const Tloat_Storage* storage = make_storage(4 * 4); // room for 4 float32
    const Tloat_TensorShape* shape = make_shape({2, 3}); // needs 6

    Tloat_Tensor* tensor = nullptr;
    EXPECT_EQ(t_abi_tensor_create(&tensor, storage, shape, nullptr,
                  float32_id(), 0),
              Tloat_Error_OutOfBound);

    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, OffsetShiftsDataPointerAndCountsTowardsBounds) {
    const Tloat_Storage* storage = make_storage(8 * 4);
    const Tloat_TensorShape* shape = make_shape({2, 3});

    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, shape, nullptr,
                  float32_id(), 2),
              Tloat_Success);

    std::int64_t offset = 0;
    ASSERT_EQ(t_abi_tensor_get_offset(tensor, &offset), Tloat_Success);
    EXPECT_EQ(offset, 2);

    void* tensor_data = nullptr;
    void* storage_data = nullptr;
    ASSERT_EQ(t_abi_tensor_get_data(tensor, &tensor_data), Tloat_Success);
    ASSERT_EQ(t_abi_storage_get_data(storage, &storage_data), Tloat_Success);
    EXPECT_EQ(tensor_data,
              static_cast<char*>(storage_data) + 2 * sizeof(float));

    // offset 2 + 6 elements exceeds the 8 element storage.
    Tloat_Tensor* too_far = nullptr;
    EXPECT_EQ(t_abi_tensor_create(&too_far, storage, shape, nullptr,
                  float32_id(), 3),
              Tloat_Error_OutOfBound);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, ViewsShareStorageWithBase) {
    const Tloat_Storage* storage = make_storage(24 * 4);
    const Tloat_TensorShape* shape = make_shape({2, 3, 4});

    Tloat_Tensor* base = nullptr;
    Tloat_Tensor* view = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&base, storage, shape, nullptr,
                  float32_id(), 0),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_create(&view, storage, shape, nullptr,
                  float32_id(), 0),
              Tloat_Success);

    int shares = 0;
    ASSERT_EQ(t_abi_tensor_shares_storage(base, view, &shares), Tloat_Success);
    EXPECT_EQ(shares, 1);

    // Destroying the base keeps the storage alive through the view.
    EXPECT_EQ(t_abi_tensor_destroy(base), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_validate(view), Tloat_Success);

    EXPECT_EQ(t_abi_tensor_destroy(view), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, GetMetadataRejectsNullInputs) {
    std::int64_t ndim = 0;
    EXPECT_EQ(t_abi_tensor_get_ndim(nullptr, &ndim), Tloat_Error_Nullptr);

    Tloat_Storage* storage = make_storage(16);
    Tloat_TensorShape* shape = make_shape({2, 2});
    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, shape, nullptr,
                  float32_id(), 0),
              Tloat_Success);

    EXPECT_EQ(t_abi_tensor_get_ndim(tensor, nullptr), Tloat_Error_Nullptr);

    std::array<std::int64_t, 4> dims{};
    EXPECT_EQ(t_abi_tensor_get_shape(tensor, nullptr, 4),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_get_shape(tensor, dims.data(), 0),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_tensor_get_shape(tensor, dims.data(), 1),
              Tloat_Error_OutOfBound);

    EXPECT_EQ(t_abi_tensor_get_dtype(tensor, nullptr), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_get_device(tensor, nullptr, nullptr),
              Tloat_Error_Nullptr);
    Tloat_DeviceTypeId out_type = -1;
    int out_index = -1;
    EXPECT_EQ(t_abi_tensor_get_device(tensor, &out_type, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_get_device(tensor, nullptr, &out_index),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_get_offset(tensor, nullptr), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_get_data(tensor, nullptr), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_get_numel(tensor, nullptr), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_get_nbytes(tensor, nullptr), Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, DeviceComesFromStorage) {
    const Tloat_Storage* storage = make_storage(8);
    Tloat_Device* device = make_cpu_device();
    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, nullptr, nullptr,
                  float32_id(), 0),
              Tloat_Success);

    Tloat_DeviceTypeId out_type = -1;
    int out_index = -1;
    ASSERT_EQ(t_abi_tensor_get_device(tensor, &out_type, &out_index),
              Tloat_Success);
    EXPECT_EQ(out_type, device->device_type_id);
    EXPECT_EQ(out_index, device->device_index);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_device_destroy(device), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, SetMetadataRejectsInvalidInputs) {
    const Tloat_Storage* storage = make_storage(24 * 4);
    const Tloat_TensorShape* shape = make_shape({2, 3, 4});
    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, shape, nullptr,
                  float32_id(), 0),
              Tloat_Success);

    EXPECT_EQ(t_abi_tensor_set_dim(nullptr, 0, 1), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_set_dim(tensor, -1, 1), Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_tensor_set_dim(tensor, 3, 1), Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_tensor_set_dim(tensor, 0, -1), Tloat_Error_InputInvalid);

    EXPECT_EQ(t_abi_tensor_set_stride(nullptr, 0, 1), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_set_stride(tensor, -1, 1), Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_tensor_set_stride(tensor, 3, 1), Tloat_Error_OutOfBound);

    EXPECT_EQ(t_abi_tensor_set_offset(nullptr, 0), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_set_offset(tensor, -1), Tloat_Error_InputInvalid);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, MutatingMetadataIsRecheckedByValidate) {
    const Tloat_Storage* storage = make_storage(4 * 4); // 4 float32
    const Tloat_TensorShape* shape = make_shape({2, 2});
    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, shape, nullptr,
                  float32_id(), 0),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_validate(tensor), Tloat_Success);

    ASSERT_EQ(t_abi_tensor_set_dim(tensor, 0, 4), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_validate(tensor), Tloat_Error_OutOfBound);

    ASSERT_EQ(t_abi_tensor_set_dim(tensor, 0, 2), Tloat_Success);
    ASSERT_EQ(t_abi_tensor_set_offset(tensor, 1), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_validate(tensor), Tloat_Error_OutOfBound);

    ASSERT_EQ(t_abi_tensor_set_offset(tensor, 0), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_validate(tensor), Tloat_Success);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, SharesStorageRejectsNullInputs) {
    int shares = 0;
    EXPECT_EQ(t_abi_tensor_shares_storage(nullptr, nullptr, &shares),
              Tloat_Error_Nullptr);

    const Tloat_Storage* storage = make_storage(8);
    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, nullptr, nullptr,
                  float32_id(), 0),
              Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shares_storage(tensor, tensor, nullptr),
              Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, CopyHostAtUsesElementOffsetAndDtypeSize) {
    Tloat_Storage* storage = make_storage(10 * 4);
    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, nullptr, nullptr,
                  float32_id(), 2),
              Tloat_Success);

    // Relative element offset 1 => storage element (2 + 1) = 3.
    const float src[2] = {1.5f, -2.25f};
    ASSERT_EQ(t_abi_tensor_copy_from_host_at(tensor, src, 1, sizeof(src)),
              Tloat_Success);

    // Relative element offset -2 => storage element (2 - 2) = 0.
    std::array<float, 10> out{};
    ASSERT_EQ(t_abi_tensor_copy_to_host_at(tensor, out.data(), -2,
                                           sizeof(out)),
              Tloat_Success);
    EXPECT_FLOAT_EQ(out[3], 1.5f);
    EXPECT_FLOAT_EQ(out[4], -2.25f);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST(TensorAbiTest, CopyHostAtRejectsInvalidRanges) {
    Tloat_Storage* storage = make_storage(4 * 4);
    Tloat_Tensor* tensor = nullptr;
    ASSERT_EQ(t_abi_tensor_create(&tensor, storage, nullptr, nullptr,
                  float32_id(), 1),
              Tloat_Success);

    const float value = 1.0f;
    float out_value = 0.0f;
    EXPECT_EQ(t_abi_tensor_copy_from_host_at(nullptr, &value, 0, sizeof(value)),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_copy_from_host_at(tensor, nullptr, 0, sizeof(value)),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_copy_to_host_at(nullptr, &out_value, 0, sizeof(value)),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_copy_to_host_at(tensor, nullptr, 0, sizeof(value)),
              Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_tensor_copy_from_host_at(tensor, &value, 0, -1),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_tensor_copy_to_host_at(tensor, &out_value, 0, -1),
              Tloat_Error_InputInvalid);

    // tensor->offset == 1, so a relative element offset of -2 is out of range.
    EXPECT_EQ(t_abi_tensor_copy_from_host_at(tensor, &value, -2, sizeof(value)),
              Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_tensor_copy_to_host_at(tensor, &out_value, 3, sizeof(value)),
              Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_tensor_copy_from_host_at(tensor, &value, 0,
                                             std::int64_t{4} * 4 + 1),
              Tloat_Error_OutOfBound);

    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}
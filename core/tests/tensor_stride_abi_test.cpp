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
#include <string>

#include "tloat/core/abi_spec.h"
#include "tloat/core/tensor_stride_abi.h"

namespace {

std::array<std::int64_t, 8> read_strides(const Tloat_TensorStride* stride) {
    std::array<std::int64_t, 8> strides{};
    EXPECT_EQ(t_abi_tensor_stride_get_data(stride, strides.data(),
                                              static_cast<int>(strides.size())),
              Tloat_Success);
    return strides;
}

}  // namespace

TEST(TensorStrideAbiTest, CreateEmptyStride) {
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_tensor_stride_create(&stride, 0), Tloat_Success);
    ASSERT_NE(stride, nullptr);

    std::int64_t ndim = -1;
    ASSERT_EQ(t_abi_tensor_stride_get_ndim(stride, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 0);

    EXPECT_EQ(t_abi_tensor_stride_destroy(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, CreateStrideIsZeroInitializedAndSettable) {
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_tensor_stride_create(&stride, 3), Tloat_Success);

    std::int64_t ndim = -1;
    ASSERT_EQ(t_abi_tensor_stride_get_ndim(stride, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 3);
    EXPECT_EQ(read_strides(stride), (std::array<std::int64_t, 8>{0, 0, 0}));

    ASSERT_EQ(t_abi_tensor_stride_set_dim(stride, 0, 4), Tloat_Success);
    ASSERT_EQ(t_abi_tensor_stride_set_dim(stride, 1, 2), Tloat_Success);
    ASSERT_EQ(t_abi_tensor_stride_set_dim(stride, 2, 1), Tloat_Success);
    EXPECT_EQ(read_strides(stride), (std::array<std::int64_t, 8>{4, 2, 1}));

    EXPECT_EQ(t_abi_tensor_stride_destroy(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, CreateFromData) {
    constexpr std::array<std::int64_t, 3> data = {4, 2, 1};
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_tensor_stride_create_from_data(
                  &stride, static_cast<int>(data.size()), data.data()),
              Tloat_Success);

    std::int64_t ndim = -1;
    ASSERT_EQ(t_abi_tensor_stride_get_ndim(stride, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 3);
    EXPECT_EQ(read_strides(stride), (std::array<std::int64_t, 8>{4, 2, 1}));

    EXPECT_EQ(t_abi_tensor_stride_destroy(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, CreateStrideRejectsInvalidInputs) {
    EXPECT_EQ(t_abi_tensor_stride_create(nullptr, 0), Tloat_Error_Nullptr);

    Tloat_TensorStride* stride = nullptr;
    EXPECT_EQ(t_abi_tensor_stride_create(&stride, -1),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(stride, nullptr);
}

TEST(TensorStrideAbiTest, CreateFromDataRejectsInvalidInputs) {
    Tloat_TensorStride* stride = nullptr;
    EXPECT_EQ(t_abi_tensor_stride_create_from_data(nullptr, 0, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_stride_create_from_data(&stride, 2, nullptr),
              Tloat_Error_Nullptr);

    // A zero size stride with null data is valid.
    ASSERT_EQ(t_abi_tensor_stride_create_from_data(&stride, 0, nullptr),
              Tloat_Success);
    EXPECT_EQ(t_abi_tensor_stride_destroy(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, GetNdimAndDataRejectInvalidInputs) {
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_tensor_stride_create(&stride, 2), Tloat_Success);

    std::int64_t ndim = 0;
    EXPECT_EQ(t_abi_tensor_stride_get_ndim(nullptr, &ndim),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_stride_get_ndim(stride, nullptr),
              Tloat_Error_Nullptr);

    std::array<std::int64_t, 4> strides{};
    EXPECT_EQ(t_abi_tensor_stride_get_data(nullptr, strides.data(), 4),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_stride_get_data(stride, nullptr, 4),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_stride_get_data(stride, strides.data(), 0),
              Tloat_Error_InputInvalid);

    EXPECT_EQ(t_abi_tensor_stride_destroy(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, GetDataWithTooSmallBufferReturnsOutOfBound) {
    constexpr std::array<std::int64_t, 3> data = {4, 2, 1};
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_tensor_stride_create_from_data(&stride, 3, data.data()),
              Tloat_Success);

    std::array<std::int64_t, 2> small{};
    EXPECT_EQ(t_abi_tensor_stride_get_data(stride, small.data(),
                                              static_cast<int>(small.size())),
              Tloat_Error_OutOfBound);
    EXPECT_NE(std::string(t_abi_get_message()).find("too small"),
              std::string::npos);

    EXPECT_EQ(t_abi_tensor_stride_destroy(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, SetDimRejectsInvalidInputs) {
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_tensor_stride_create(&stride, 2), Tloat_Success);

    EXPECT_EQ(t_abi_tensor_stride_set_dim(nullptr, 0, 1),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_stride_set_dim(stride, -1, 1),
              Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_tensor_stride_set_dim(stride, 2, 1),
              Tloat_Error_OutOfBound);

    EXPECT_EQ(t_abi_tensor_stride_destroy(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, CompareStrides) {
    constexpr std::array<std::int64_t, 3> data = {4, 2, 1};
    constexpr std::array<std::int64_t, 3> same = {4, 2, 1};
    constexpr std::array<std::int64_t, 3> different = {4, 2, 2};
    constexpr std::array<std::int64_t, 2> shorter = {4, 2};

    Tloat_TensorStride* lhs = nullptr;
    Tloat_TensorStride* rhs_same = nullptr;
    Tloat_TensorStride* rhs_different = nullptr;
    Tloat_TensorStride* rhs_shorter = nullptr;
    ASSERT_EQ(t_abi_tensor_stride_create_from_data(&lhs, 3, data.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_stride_create_from_data(&rhs_same, 3, same.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_stride_create_from_data(
                  &rhs_different, 3, different.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_stride_create_from_data(
                  &rhs_shorter, 2, shorter.data()),
              Tloat_Success);

    int equal = -1;
    ASSERT_EQ(t_abi_tensor_stride_compare(lhs, rhs_same, &equal), Tloat_Success);
    EXPECT_EQ(equal, 1);

    ASSERT_EQ(t_abi_tensor_stride_compare(lhs, rhs_different, &equal),
              Tloat_Success);
    EXPECT_EQ(equal, 0);

    ASSERT_EQ(t_abi_tensor_stride_compare(lhs, rhs_shorter, &equal),
              Tloat_Success);
    EXPECT_EQ(equal, 0);

    ASSERT_EQ(t_abi_tensor_stride_compare(lhs, lhs, &equal), Tloat_Success);
    EXPECT_EQ(equal, 1);

    EXPECT_EQ(t_abi_tensor_stride_compare(lhs, rhs_same, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_stride_compare(lhs, nullptr, &equal),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_stride_compare(nullptr, lhs, &equal),
              Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_tensor_stride_destroy(lhs), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_stride_destroy(rhs_same), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_stride_destroy(rhs_different), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_stride_destroy(rhs_shorter), Tloat_Success);
}

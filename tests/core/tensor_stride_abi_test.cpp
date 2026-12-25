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

#include "core/abi_spec.h"
#include "core/tensor_stride_abi.h"

namespace {

std::array<int, 8> read_strides(const Tloat_TensorStride* stride) {
    std::array<int, 8> strides{};
    EXPECT_EQ(t_abi_get_tensor_stride_data(stride, strides.data(),
                                          static_cast<int>(strides.size())),
              Tloat_Success);
    return strides;
}

}  // namespace

TEST(TensorStrideAbiTest, CreateEmptyStride) {
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_create_tensor_stride(&stride, 0), Tloat_Success);
    ASSERT_NE(stride, nullptr);

    int ndim = -1;
    ASSERT_EQ(t_abi_get_tensor_stride_ndim(stride, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 0);

    EXPECT_EQ(t_abi_destroy_tensor_stride(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, CreateStrideIsZeroInitializedAndSettable) {
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_create_tensor_stride(&stride, 3), Tloat_Success);

    int ndim = -1;
    ASSERT_EQ(t_abi_get_tensor_stride_ndim(stride, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 3);
    EXPECT_EQ(read_strides(stride), (std::array<int, 8>{0, 0, 0}));

    ASSERT_EQ(t_abi_set_tensor_stride_dim(stride, 0, 4), Tloat_Success);
    ASSERT_EQ(t_abi_set_tensor_stride_dim(stride, 1, 2), Tloat_Success);
    ASSERT_EQ(t_abi_set_tensor_stride_dim(stride, 2, 1), Tloat_Success);
    EXPECT_EQ(read_strides(stride), (std::array<int, 8>{4, 2, 1}));

    EXPECT_EQ(t_abi_destroy_tensor_stride(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, CreateFromData) {
    constexpr std::array data = {4, 2, 1};
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_create_tensor_stride_from_data(
                  &stride, static_cast<int>(data.size()), data.data()),
              Tloat_Success);

    int ndim = -1;
    ASSERT_EQ(t_abi_get_tensor_stride_ndim(stride, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 3);
    EXPECT_EQ(read_strides(stride), (std::array<int, 8>{4, 2, 1}));

    EXPECT_EQ(t_abi_destroy_tensor_stride(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, CreateStrideRejectsInvalidInputs) {
    EXPECT_EQ(t_abi_create_tensor_stride(nullptr, 0), Tloat_Error_Nullptr);

    Tloat_TensorStride* stride = nullptr;
    EXPECT_EQ(t_abi_create_tensor_stride(&stride, -1),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(stride, nullptr);
}

TEST(TensorStrideAbiTest, CreateFromDataRejectsInvalidInputs) {
    Tloat_TensorStride* stride = nullptr;
    EXPECT_EQ(t_abi_create_tensor_stride_from_data(nullptr, 0, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_create_tensor_stride_from_data(&stride, 2, nullptr),
              Tloat_Error_Nullptr);

    // A zero size stride with null data is valid.
    ASSERT_EQ(t_abi_create_tensor_stride_from_data(&stride, 0, nullptr),
              Tloat_Success);
    EXPECT_EQ(t_abi_destroy_tensor_stride(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, GetNdimAndDataRejectInvalidInputs) {
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_create_tensor_stride(&stride, 2), Tloat_Success);

    int ndim = 0;
    EXPECT_EQ(t_abi_get_tensor_stride_ndim(nullptr, &ndim),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_get_tensor_stride_ndim(stride, nullptr),
              Tloat_Error_Nullptr);

    std::array<int, 4> strides{};
    EXPECT_EQ(t_abi_get_tensor_stride_data(nullptr, strides.data(), 4),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_get_tensor_stride_data(stride, nullptr, 4),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_get_tensor_stride_data(stride, strides.data(), 0),
              Tloat_Error_InputInvalid);

    EXPECT_EQ(t_abi_destroy_tensor_stride(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, GetDataWithTooSmallBufferReturnsOutOfBound) {
    constexpr std::array data = {4, 2, 1};
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_create_tensor_stride_from_data(&stride, 3, data.data()),
              Tloat_Success);

    std::array<int, 2> small{};
    EXPECT_EQ(t_abi_get_tensor_stride_data(stride, small.data(),
                                          static_cast<int>(small.size())),
              Tloat_Error_OutOfBound);
    EXPECT_NE(std::string(get_message()).find("too small"),
              std::string::npos);

    EXPECT_EQ(t_abi_destroy_tensor_stride(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, SetDimRejectsInvalidInputs) {
    Tloat_TensorStride* stride = nullptr;
    ASSERT_EQ(t_abi_create_tensor_stride(&stride, 2), Tloat_Success);

    EXPECT_EQ(t_abi_set_tensor_stride_dim(nullptr, 0, 1),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_set_tensor_stride_dim(stride, -1, 1),
              Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_set_tensor_stride_dim(stride, 2, 1),
              Tloat_Error_OutOfBound);

    EXPECT_EQ(t_abi_destroy_tensor_stride(stride), Tloat_Success);
}

TEST(TensorStrideAbiTest, CompareStrides) {
    constexpr std::array data = {4, 2, 1};
    constexpr std::array same = {4, 2, 1};
    constexpr std::array different = {4, 2, 2};
    constexpr std::array shorter = {4, 2};

    Tloat_TensorStride* lhs = nullptr;
    Tloat_TensorStride* rhs_same = nullptr;
    Tloat_TensorStride* rhs_different = nullptr;
    Tloat_TensorStride* rhs_shorter = nullptr;
    ASSERT_EQ(t_abi_create_tensor_stride_from_data(&lhs, 3, data.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_create_tensor_stride_from_data(&rhs_same, 3, same.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_create_tensor_stride_from_data(
                  &rhs_different, 3, different.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_create_tensor_stride_from_data(
                  &rhs_shorter, 2, shorter.data()),
              Tloat_Success);

    int equal = -1;
    ASSERT_EQ(t_abi_compare_tensor_stride(lhs, rhs_same, &equal), Tloat_Success);
    EXPECT_EQ(equal, 1);

    ASSERT_EQ(t_abi_compare_tensor_stride(lhs, rhs_different, &equal),
              Tloat_Success);
    EXPECT_EQ(equal, 0);

    ASSERT_EQ(t_abi_compare_tensor_stride(lhs, rhs_shorter, &equal),
              Tloat_Success);
    EXPECT_EQ(equal, 0);

    ASSERT_EQ(t_abi_compare_tensor_stride(lhs, lhs, &equal), Tloat_Success);
    EXPECT_EQ(equal, 1);

    EXPECT_EQ(t_abi_compare_tensor_stride(lhs, rhs_same, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_compare_tensor_stride(lhs, nullptr, &equal),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_compare_tensor_stride(nullptr, lhs, &equal),
              Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_destroy_tensor_stride(lhs), Tloat_Success);
    EXPECT_EQ(t_abi_destroy_tensor_stride(rhs_same), Tloat_Success);
    EXPECT_EQ(t_abi_destroy_tensor_stride(rhs_different), Tloat_Success);
    EXPECT_EQ(t_abi_destroy_tensor_stride(rhs_shorter), Tloat_Success);
}

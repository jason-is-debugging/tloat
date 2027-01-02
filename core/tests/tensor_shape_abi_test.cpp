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
#include "tloat/core/tensor_shape_abi.h"

namespace {

std::array<std::int64_t, 8> read_dims(const Tloat_TensorShape* shape) {
    std::array<std::int64_t, 8> dims{};
    EXPECT_EQ(t_abi_tensor_shape_get_data(shape, dims.data(),
                  static_cast<int>(dims.size())),
              Tloat_Success);
    return dims;
}

} // namespace

TEST(TensorShapeAbiTest, CreateEmptyShape) {
    Tloat_TensorShape* shape = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create(&shape, 0), Tloat_Success);
    ASSERT_NE(shape, nullptr);

    std::int64_t ndim = -1;
    ASSERT_EQ(t_abi_tensor_shape_get_ndim(shape, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 0);

    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
}

TEST(TensorShapeAbiTest, CreateShapeIsZeroInitializedAndSettable) {
    Tloat_TensorShape* shape = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create(&shape, 3), Tloat_Success);

    std::int64_t ndim = -1;
    ASSERT_EQ(t_abi_tensor_shape_get_ndim(shape, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 3);
    EXPECT_EQ(read_dims(shape), (std::array<std::int64_t, 8>{0, 0, 0}));

    ASSERT_EQ(t_abi_tensor_shape_set_dim(shape, 0, 2), Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_set_dim(shape, 1, 3), Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_set_dim(shape, 2, 4), Tloat_Success);
    EXPECT_EQ(read_dims(shape), (std::array<std::int64_t, 8>{2, 3, 4}));

    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
}

TEST(TensorShapeAbiTest, CreateFromData) {
    constexpr std::array<std::int64_t, 3> data = {2, 3, 4};
    Tloat_TensorShape* shape = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(
                  &shape, static_cast<int>(data.size()), data.data()),
              Tloat_Success);

    std::int64_t ndim = -1;
    ASSERT_EQ(t_abi_tensor_shape_get_ndim(shape, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 3);
    EXPECT_EQ(read_dims(shape), (std::array<std::int64_t, 8>{2, 3, 4}));

    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
}

TEST(TensorShapeAbiTest, CreateShapeRejectsInvalidInputs) {
    EXPECT_EQ(t_abi_tensor_shape_create(nullptr, 0), Tloat_Error_Nullptr);

    Tloat_TensorShape* shape = nullptr;
    EXPECT_EQ(t_abi_tensor_shape_create(&shape, -1),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(shape, nullptr);
}

TEST(TensorShapeAbiTest, CreateFromDataRejectsInvalidInputs) {
    Tloat_TensorShape* shape = nullptr;
    EXPECT_EQ(t_abi_tensor_shape_create_from_data(nullptr, 0, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_shape_create_from_data(&shape, 2, nullptr),
              Tloat_Error_Nullptr);

    constexpr std::array<std::int64_t,2> negative = {2, -3};
    EXPECT_EQ(t_abi_tensor_shape_create_from_data(&shape, 2, negative.data()),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(shape, nullptr);

    // A zero size shape with null data is valid.
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&shape, 0, nullptr),
              Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
}

TEST(TensorShapeAbiTest, GetDimsAndDataRejectInvalidInputs) {
    Tloat_TensorShape* shape = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create(&shape, 2), Tloat_Success);

    std::int64_t ndim = 0;
    EXPECT_EQ(t_abi_tensor_shape_get_ndim(nullptr, &ndim),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_shape_get_ndim(shape, nullptr),
              Tloat_Error_Nullptr);

    std::array<std::int64_t, 4> dims{};
    EXPECT_EQ(t_abi_tensor_shape_get_data(nullptr, dims.data(), 4),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_shape_get_data(shape, nullptr, 4),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_shape_get_data(shape, dims.data(), 0),
              Tloat_Error_InputInvalid);

    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
}

TEST(TensorShapeAbiTest, GetDataWithTooSmallBufferReturnsOutOfBound) {
    constexpr std::array<std::int64_t,3> data = {2, 3, 4};
    Tloat_TensorShape* shape = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&shape, 3, data.data()),
              Tloat_Success);

    std::array<std::int64_t, 2> small{};
    EXPECT_EQ(t_abi_tensor_shape_get_data(shape, small.data(),
                  static_cast<int>(small.size())),
              Tloat_Error_OutOfBound);
    EXPECT_NE(std::string(t_abi_get_message()).find("too small"),
              std::string::npos);

    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
}

TEST(TensorShapeAbiTest, SetDimRejectsInvalidInputs) {
    Tloat_TensorShape* shape = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create(&shape, 2), Tloat_Success);

    EXPECT_EQ(t_abi_tensor_shape_set_dim(nullptr, 0, 1),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_shape_set_dim(shape, -1, 1),
              Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_tensor_shape_set_dim(shape, 2, 1),
              Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_tensor_shape_set_dim(shape, 0, -1),
              Tloat_Error_InputInvalid);

    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
}

TEST(TensorShapeAbiTest, CompareShapes) {
    constexpr std::array<std::int64_t,3> data = {2, 3, 4};
    constexpr std::array<std::int64_t,3> same = {2, 3, 4};
    constexpr std::array<std::int64_t,3> different = {2, 3, 5};
    constexpr std::array<std::int64_t,2> shorter = {2, 3};

    Tloat_TensorShape* lhs = nullptr;
    Tloat_TensorShape* rhs_same = nullptr;
    Tloat_TensorShape* rhs_different = nullptr;
    Tloat_TensorShape* rhs_shorter = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&lhs, 3, data.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&rhs_same, 3, same.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(
                  &rhs_different, 3, different.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(
                  &rhs_shorter, 2, shorter.data()),
              Tloat_Success);

    std::int32_t equal = -1;
    ASSERT_EQ(t_abi_tensor_shape_compare(lhs, rhs_same, &equal), Tloat_Success);
    EXPECT_EQ(equal, 1);

    ASSERT_EQ(t_abi_tensor_shape_compare(lhs, rhs_different, &equal),
              Tloat_Success);
    EXPECT_EQ(equal, 0);

    ASSERT_EQ(t_abi_tensor_shape_compare(lhs, rhs_shorter, &equal),
              Tloat_Success);
    EXPECT_EQ(equal, 0);

    ASSERT_EQ(t_abi_tensor_shape_compare(lhs, lhs, &equal), Tloat_Success);
    EXPECT_EQ(equal, 1);

    EXPECT_EQ(t_abi_tensor_shape_compare(lhs, rhs_same, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_shape_compare(lhs, nullptr, &equal),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_shape_compare(nullptr, lhs, &equal),
              Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_tensor_shape_destroy(lhs), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(rhs_same), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(rhs_different), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(rhs_shorter), Tloat_Success);
}

TEST(TensorShapeAbiTest, BroadcastTwoShapesIntoDestination) {
    constexpr std::array<std::int64_t,3> src1_data = {2, 1, 4};
    constexpr std::array<std::int64_t,2> src2_data = {3, 1};
    Tloat_TensorShape* src1 = nullptr;
    Tloat_TensorShape* src2 = nullptr;
    Tloat_TensorShape* dest = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&src1, 3, src1_data.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&src2, 2, src2_data.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_create(&dest, 0), Tloat_Success);

    ASSERT_EQ(t_abi_tensor_shape_broadcast(src1, src2, dest), Tloat_Success);
    EXPECT_EQ(read_dims(dest), (std::array<std::int64_t, 8>{2, 3, 4}));

    std::int64_t ndim = -1;
    ASSERT_EQ(t_abi_tensor_shape_get_ndim(dest, &ndim), Tloat_Success);
    EXPECT_EQ(ndim, 3);

    EXPECT_EQ(t_abi_tensor_shape_destroy(src1), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(src2), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(dest), Tloat_Success);
}

TEST(TensorShapeAbiTest, BroadcastEqualShapesKeepsDims) {
    constexpr std::array<std::int64_t,2> data = {2, 3};
    Tloat_TensorShape* src1 = nullptr;
    Tloat_TensorShape* src2 = nullptr;
    Tloat_TensorShape* dest = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&src1, 2, data.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&src2, 2, data.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_create(&dest, 1), Tloat_Success);

    ASSERT_EQ(t_abi_tensor_shape_broadcast(src1, src2, dest), Tloat_Success);
    EXPECT_EQ(read_dims(dest), (std::array<std::int64_t, 8>{2, 3}));

    EXPECT_EQ(t_abi_tensor_shape_destroy(src1), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(src2), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(dest), Tloat_Success);
}

TEST(TensorShapeAbiTest, BroadcastIncompatibleShapesReturnsMismatch) {
    constexpr std::array<std::int64_t,2> src1_data = {2, 3};
    constexpr std::array<std::int64_t,2> src2_data = {2, 4};
    Tloat_TensorShape* src1 = nullptr;
    Tloat_TensorShape* src2 = nullptr;
    Tloat_TensorShape* dest = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&src1, 2, src1_data.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_create_from_data(&src2, 2, src2_data.data()),
              Tloat_Success);
    ASSERT_EQ(t_abi_tensor_shape_create(&dest, 1), Tloat_Success);

    EXPECT_EQ(t_abi_tensor_shape_broadcast(src1, src2, dest),
              Tloat_Error_TensorShapeMismatch);
    // The destination is left untouched on failure.
    EXPECT_EQ(read_dims(dest), (std::array<std::int64_t, 8>{}));

    EXPECT_EQ(t_abi_tensor_shape_destroy(src1), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(src2), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_shape_destroy(dest), Tloat_Success);
}

TEST(TensorShapeAbiTest, BroadcastRejectsNullInputs) {
    Tloat_TensorShape* shape = nullptr;
    ASSERT_EQ(t_abi_tensor_shape_create(&shape, 1), Tloat_Success);

    EXPECT_EQ(t_abi_tensor_shape_broadcast(nullptr, shape, shape),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_shape_broadcast(shape, nullptr, shape),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_tensor_shape_broadcast(shape, shape, nullptr),
              Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_tensor_shape_destroy(shape), Tloat_Success);
}
// Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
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

#include <gtest/gtest.h>

#include <array>
#include <vector>

#include "tloat/core/operator_abi.h"
#include "tloat/cpp/spec.h"
#include "tloat/cpp/tensor.h"

namespace {

Tloat_OperatorId op_id_of(std::string_view name) {
    Tloat_OperatorId id = -1;
    EXPECT_EQ(t_abi_operator_lookup(std::string(name).c_str(), &id),
              Tloat_Success);
    return id;
}

} // namespace

TEST(TensorOpsTest, FromHostCreatesLeafNodeWithCopiedValues) {
    constexpr std::array data = {1.f, 2.f, 3.f, 4.f};
    auto x = tloat::Tensor<float>::from_host({2, 2}, data);

    EXPECT_FALSE(x.compute_node().empty());
    EXPECT_EQ(x.compute_node().op_id(), -1);
    EXPECT_EQ(x.ndim(), 2);
    EXPECT_EQ(x.dim(0), 2);
    EXPECT_EQ(x.dim(1), 2);
    EXPECT_EQ(x.numel(), 4);

    const auto values = x.data();
    ASSERT_EQ(values.size(), 4u);
    for (std::size_t i = 0; i < data.size(); ++i) {
        EXPECT_FLOAT_EQ(values[i], data[i]);
    }
    EXPECT_TRUE(x.shares_storage(x));
}

TEST(TensorOpsTest, ArithmeticAndReductionMethodsBuildRegisteredGraphNodes) {
    constexpr std::array data = {1.f, 2.f, 3.f, 4.f};
    auto x = tloat::Tensor<float>::from_host({2, 2}, data);
    auto y = tloat::Tensor<float>::from_host({2, 2}, data);

    const auto sum = x.add(y);
    EXPECT_EQ(sum.compute_node().op_id(), op_id_of(tloat::spec::op::Add));
    EXPECT_EQ(sum.compute_node().num_inputs(), 2);
    EXPECT_EQ(sum.compute_node().input(0).get_abi_handler_ptr(),
              x.compute_node().get_abi_handler_ptr());

    const auto expr = (x + y) * (x - y) / (x + y);
    EXPECT_EQ(expr.compute_node().op_id(), op_id_of(tloat::spec::op::Div));
    EXPECT_EQ(expr.compute_node().num_inputs(), 2);
    EXPECT_EQ(expr.compute_node().input(0).op_id(),
              op_id_of(tloat::spec::op::Mul));

    const auto neg = -x;
    EXPECT_EQ(neg.compute_node().op_id(), op_id_of(tloat::spec::op::Neg));
    EXPECT_EQ(neg.compute_node().num_inputs(), 1);

    EXPECT_EQ(x.matmul(y).compute_node().op_id(),
              op_id_of(tloat::spec::op::Matmul));
    EXPECT_EQ(x.relu().compute_node().op_id(),
              op_id_of(tloat::spec::op::Relu));
    EXPECT_EQ(x.sigmoid().compute_node().op_id(),
              op_id_of(tloat::spec::op::Sigmoid));
    EXPECT_EQ(x.sum().compute_node().op_id(), op_id_of(tloat::spec::op::Sum));
    EXPECT_EQ(x.mean().compute_node().op_id(),
              op_id_of(tloat::spec::op::Mean));
    EXPECT_EQ(x.max().compute_node().op_id(), op_id_of(tloat::spec::op::Max));
    EXPECT_EQ(x.min().compute_node().op_id(), op_id_of(tloat::spec::op::Min));
    EXPECT_EQ(x.prod().compute_node().op_id(),
              op_id_of(tloat::spec::op::Prod));
}

TEST(TensorOpsTest, InplaceMethodsAndCompoundAssignmentUseInplaceOperators) {
    constexpr std::array data = {1.f, 2.f};
    auto x = tloat::Tensor<float>::from_host({2}, data);
    auto y = tloat::Tensor<float>::from_host({2}, data);

    EXPECT_EQ(x.add_inplace(y).compute_node().op_id(),
              op_id_of(tloat::spec::op::AddInplace));
    EXPECT_EQ(x.sub_inplace(y).compute_node().op_id(),
              op_id_of(tloat::spec::op::SubInplace));
    EXPECT_EQ(x.mul_inplace(y).compute_node().op_id(),
              op_id_of(tloat::spec::op::MulInplace));
    EXPECT_EQ(x.div_inplace(y).compute_node().op_id(),
              op_id_of(tloat::spec::op::DivInplace));

    x += y;
    EXPECT_EQ(x.compute_node().op_id(), op_id_of(tloat::spec::op::AddInplace));
    x *= y;
    EXPECT_EQ(x.compute_node().op_id(), op_id_of(tloat::spec::op::MulInplace));
    x -= y;
    EXPECT_EQ(x.compute_node().op_id(), op_id_of(tloat::spec::op::SubInplace));
    x /= y;
    EXPECT_EQ(x.compute_node().op_id(), op_id_of(tloat::spec::op::DivInplace));
}

TEST(TensorOpsTest, InvalidInputsThrowErrors) {
    constexpr std::array data = {1.f, 2.f};
    auto x = tloat::Tensor<float>::from_host({2}, data);
    const tloat::Tensor<float> empty;

    EXPECT_THROW((void)x.add(empty), tloat::Error);
    EXPECT_THROW(tloat::Tensor<float>::op("NoSuchOperator", {&x}),
                 tloat::Error);
    EXPECT_THROW(tloat::Tensor<float>::from_host({-1}, data), tloat::Error);
    EXPECT_THROW(tloat::Tensor<float>::from_host({3}, data), tloat::Error);
}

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

#include <gtest/gtest.h>

#include <cstdint>
#include <string>
#include <vector>

#include "tloat/core/abi_spec.h"
#include "tloat/core/compute_graph_abi.h"
#include "tloat/core/constants.h"
#include "tloat/core/tensor_abi.h"
#include "internal/include/tensor_impl.h"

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

Tloat_OperatorId op_id(const char* name) {
    Tloat_OperatorId id = -1;
    EXPECT_EQ(t_abi_operator_lookup(name, &id), Tloat_Success);
    return id;
}

Tloat_Tensor* make_scalar(const float value) {
    Tloat_Device* device = nullptr;
    EXPECT_EQ(t_abi_device_create(&device, 0, 0), Tloat_Success);
    Tloat_Storage* storage = nullptr;
    EXPECT_EQ(t_abi_storage_create(&storage, sizeof(float), 64, device),
              Tloat_Success);
    EXPECT_EQ(t_abi_device_destroy(device), Tloat_Success);
    EXPECT_EQ(t_abi_storage_copy_from_host(storage, &value, sizeof(float)),
              Tloat_Success);

    Tloat_Tensor* tensor = nullptr;
    EXPECT_EQ(t_abi_tensor_create(&tensor, storage, nullptr, nullptr,
                  float32_id(), 0),
              Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
    return tensor;
}

Tloat_ComputeNode* add_tensor_node_from_tensor(const Tloat_Tensor* tensor) {
    Tloat_ComputeNode* node = nullptr;
    EXPECT_EQ(t_abi_graph_add_tensor_node(tensor, &node), Tloat_Success);
    return node;
}

Tloat_ComputeNode* add_tensor_node(const float value) {
    const Tloat_Tensor* tensor = make_scalar(value);
    Tloat_ComputeNode* node = nullptr;
    EXPECT_EQ(t_abi_graph_add_tensor_node(tensor, &node), Tloat_Success);
    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    return node;
}

float scalar_value_of(Tloat_ComputeNode* node) {
    Tloat_Tensor* tensor = nullptr;
    EXPECT_EQ(t_abi_graph_get_node_tensor(node, &tensor), Tloat_Success);
    EXPECT_NE(tensor, nullptr);
    void* data = nullptr;
    EXPECT_EQ(t_abi_tensor_get_data(tensor, &data), Tloat_Success);
    return *static_cast<const float*>(data);
}

Tloat_ComputeNode* add_op_node(Tloat_OperatorId op,
                               const Tloat_ComputeNode** inputs,
                               int n_inputs) {
    Tloat_ComputeNode* node = nullptr;
    EXPECT_EQ(t_abi_graph_add_node(op, inputs, n_inputs, &node),
              Tloat_Success);
    return node;
}

} // namespace

TEST(ComputeGraphAbiTest, NullAndInvalidArguments) {
    EXPECT_EQ(t_abi_graph_add_tensor_node(nullptr, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_graph_add_node(1, nullptr, 0, nullptr),
              Tloat_Error_Nullptr);

    Tloat_ComputeNode* leaf = add_tensor_node(1.0f);
    ASSERT_NE(leaf, nullptr);
    EXPECT_EQ(t_abi_graph_add_tensor_node(nullptr, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_graph_add_node(1, nullptr, 1, nullptr),
              Tloat_Error_Nullptr);

    const Tloat_ComputeNode* inputs[] = {leaf};
    Tloat_ComputeNode* out = nullptr;
    EXPECT_EQ(t_abi_graph_add_node(1, inputs, 0, &out),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_graph_add_node(1, inputs, -1, &out),
              Tloat_Error_InputInvalid);

    EXPECT_EQ(t_abi_graph_add_node(1, nullptr, 1, &out),
              Tloat_Error_Nullptr);
    const Tloat_ComputeNode* null_inputs[] = {nullptr};
    EXPECT_EQ(t_abi_graph_add_node(1, null_inputs, 1, &out),
              Tloat_Error_InputInvalid);

    EXPECT_EQ(t_abi_graph_destroy_node(leaf), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(nullptr), Tloat_Success);
}

TEST(ComputeGraphAbiTest, BuildExpressionDag) {
    // t1 + t2 * t3 - 10 / t4
    auto* t1 = add_tensor_node(1.0f);
    auto* t2 = add_tensor_node(2.0f);
    auto* t3 = add_tensor_node(3.0f);
    auto* t4 = add_tensor_node(4.0f);
    auto* ten = add_tensor_node(10.0f); // scalar promoted to a tensor node

    const Tloat_ComputeNode* mul_in[] = {t2, t3};
    auto* n1 = add_op_node(op_id("Mul"), mul_in, 2);

    const Tloat_ComputeNode* div_in[] = {ten, t4};
    auto* n2 = add_op_node(op_id("Div"), div_in, 2);

    const Tloat_ComputeNode* add_in[] = {t1, n1};
    auto* n3 = add_op_node(op_id("Add"), add_in, 2);

    const Tloat_ComputeNode* sub_in[] = {n3, n2};
    auto* sink = add_op_node(op_id("Sub"), sub_in, 2);

    Tloat_OperatorId queried = -1;
    ASSERT_EQ(t_abi_graph_get_node_op(sink, &queried), Tloat_Success);
    EXPECT_EQ(queried, op_id("Sub"));

    int n_inputs = -1;
    ASSERT_EQ(t_abi_graph_get_node_num_inputs(sink, &n_inputs), Tloat_Success);
    EXPECT_EQ(n_inputs, 2);

    const Tloat_ComputeNode* first = nullptr;
    ASSERT_EQ(t_abi_graph_get_node_input(sink, 0, &first), Tloat_Success);
    EXPECT_EQ(first, n3);

    const Tloat_ComputeNode* second = nullptr;
    ASSERT_EQ(t_abi_graph_get_node_input(sink, 1, &second), Tloat_Success);
    EXPECT_EQ(second, n2);

    EXPECT_EQ(t_abi_graph_get_node_input(sink, 2, &second),
              Tloat_Error_OutOfBound);

    // Caller owns input handles and releases them after the dependent nodes.
    EXPECT_EQ(t_abi_graph_destroy_node(sink), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(n3), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(n2), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(n1), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(t1), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(t2), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(t3), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(t4), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(ten), Tloat_Success);
}

TEST(ComputeGraphAbiTest, LeafNodeKeepsTensorStorageAlive) {
    const Tloat_Tensor* tensor = make_scalar(3.0f);
    const auto old_block = tensor->storage.block;
    Tloat_ComputeNode* node = nullptr;
    ASSERT_EQ(t_abi_graph_add_tensor_node(tensor, &node), Tloat_Success);
    // Storage outlives the caller's tensor handle via the leaf node.
    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);

    Tloat_OperatorId queried = -1;
    ASSERT_EQ(t_abi_graph_get_node_op(node, &queried), Tloat_Success);
    EXPECT_EQ(queried, -1); // leaf node has no operator

    int n_inputs = -1;
    ASSERT_EQ(t_abi_graph_get_node_num_inputs(node, &n_inputs), Tloat_Success);
    EXPECT_EQ(n_inputs, 0);

    // Unpack the tensor back out of the node and read its data.
    EXPECT_FLOAT_EQ(scalar_value_of(node), 3.0f);

    Tloat_Tensor* out = nullptr;
    EXPECT_EQ(t_abi_graph_get_node_tensor(node, &out), Tloat_Success);
    EXPECT_EQ(old_block, out->storage.block);
    EXPECT_EQ(t_abi_graph_get_node_tensor(nullptr, &out), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_graph_get_node_tensor(node, nullptr), Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_graph_destroy_node(node), Tloat_Success);
}

TEST(ComputeGraphAbiTest, UnpackTensorFromOperatorNodeBeforeEvaluation) {
    auto* a = add_tensor_node(1.0f);
    auto* b = add_tensor_node(2.0f);
    const Tloat_ComputeNode* inputs[] = {a, b};
    auto* sum = add_op_node(op_id("Add"), inputs, 2);

    Tloat_Tensor* out = nullptr;
    EXPECT_EQ(t_abi_graph_get_node_tensor(sum, &out),
              Tloat_Error_Unevaluated);
    EXPECT_NE(std::string(t_abi_get_message()).find("not been evaluated"),
              std::string::npos);

    EXPECT_EQ(t_abi_graph_destroy_node(sum), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(b), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(a), Tloat_Success);
}

TEST(ComputeGraphAbiTest, SinkOwnsInputLinksAndRepeatedInputs) {
    // Caller-created tensor handle's storage is shared with the leaf node.
    Tloat_Tensor* tensor = make_scalar(11.0f);
    const auto old_block = tensor->storage.block;
    EXPECT_EQ(old_block->ref_count.load(), 1);
    auto* a = add_tensor_node_from_tensor(tensor);
    EXPECT_EQ(old_block->ref_count.load(), 2);
    EXPECT_EQ(t_abi_tensor_destroy(tensor), Tloat_Success);
    EXPECT_EQ(old_block->ref_count.load(), 1);

    auto* b = add_tensor_node(13.0f);
    const Tloat_ComputeNode* x_inputs[] = {a, b};
    auto* x = add_op_node(op_id("Mul"), x_inputs, 2);

    // Caller destroys all handles except the sink's path; the core-owned
    // input links must keep the whole reachable subgraph alive.
    EXPECT_EQ(t_abi_graph_destroy_node(a), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(b), Tloat_Success);
    const Tloat_ComputeNode* repeated[] = {x, x};
    auto* y = add_op_node(op_id("Mul"), repeated, 2);
    EXPECT_EQ(t_abi_graph_destroy_node(x), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(y), Tloat_Success);

    // Verify from a surviving sink, after dropping all caller-side handles to
    // its inputs (including a repeated input).
    auto* t1 = add_tensor_node(2.0f);
    auto* t2 = add_tensor_node(3.0f);
    const Tloat_ComputeNode* mul_in[] = {t1, t2};
    auto* inner = add_op_node(op_id("Mul"), mul_in, 2);
    const Tloat_ComputeNode* square[] = {inner, inner};
    auto* sink = add_op_node(op_id("Mul"), square, 2);

    EXPECT_EQ(t_abi_graph_destroy_node(t1), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(t2), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(inner), Tloat_Success);

    Tloat_OperatorId queried = -1;
    ASSERT_EQ(t_abi_graph_get_node_op(sink, &queried), Tloat_Success);
    EXPECT_EQ(queried, op_id("Mul"));

    int count = -1;
    ASSERT_EQ(t_abi_graph_get_node_num_inputs(sink, &count), Tloat_Success);
    EXPECT_EQ(count, 2);
    const Tloat_ComputeNode* in0 = nullptr;
    const Tloat_ComputeNode* in1 = nullptr;
    ASSERT_EQ(t_abi_graph_get_node_input(sink, 0, &in0), Tloat_Success);
    ASSERT_EQ(t_abi_graph_get_node_input(sink, 1, &in1), Tloat_Success);
    EXPECT_EQ(in0, in1); // repeated links resolve to the same handle
    EXPECT_EQ(t_abi_graph_destroy_node(in1), Tloat_Success);

    // Walk into the retained inner node after its caller handle was destroyed.
    ASSERT_EQ(t_abi_graph_get_node_op(in0, &queried), Tloat_Success);
    EXPECT_EQ(queried, op_id("Mul"));
    int inner_count = -1;
    ASSERT_EQ(t_abi_graph_get_node_num_inputs(in0, &inner_count),
              Tloat_Success);
    EXPECT_EQ(inner_count, 2);
    const Tloat_ComputeNode* leaf0 = nullptr;
    const Tloat_ComputeNode* leaf1 = nullptr;
    ASSERT_EQ(t_abi_graph_get_node_input(in0, 0, &leaf0), Tloat_Success);
    ASSERT_EQ(t_abi_graph_get_node_input(in0, 1, &leaf1), Tloat_Success);
    EXPECT_FLOAT_EQ(scalar_value_of(const_cast<Tloat_ComputeNode*>(leaf0)), 2.0f);
    EXPECT_FLOAT_EQ(scalar_value_of(const_cast<Tloat_ComputeNode*>(leaf1)), 3.0f);

    EXPECT_EQ(t_abi_graph_destroy_node(leaf0), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(leaf1), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(in0), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(sink), Tloat_Success);
}

TEST(ComputeGraphAbiTest, SetNodeInputsUpdatesCoreOwnedLinks) {
    auto* a = add_tensor_node(5.0f);
    auto* b = add_tensor_node(6.0f);
    const Tloat_ComputeNode* first[] = {a};
    const auto* node = add_op_node(op_id("Neg"), first, 1);

    const Tloat_ComputeNode* second[] = {b, b};
    ASSERT_EQ(t_abi_graph_set_node_inputs(node, second, 2), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(a), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(b), Tloat_Success);

    int count = -1;
    ASSERT_EQ(t_abi_graph_get_node_num_inputs(node, &count), Tloat_Success);
    EXPECT_EQ(count, 2);
    const Tloat_ComputeNode* in0 = nullptr;
    const Tloat_ComputeNode* in1 = nullptr;
    ASSERT_EQ(t_abi_graph_get_node_input(node, 0, &in0), Tloat_Success);
    ASSERT_EQ(t_abi_graph_get_node_input(node, 1, &in1), Tloat_Success);
    EXPECT_EQ(in0, in1);
    EXPECT_FLOAT_EQ(scalar_value_of(const_cast<Tloat_ComputeNode*>(in0)), 6.0f);

    EXPECT_EQ(t_abi_graph_destroy_node(in1), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(in0), Tloat_Success);
    EXPECT_EQ(t_abi_graph_destroy_node(node), Tloat_Success);
}

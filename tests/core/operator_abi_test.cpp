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

#include <algorithm>
#include <array>
#include <string>

#include "core/abi_spec.h"
#include "core/constants.h"
#include "core/operator_abi.h"

namespace {

Tloat_OperatorMetadata make_metadata(int is_backward_supported) {
    Tloat_OperatorMetadata metadata{};
    metadata.version = 1;
    metadata.is_backward_supported = is_backward_supported;
    std::fill(std::begin(metadata.reserved), std::end(metadata.reserved), 0);
    return metadata;
}

}  // namespace

TEST(OperatorAbiTest, RegisterLookupAndRoundTripMetadata) {
    const std::string name = "t_float_test_operator_register_round_trip";
    const auto metadata = make_metadata(1);

    Tloat_OperatorId id = -1;
    ASSERT_EQ(t_abi_register_operator(name.c_str(), &metadata, &id),
              Tloat_Success);
    EXPECT_GE(id, 0);

    Tloat_OperatorId looked_up_id = -1;
    ASSERT_EQ(t_abi_lookup_operator(name.c_str(), &looked_up_id),
              Tloat_Success);
    EXPECT_EQ(looked_up_id, id);

    std::array<char, 128> out_name{};
    ASSERT_EQ(t_abi_get_operator_name(id, out_name.data(),
                                     static_cast<int>(out_name.size())),
              Tloat_Success);
    EXPECT_STREQ(out_name.data(), name.c_str());

    Tloat_OperatorMetadata out_metadata{};
    ASSERT_EQ(t_abi_get_operator_metadata(id, &out_metadata), Tloat_Success);
    EXPECT_EQ(out_metadata.version, metadata.version);
    EXPECT_EQ(out_metadata.is_backward_supported,
              metadata.is_backward_supported);
}

TEST(OperatorAbiTest, RegisteringTheSameNameReturnsTheSameId) {
    const std::string name = "t_float_test_operator_duplicate_name";
    const auto first_metadata = make_metadata(0);
    const auto second_metadata = make_metadata(1);

    Tloat_OperatorId first_id = -1;
    ASSERT_EQ(t_abi_register_operator(name.c_str(), &first_metadata, &first_id),
              Tloat_Success);

    Tloat_OperatorId second_id = -1;
    ASSERT_EQ(
        t_abi_register_operator(name.c_str(), &second_metadata, &second_id),
        Tloat_Success);
    EXPECT_EQ(second_id, first_id);

    Tloat_OperatorMetadata out_metadata{};
    ASSERT_EQ(t_abi_get_operator_metadata(first_id, &out_metadata),
              Tloat_Success);
    EXPECT_EQ(out_metadata.version, first_metadata.version);
    EXPECT_EQ(out_metadata.is_backward_supported,
              first_metadata.is_backward_supported);
}

TEST(OperatorAbiTest, RegisterRejectsNullInputs) {
    const std::string name = "t_float_test_operator_null_inputs";
    const auto metadata = make_metadata(0);
    Tloat_OperatorId id = 12345;

    EXPECT_EQ(t_abi_register_operator(nullptr, &metadata, &id),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_register_operator(name.c_str(), nullptr, &id),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_register_operator(name.c_str(), &metadata, nullptr),
              Tloat_Error_Nullptr);
}

TEST(OperatorAbiTest, LookupRejectsNullInputs) {
    Tloat_OperatorId id = 12345;
    EXPECT_EQ(t_abi_lookup_operator(nullptr, &id), Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_lookup_operator("anything", nullptr), Tloat_Error_Nullptr);
}

TEST(OperatorAbiTest, LookupUnknownNameReturnsNotFound) {
    Tloat_OperatorId id = 12345;
    EXPECT_EQ(t_abi_lookup_operator("t_float_test_operator_missing", &id),
              Tloat_Error_NotFound);
    EXPECT_NE(std::string(get_message()).find("t_float_test_operator_missing"),
              std::string::npos);
}

TEST(OperatorAbiTest, GetNameRejectsNullOutputAndInvalidLength) {
    const std::string name = "t_float_test_operator_name_invalid_args";
    const auto metadata = make_metadata(0);
    Tloat_OperatorId id = -1;
    ASSERT_EQ(t_abi_register_operator(name.c_str(), &metadata, &id),
              Tloat_Success);

    EXPECT_EQ(t_abi_get_operator_name(id, nullptr, 128), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_get_operator_name(id, nullptr, 0), Tloat_Error_Nullptr);

    std::array<char, 128> out_name{};
    EXPECT_EQ(t_abi_get_operator_name(id, out_name.data(), 0),
              Tloat_Error_InputInvalid);
}

TEST(OperatorAbiTest, GetNameWithTooSmallBufferReturnsOutOfBound) {
    const std::string name = "t_float_test_operator_small_buffer";
    const auto metadata = make_metadata(0);

    Tloat_OperatorId id = -1;
    ASSERT_EQ(t_abi_register_operator(name.c_str(), &metadata, &id),
              Tloat_Success);

    std::array<char, 2> out_name{};
    EXPECT_EQ(t_abi_get_operator_name(id, out_name.data(),
                                      static_cast<int>(out_name.size())),
              Tloat_Error_OutOfBound);
    EXPECT_NE(std::string(get_message()).find("too small"), std::string::npos);
}

TEST(OperatorAbiTest, GetMetadataRejectsNullOutput) {
    EXPECT_EQ(t_abi_get_operator_metadata(-1, nullptr), Tloat_Error_Nullptr);
}

TEST(OperatorAbiTest, GetMetadataForUnknownIdReturnsNotFound) {
    Tloat_OperatorMetadata metadata{};
    EXPECT_EQ(t_abi_get_operator_metadata(-1, &metadata),
              Tloat_Error_NotFound);
    EXPECT_NE(std::string(get_message()).find("metadata"), std::string::npos);
}

// operator_registration.cpp queues the builtin operators at static
// initialization time; check they are visible at runtime.
TEST(OperatorStaticRegistrationTest, BuiltinOperatorsAreLookupable) {
    const std::string add_name(tloat::core::constants::OperatorName_Add);
    const std::string sub_name(tloat::core::constants::OperatorName_Sub);

    Tloat_OperatorId add_id = -1;
    ASSERT_EQ(t_abi_lookup_operator(add_name.c_str(), &add_id), Tloat_Success);

    Tloat_OperatorId sub_id = -1;
    ASSERT_EQ(t_abi_lookup_operator(sub_name.c_str(), &sub_id), Tloat_Success);

    EXPECT_NE(add_id, sub_id);

    std::array<char, 128> out_name{};
    ASSERT_EQ(t_abi_get_operator_name(add_id, out_name.data(),
                                      static_cast<int>(out_name.size())),
              Tloat_Success);
    EXPECT_STREQ(out_name.data(), add_name.c_str());

    Tloat_OperatorMetadata metadata{};
    ASSERT_EQ(t_abi_get_operator_metadata(add_id, &metadata), Tloat_Success);
    EXPECT_EQ(metadata.version, tloat::core::constants::version);
    EXPECT_EQ(metadata.is_backward_supported, 1);
}

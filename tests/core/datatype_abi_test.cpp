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
#include "core/datatype_abi.h"

namespace {

Tloat_DataTypeMetadata make_metadata(const int bytes,
                                     const int is_floating,
                                     const int is_complex,
                                     const int rank) {
    Tloat_DataTypeMetadata metadata{};
    metadata.version = 1;
    metadata.bytes = bytes;
    metadata.is_floating = is_floating;
    metadata.is_complex = is_complex;
    metadata.rank = rank;
    std::ranges::fill(metadata.reserved, 0);
    return metadata;
}

} // namespace

TEST(DataTypeAbiTest, RegisterLookupAndRoundTripMetadata) {
    const std::string name = "t_float_test_datatype_register_round_trip";
    const auto metadata = make_metadata(4, 1, 0, 10000);

    Tloat_DataTypeId id = 0;
    ASSERT_EQ(t_abi_register_datatype(name.c_str(), metadata, &id),
              Tloat_Success);

    Tloat_DataTypeId looked_up_id = 0;
    ASSERT_EQ(t_abi_lookup_datatype(name.c_str(), &looked_up_id),
              Tloat_Success);
    EXPECT_EQ(looked_up_id, id);

    std::array<char, 128> out_name{};
    ASSERT_EQ(t_abi_get_datatype_name(id, out_name.data(),
                  out_name.size()),
              Tloat_Success);
    EXPECT_STREQ(out_name.data(), name.c_str());

    int bytes = 0;
    ASSERT_EQ(t_abi_get_datatype_bytes(id, &bytes), Tloat_Success);
    EXPECT_EQ(bytes, metadata.bytes);

    Tloat_DataTypeMetadata out_metadata{};
    ASSERT_EQ(t_abi_get_datatype_metadata(id, &out_metadata), Tloat_Success);
    EXPECT_EQ(out_metadata.version, metadata.version);
    EXPECT_EQ(out_metadata.bytes, metadata.bytes);
    EXPECT_EQ(out_metadata.is_floating, metadata.is_floating);
    EXPECT_EQ(out_metadata.is_complex, metadata.is_complex);
    EXPECT_EQ(out_metadata.rank, metadata.rank);

    Tloat_DataTypeRank rank = 0;
    ASSERT_EQ(t_abi_get_promotion_rank(id, &rank), Tloat_Success);
    EXPECT_EQ(rank, metadata.rank);
}

TEST(DataTypeAbiTest, RegisteringTheSameNameReturnsTheSameId) {
    const std::string name = "t_float_test_datatype_duplicate_name";
    const auto first_metadata = make_metadata(2, 1, 0, 8000);
    const auto second_metadata = make_metadata(8, 0, 0, 4000);

    Tloat_DataTypeId first_id = 0;
    ASSERT_EQ(t_abi_register_datatype(name.c_str(), first_metadata, &first_id),
              Tloat_Success);

    Tloat_DataTypeId second_id = 0;
    ASSERT_EQ(
        t_abi_register_datatype(name.c_str(), second_metadata, &second_id),
        Tloat_Success);
    EXPECT_EQ(second_id, first_id);

    int bytes = 0;
    ASSERT_EQ(t_abi_get_datatype_bytes(first_id, &bytes), Tloat_Success);
    EXPECT_EQ(bytes, first_metadata.bytes);
}

TEST(DataTypeAbiTest, RegisterRejectsNullInputs) {
    const std::string name = "t_float_test_datatype_null_inputs";
    const auto metadata = make_metadata(4, 0, 0, 4000);
    Tloat_DataTypeId id = 12345;

    EXPECT_EQ(t_abi_register_datatype(nullptr, metadata, &id),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_register_datatype(name.c_str(), metadata, nullptr),
              Tloat_Error_Nullptr);
}

TEST(DataTypeAbiTest, LookupRejectsNullInputs) {
    Tloat_DataTypeId id = 12345;
    EXPECT_EQ(t_abi_lookup_datatype(nullptr, &id), Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_lookup_datatype("anything", nullptr), Tloat_Error_Nullptr);
}

TEST(DataTypeAbiTest, LookupUnknownNameReturnsNotFound) {
    Tloat_DataTypeId id = 12345;
    EXPECT_EQ(t_abi_lookup_datatype("t_float_test_datatype_missing", &id),
              Tloat_Error_NotFound);
    EXPECT_NE(std::string(get_message()).find("t_float_test_datatype_missing"),
              std::string::npos);
}

TEST(DataTypeAbiTest, GetNameRejectsNullOutputAndInvalidLength) {
    const std::string name = "t_float_test_datatype_name_invalid_args";
    const auto metadata = make_metadata(4, 0, 0, 4000);
    Tloat_DataTypeId id = 0;
    ASSERT_EQ(t_abi_register_datatype(name.c_str(), metadata, &id),
              Tloat_Success);

    EXPECT_EQ(t_abi_get_datatype_name(id, nullptr, 128), Tloat_Error_Nullptr);

    std::array<char, 128> out_name{};
    EXPECT_EQ(t_abi_get_datatype_name(id, out_name.data(), 0),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_get_datatype_name(id, out_name.data(), -1),
              Tloat_Error_InputInvalid);
}

TEST(DataTypeAbiTest, GetNameWithTooSmallBufferReturnsOutOfBound) {
    const std::string name = "t_float_test_datatype_small_buffer";
    const auto metadata = make_metadata(4, 0, 0, 4000);

    Tloat_DataTypeId id = 0;
    ASSERT_EQ(t_abi_register_datatype(name.c_str(), metadata, &id),
              Tloat_Success);

    std::array<char, 2> out_name{};
    EXPECT_EQ(t_abi_get_datatype_name(id, out_name.data(),
                  static_cast<int>(out_name.size())),
              Tloat_Error_OutOfBound);
    EXPECT_NE(std::string(get_message()).find("too small"), std::string::npos);
}

TEST(DataTypeAbiTest, GetBytesRejectsNullOutput) {
    EXPECT_EQ(t_abi_get_datatype_bytes(0, nullptr), Tloat_Error_Nullptr);
}

TEST(DataTypeAbiTest, GetMetadataRejectsNullOutput) {
    EXPECT_EQ(t_abi_get_datatype_metadata(0, nullptr), Tloat_Error_Nullptr);
}

TEST(DataTypeAbiTest, GetPromotionRankRejectsNullOutput) {
    EXPECT_EQ(t_abi_get_promotion_rank(0, nullptr), Tloat_Error_Nullptr);
}

TEST(DataTypeAbiTest, UnknownIdReturnsNotFound) {
    // The registry only contains ids it handed out, so a huge id is unknown.
    constexpr Tloat_DataTypeId unknown_id = 0xFFFFFFF0u;

    int bytes = 0;
    EXPECT_EQ(t_abi_get_datatype_bytes(unknown_id, &bytes),
              Tloat_Error_NotFound);

    std::array<char, 128> out_name{};
    EXPECT_EQ(t_abi_get_datatype_name(unknown_id, out_name.data(),
                  out_name.size()),
              Tloat_Error_NotFound);

    Tloat_DataTypeMetadata metadata{};
    EXPECT_EQ(t_abi_get_datatype_metadata(unknown_id, &metadata),
              Tloat_Error_NotFound);

    Tloat_DataTypeRank rank = 0;
    EXPECT_EQ(t_abi_get_promotion_rank(unknown_id, &rank),
              Tloat_Error_NotFound);
}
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
#include <string_view>

#include "core/abi_spec.h"
#include "core/constants.h"
#include "core/datatype_abi.h"
#include "internal/include/datatype_impl.h"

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

// datatype_registration.cpp queues the builtin datatypes at static
// initialization time; check they are visible at runtime.
TEST(DataTypeStaticRegistrationTest, BuiltinDatatypesAreLookupable) {
    struct Expected {
        std::string_view name;
        int bytes;
        int is_floating;
        Tloat_DataTypeRank rank;
    };
    const std::array<Expected, 13> expected = {{
        {tloat::core::constants::DTypeName_Float32, 4, 1,
         tloat::core::Tloat_Rank_Fp32},
        {tloat::core::constants::DTypeName_Float64, 8, 1,
         tloat::core::Tloat_Rank_Fp64},
        {tloat::core::constants::DTypeName_Float16, 2, 1,
         tloat::core::Tloat_Rank_Fp16},
        {tloat::core::constants::DTypeName_BFloat16, 2, 1,
         tloat::core::Tloat_Rank_Bf16},
        {tloat::core::constants::DTypeName_Int8, 1, 0,
         tloat::core::Tloat_Rank_Int8},
        {tloat::core::constants::DTypeName_Int16, 2, 0,
         tloat::core::Tloat_Rank_Int16},
        {tloat::core::constants::DTypeName_Int32, 4, 0,
         tloat::core::Tloat_Rank_Int32},
        {tloat::core::constants::DTypeName_Int64, 8, 0,
         tloat::core::Tloat_Rank_Int64},
        {tloat::core::constants::DTypeName_UInt8, 1, 0,
         tloat::core::Tloat_Rank_Int8},
        {tloat::core::constants::DTypeName_UInt16, 2, 0,
         tloat::core::Tloat_Rank_Int16},
        {tloat::core::constants::DTypeName_UInt32, 4, 0,
         tloat::core::Tloat_Rank_Int32},
        {tloat::core::constants::DTypeName_UInt64, 8, 0,
         tloat::core::Tloat_Rank_Int64},
        {tloat::core::constants::DTypeName_Bool, 1, 0,
         tloat::core::Tloat_Rank_Bool},
    }};

    for (const auto& [name, bytes, is_floating, rank] : expected) {
        const std::string type_name(name);
        Tloat_DataTypeId id = -1;
        ASSERT_EQ(t_abi_lookup_datatype(type_name.c_str(), &id), Tloat_Success)
            << "builtin datatype not registered: " << name;

        int out_bytes = 0;
        ASSERT_EQ(t_abi_get_datatype_bytes(id, &out_bytes), Tloat_Success);
        EXPECT_EQ(out_bytes, bytes) << "bytes mismatch for: " << name;

        Tloat_DataTypeMetadata metadata{};
        ASSERT_EQ(t_abi_get_datatype_metadata(id, &metadata), Tloat_Success);
        EXPECT_EQ(metadata.version, tloat::core::constants::version);
        EXPECT_EQ(metadata.bytes, bytes) << "metadata bytes for: " << name;
        EXPECT_EQ(metadata.is_floating, is_floating)
            << "is_floating for: " << name;
        EXPECT_EQ(metadata.is_complex, 0) << "is_complex for: " << name;

        Tloat_DataTypeRank out_rank = 0;
        ASSERT_EQ(t_abi_get_promotion_rank(id, &out_rank), Tloat_Success);
        EXPECT_EQ(out_rank, rank) << "rank for: " << name;

        std::array<char, 32> out_name{};
        ASSERT_EQ(t_abi_get_datatype_name(id, out_name.data(),
                                          static_cast<int>(out_name.size())),
                  Tloat_Success);
        EXPECT_STREQ(out_name.data(), type_name.c_str());
    }
}

TEST(DataTypeStaticRegistrationTest, BuiltinDatatypeIdsAreUnique) {
    std::array<Tloat_DataTypeId, 13> ids{};
    const std::array<std::string_view, 13> names = {
        tloat::core::constants::DTypeName_Float32,
        tloat::core::constants::DTypeName_Float64,
        tloat::core::constants::DTypeName_Float16,
        tloat::core::constants::DTypeName_BFloat16,
        tloat::core::constants::DTypeName_Int8,
        tloat::core::constants::DTypeName_Int16,
        tloat::core::constants::DTypeName_Int32,
        tloat::core::constants::DTypeName_Int64,
        tloat::core::constants::DTypeName_UInt8,
        tloat::core::constants::DTypeName_UInt16,
        tloat::core::constants::DTypeName_UInt32,
        tloat::core::constants::DTypeName_UInt64,
        tloat::core::constants::DTypeName_Bool,
    };

    for (std::size_t i = 0; i < names.size(); ++i) {
        ASSERT_EQ(t_abi_lookup_datatype(std::string(names[i]).c_str(), &ids[i]),
                  Tloat_Success);
    }
    for (std::size_t i = 0; i < ids.size(); ++i) {
        for (std::size_t j = i + 1; j < ids.size(); ++j) {
            EXPECT_NE(ids[i], ids[j])
                << names[i] << " and " << names[j] << " share an id";
        }
    }
}

TEST(DataTypeStaticRegistrationTest, FloatingTypesOutrankIntegers) {
    Tloat_DataTypeId int32_id = -1;
    Tloat_DataTypeId float32_id = -1;
    ASSERT_EQ(t_abi_lookup_datatype(
                  std::string(tloat::core::constants::DTypeName_Int32).c_str(),
                  &int32_id),
              Tloat_Success);
    ASSERT_EQ(t_abi_lookup_datatype(
                  std::string(tloat::core::constants::DTypeName_Float32).c_str(),
                  &float32_id),
              Tloat_Success);

    Tloat_DataTypeRank int32_rank = 0;
    Tloat_DataTypeRank float32_rank = 0;
    ASSERT_EQ(t_abi_get_promotion_rank(int32_id, &int32_rank), Tloat_Success);
    ASSERT_EQ(t_abi_get_promotion_rank(float32_id, &float32_rank),
              Tloat_Success);
    EXPECT_LT(int32_rank, float32_rank);
}
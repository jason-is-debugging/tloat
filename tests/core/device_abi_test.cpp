//  Copyright (c) 2026-2026 Contributors of
//  Tloat(https://github.com/jason-is-debugging/Tloat)
//
//  Licensed under the Apache License, Version 2.0 (the "License");
//  you may not use this file except in compliance with the License.
//  You may obtain a copy of the License at
//
//       https://www.apache.org/licenses/LICENSE-2.0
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

#include <algorithm>
#include <array>
#include <gtest/gtest.h>
#include <string>

#include "core/abi_spec.h"
#include "core/device_abi.h"


namespace {

Tloat_DeviceTypeMetadata MakeDeviceTypeMetadata(int version, int type, int id) {
    Tloat_DeviceTypeMetadata metadata{};
    metadata.version = version;
    metadata.type = type;
    metadata.id = id;
    std::fill(std::begin(metadata.reserved), std::end(metadata.reserved), 0);
    return metadata;
}

} // namespace

TEST(DeviceAbiTest, RegisterLookupAndRoundTripDeviceType) {
    const std::string name = "t_float_test_device_register_round_trip";
    const auto metadata = MakeDeviceTypeMetadata(1, 2, 7);

    Tloat_DeviceTypeId id = -1;
    ASSERT_EQ(t_abi_register_device_type(name.c_str(), &metadata, &id),
              Tloat_Success);
    EXPECT_GE(id, 0);

    Tloat_DeviceTypeId looked_up_id = -1;
    ASSERT_EQ(t_abi_lookup_device_type(name.c_str(), &looked_up_id),
              Tloat_Success);
    EXPECT_EQ(looked_up_id, id);

    std::array<char, 128> out_name{};
    ASSERT_EQ(t_abi_get_device_type_name(
                  id, out_name.data(), static_cast<int>(out_name.size())),
              Tloat_Success);
    EXPECT_STREQ(out_name.data(), name.c_str());

    Tloat_DeviceTypeMetadata out_metadata{};
    ASSERT_EQ(t_abi_get_device_type_metadata(id, &out_metadata), Tloat_Success);
    EXPECT_EQ(out_metadata.version, metadata.version);
    EXPECT_EQ(out_metadata.type, metadata.type);
    EXPECT_EQ(out_metadata.id, metadata.id);
    EXPECT_TRUE(std::equal(std::begin(out_metadata.reserved),
                           std::end(out_metadata.reserved),
                           std::begin(metadata.reserved)));
}

TEST(DeviceAbiTest, RegisteringTheSameNameReturnsTheSameId) {
    const std::string name = "t_float_test_device_duplicate_name";
    const auto first_metadata = MakeDeviceTypeMetadata(1, 1, 1);
    const auto updated_metadata = MakeDeviceTypeMetadata(2, 2, 2);

    Tloat_DeviceTypeId first_id = -1;
    ASSERT_EQ(
        t_abi_register_device_type(name.c_str(), &first_metadata, &first_id),
        Tloat_Success);

    Tloat_DeviceTypeId second_id = -1;
    ASSERT_EQ(
        t_abi_register_device_type(name.c_str(), &updated_metadata, &second_id),
        Tloat_Success);
    EXPECT_EQ(second_id, first_id);

    Tloat_DeviceTypeMetadata out_metadata{};
    ASSERT_EQ(t_abi_get_device_type_metadata(first_id, &out_metadata),
              Tloat_Success);
    EXPECT_EQ(out_metadata.version, first_metadata.version);
    EXPECT_EQ(out_metadata.type, first_metadata.type);
    EXPECT_EQ(out_metadata.id, first_metadata.id);
}

TEST(DeviceAbiTest, RegisterDeviceTypeWithNullNameReturnsInputInvalid) {
    const auto metadata = MakeDeviceTypeMetadata(1, 1, 1);
    Tloat_DeviceTypeId id = 12345;

    EXPECT_EQ(t_abi_register_device_type(nullptr, &metadata, &id),
              Tloat_Error_InputInvalid);
}

TEST(DeviceAbiTest, LookupUnknownDeviceTypeReturnsNotFound) {
    Tloat_DeviceTypeId id = 12345;
    EXPECT_EQ(t_abi_lookup_device_type("t_float_test_device_missing", &id),
              Tloat_Error_NotFound);
    EXPECT_NE(std::string(get_message()).find("t_float_test_device_missing"),
              std::string::npos);
}

TEST(DeviceAbiTest, GetNameWithTooSmallBufferReturnsOutOfBound) {
    const std::string name = "t_float_test_device_small_buffer";
    const auto metadata = MakeDeviceTypeMetadata(1, 1, 1);

    Tloat_DeviceTypeId id = -1;
    ASSERT_EQ(t_abi_register_device_type(name.c_str(), &metadata, &id),
              Tloat_Success);

    std::array<char, 2> out_name{};
    EXPECT_EQ(t_abi_get_device_type_name(
                  id, out_name.data(), static_cast<int>(out_name.size())),
              Tloat_Error_OutOfBound);
}

TEST(DeviceAbiTest, GetMetadataForUnknownIdReturnsNotFound) {
    Tloat_DeviceTypeMetadata metadata{};
    EXPECT_EQ(t_abi_get_device_type_metadata(-1, &metadata),
              Tloat_Error_NotFound);
}

TEST(DeviceAbiTest, CreateGetAndDestroyDevice) {
    Tloat_Device* device = nullptr;
    ASSERT_EQ(t_abi_create_device(&device, Tloat_DeviceTypeId_CUDA, 3),
              Tloat_Success);
    ASSERT_NE(device, nullptr);

    Tloat_DeviceTypeId type_id = -1;
    ASSERT_EQ(t_abi_get_device_type_id(device, &type_id), Tloat_Success);
    EXPECT_EQ(type_id, Tloat_DeviceTypeId_CUDA);

    int index = -1;
    ASSERT_EQ(t_abi_get_device_index(device, &index), Tloat_Success);
    EXPECT_EQ(index, 3);

    EXPECT_EQ(t_abi_destroy_device(device), Tloat_Success);
}

TEST(DeviceAbiTest, GetDeviceTypeFunctionsRejectNullDevice) {
    Tloat_DeviceTypeId type_id = 12345;
    EXPECT_EQ(t_abi_get_device_type_id(nullptr, &type_id), Tloat_Error_Nullptr);

    int index = 12345;
    EXPECT_EQ(t_abi_get_device_index(nullptr, &index), Tloat_Error_Nullptr);
}

TEST(DeviceAbiTest, GetDeviceIndexRejectsNullOutput) {
    Tloat_Device* device = nullptr;
    ASSERT_EQ(t_abi_create_device(&device, Tloat_DeviceTypeId_CPU, 0),
              Tloat_Success);
    ASSERT_NE(device, nullptr);

    EXPECT_EQ(t_abi_get_device_index(device, nullptr), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_destroy_device(device), Tloat_Success);
}

TEST(DeviceAbiTest, CompareDeviceHandlesOutputsAndPointerAliases) {
    Tloat_Device* lhs = nullptr;
    Tloat_Device* rhs = nullptr;
    ASSERT_EQ(t_abi_create_device(&lhs, Tloat_DeviceTypeId_CPU, 1),
              Tloat_Success);
    ASSERT_EQ(t_abi_create_device(&rhs, Tloat_DeviceTypeId_CPU, 1),
              Tloat_Success);
    ASSERT_NE(lhs, nullptr);
    ASSERT_NE(rhs, nullptr);

    int equal = 0;
    ASSERT_EQ(t_abi_compare_device(lhs, rhs, &equal), Tloat_Success);
    EXPECT_EQ(equal, 1);

    rhs->device_index = 2;
    ASSERT_EQ(t_abi_compare_device(lhs, rhs, &equal), Tloat_Success);
    EXPECT_EQ(equal, 0);

    equal = 0;
    ASSERT_EQ(t_abi_compare_device(lhs, lhs, &equal), Tloat_Success);
    EXPECT_EQ(equal, 1);

    equal = 1;
    ASSERT_EQ(t_abi_compare_device(lhs, nullptr, &equal), Tloat_Success);
    EXPECT_EQ(equal, 0);

    EXPECT_EQ(t_abi_compare_device(lhs, rhs, nullptr), Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_destroy_device(lhs), Tloat_Success);
    EXPECT_EQ(t_abi_destroy_device(rhs), Tloat_Success);
}

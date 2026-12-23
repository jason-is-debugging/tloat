//  Copyright (c) 2026-2026 Contributors of
//  Tloat(https://github.com/jason-is-debugging/Tloat)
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

#include <algorithm>
#include <array>
#include <gtest/gtest.h>
#include <string>
#include <string_view>

#include "core/abi_spec.h"
#include "core/constants.h"
#include "core/device_abi.h"
#include "internal/include/device_impl.h"

namespace {

Tloat_DeviceTypeMetadata MakeDeviceTypeMetadata(const int version) {
    Tloat_DeviceTypeMetadata metadata{};
    metadata.version = version;
    std::ranges::fill(metadata.reserved, 0);
    return metadata;
}

} // namespace

// The device types below are queued at static initialization time by
// device_registration.cpp; these tests check the runtime behavior of that
// registration through the public ABI.
TEST(DeviceStaticRegistrationTest, BuiltinDeviceTypesAreLookupable) {
    const std::array<std::string_view, 3> builtin_names = {
        tloat::core::constants::DeviceName_CPU,
        tloat::core::constants::DeviceName_GPU,
        tloat::core::constants::DeviceName_Vectorize,
    };

    for (const auto& name : builtin_names) {
        Tloat_DeviceTypeId id = -1;
        ASSERT_EQ(t_abi_lookup_device_type(std::string(name).c_str(), &id),
                  Tloat_Success)
            << "builtin device type not registered: " << name;
        EXPECT_GE(id, 0);
    }
}

TEST(DeviceStaticRegistrationTest, BuiltinDeviceTypeIdsAreUnique) {
    Tloat_DeviceTypeId cpu_id = -1;
    Tloat_DeviceTypeId gpu_id = -1;
    Tloat_DeviceTypeId vectorize_id = -1;
    ASSERT_EQ(t_abi_lookup_device_type(
                  std::string(tloat::core::constants::DeviceName_CPU).c_str(),
                  &cpu_id),
              Tloat_Success);
    ASSERT_EQ(t_abi_lookup_device_type(
                  std::string(tloat::core::constants::DeviceName_GPU).c_str(),
                  &gpu_id),
              Tloat_Success);
    ASSERT_EQ(t_abi_lookup_device_type(
                  std::string(tloat::core::constants::DeviceName_Vectorize)
                      .c_str(),
                  &vectorize_id),
              Tloat_Success);

    EXPECT_NE(cpu_id, gpu_id);
    EXPECT_NE(cpu_id, vectorize_id);
    EXPECT_NE(gpu_id, vectorize_id);
}

TEST(DeviceStaticRegistrationTest, BuiltinDeviceTypeNameRoundTrip) {
    Tloat_DeviceTypeId id = -1;
    ASSERT_EQ(t_abi_lookup_device_type(
                  std::string(tloat::core::constants::DeviceName_CPU).c_str(),
                  &id),
              Tloat_Success);

    std::array<char, 128> out_name{};
    ASSERT_EQ(t_abi_get_device_type_name(
                  id, out_name.data(), out_name.size()),
              Tloat_Success);
    EXPECT_STREQ(out_name.data(),
                 std::string(tloat::core::constants::DeviceName_CPU).c_str());
}

TEST(DeviceStaticRegistrationTest, BuiltinDeviceTypeMetadataIsAvailable) {
    Tloat_DeviceTypeId id = -1;
    ASSERT_EQ(t_abi_lookup_device_type(
                  std::string(tloat::core::constants::DeviceName_GPU).c_str(),
                  &id),
              Tloat_Success);

    Tloat_DeviceTypeMetadata metadata{};
    ASSERT_EQ(t_abi_get_device_type_metadata(id, &metadata), Tloat_Success);
    EXPECT_EQ(metadata.version, 1);
}

TEST(DeviceStaticRegistrationTest, LookupIsStableAcrossCalls) {
    const auto name = std::string(tloat::core::constants::DeviceName_CPU);
    Tloat_DeviceTypeId first_id = -1;
    Tloat_DeviceTypeId second_id = -1;
    ASSERT_EQ(t_abi_lookup_device_type(name.c_str(), &first_id),
              Tloat_Success);
    ASSERT_EQ(t_abi_lookup_device_type(name.c_str(), &second_id),
              Tloat_Success);
    EXPECT_EQ(first_id, second_id);
}

TEST(DeviceAbiTest, RegisterLookupAndRoundTripDeviceType) {
    const std::string name = "t_float_test_device_register_round_trip";
    const auto metadata = MakeDeviceTypeMetadata(1);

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
                  id, out_name.data(), out_name.size()),
              Tloat_Success);
    EXPECT_STREQ(out_name.data(), name.c_str());

    Tloat_DeviceTypeMetadata out_metadata{};
    ASSERT_EQ(t_abi_get_device_type_metadata(id, &out_metadata), Tloat_Success);
    EXPECT_EQ(out_metadata.version, metadata.version);
    EXPECT_TRUE(std::equal(std::begin(out_metadata.reserved),
        std::end(out_metadata.reserved),
        std::begin(metadata.reserved)));
}

TEST(DeviceAbiTest, RegisteringTheSameNameReturnsTheSameId) {
    const std::string name = "t_float_test_device_duplicate_name";
    const auto first_metadata = MakeDeviceTypeMetadata(1);
    const auto updated_metadata = MakeDeviceTypeMetadata(2);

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
}

TEST(DeviceAbiTest, RegisterDeviceTypeWithNullNameReturnsInputInvalid) {
    const auto metadata = MakeDeviceTypeMetadata(1);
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
    const auto metadata = MakeDeviceTypeMetadata(1);

    Tloat_DeviceTypeId id = -1;
    ASSERT_EQ(t_abi_register_device_type(name.c_str(), &metadata, &id),
              Tloat_Success);

    std::array<char, 2> out_name{};
    EXPECT_EQ(t_abi_get_device_type_name(
                  id, out_name.data(), out_name.size()),
              Tloat_Error_OutOfBound);
}

TEST(DeviceAbiTest, GetMetadataForUnknownIdReturnsNotFound) {
    Tloat_DeviceTypeMetadata metadata{};
    EXPECT_EQ(t_abi_get_device_type_metadata(-1, &metadata),
              Tloat_Error_NotFound);
}

TEST(DeviceAbiTest, CreateGetAndDestroyDevice) {
    Tloat_Device* device = nullptr;
    ASSERT_EQ(t_abi_create_device(&device, 1, 3), Tloat_Success);
    ASSERT_NE(device, nullptr);

    Tloat_DeviceTypeId type_id = -1;
    ASSERT_EQ(t_abi_get_device_type_id(device, &type_id), Tloat_Success);
    EXPECT_EQ(type_id, 1);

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
    ASSERT_EQ(t_abi_create_device(&device, 0, 0), Tloat_Success);
    ASSERT_NE(device, nullptr);

    EXPECT_EQ(t_abi_get_device_index(device, nullptr), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_destroy_device(device), Tloat_Success);
}

TEST(DeviceAbiTest, CompareDeviceHandlesOutputsAndPointerAliases) {
    Tloat_Device* lhs = nullptr;
    Tloat_Device* rhs = nullptr;
    ASSERT_EQ(t_abi_create_device(&lhs, 0, 1), Tloat_Success);
    ASSERT_EQ(t_abi_create_device(&rhs, 0, 1), Tloat_Success);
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
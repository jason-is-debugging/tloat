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
#include <cstring>
#include <string>

#include "core/abi_spec.h"
#include "core/storage_abi.h"
#include "internal/include/device_impl.h"
#include "internal/include/storage_impl.h"

namespace {

Tloat_Device make_device() {
    Tloat_Device device{};
    device.device_type_id = 0;
    device.device_index = 0;
    return device;
}

class StorageAbiTest : public ::testing::Test {
protected:
    Tloat_Device device = make_device();

    Tloat_Storage* create_storage(std::int64_t nbytes = 16,
                                  std::int64_t alignment = 8) {
        Tloat_Storage* storage = nullptr;
        EXPECT_EQ(t_abi_storage_create(&storage, nbytes, alignment, &device),
                  Tloat_Success);
        EXPECT_NE(storage, nullptr);
        return storage;
    }
};

}  // namespace

TEST_F(StorageAbiTest, CreateStorageExposesSizeDeviceAndData) {
    Tloat_Storage* storage = create_storage(32, 16);
    ASSERT_NE(storage, nullptr);

    std::int64_t size = 0;
    ASSERT_EQ(t_abi_storage_get_byte_size(storage, &size), Tloat_Success);
    EXPECT_EQ(size, 32);

    Tloat_Device out_device{};
    ASSERT_EQ(t_abi_storage_get_device(storage, &out_device), Tloat_Success);
    EXPECT_EQ(out_device, device);

    void* data = nullptr;
    ASSERT_EQ(t_abi_storage_get_data(storage, &data), Tloat_Success);
    EXPECT_NE(data, nullptr);

    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST_F(StorageAbiTest, CreateStorageRejectsNullAndInvalidArguments) {
    EXPECT_EQ(t_abi_storage_create(nullptr, 16, 8, &device),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_storage_create(nullptr, 16, 8, nullptr),
              Tloat_Error_Nullptr);

    Tloat_Storage* storage = nullptr;
    EXPECT_EQ(t_abi_storage_create(&storage, 16, 8, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(storage, nullptr);

    EXPECT_EQ(t_abi_storage_create(&storage, 16, 3, &device),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(storage, nullptr);
    EXPECT_EQ(t_abi_storage_create(&storage, -1, 8, &device),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_storage_create(&storage, 16, -8, &device),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(storage, nullptr);
}

TEST_F(StorageAbiTest, GetFunctionsRejectNullArguments) {
    void* data = nullptr;
    EXPECT_EQ(t_abi_storage_get_data(nullptr, &data), Tloat_Error_Nullptr);

    std::int64_t size = 0;
    EXPECT_EQ(t_abi_storage_get_byte_size(nullptr, &size),
              Tloat_Error_Nullptr);

    Tloat_Device out_device{};
    EXPECT_EQ(t_abi_storage_get_device(nullptr, &out_device),
              Tloat_Error_Nullptr);

    Tloat_Storage* storage = create_storage();
    EXPECT_EQ(t_abi_storage_get_data(storage, nullptr), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_storage_get_byte_size(storage, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_storage_get_device(storage, nullptr),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST_F(StorageAbiTest, CopyFromAndToHostRoundTripsData) {
    Tloat_Storage* storage = create_storage(32);
    const std::string payload = "tloat storage payload";

    ASSERT_EQ(t_abi_storage_copy_from_host(storage, payload.data(),
                                           payload.size()),
              Tloat_Success);

    std::array<char, 32> out{};
    ASSERT_EQ(t_abi_storage_copy_to_host(storage, out.data(), payload.size()),
              Tloat_Success);
    EXPECT_EQ(std::string(out.data(), payload.size()), payload);

    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST_F(StorageAbiTest, CopyFromHostRejectsNullAndOutOfBound) {
    Tloat_Storage* storage = create_storage(8);

    EXPECT_EQ(t_abi_storage_copy_from_host(storage, nullptr, 4),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_storage_copy_from_host(nullptr, "abc", 3),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_storage_copy_from_host(storage, "abc", -1),
              Tloat_Error_InputInvalid);

    const char data[16] = {};
    EXPECT_EQ(t_abi_storage_copy_from_host(storage, data, 9),
              Tloat_Error_OutOfBound);

    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST_F(StorageAbiTest, CopyToHostRejectsNullAndOutOfBound) {
    Tloat_Storage* storage = create_storage(8);

    EXPECT_EQ(t_abi_storage_copy_to_host(storage, nullptr, 4),
              Tloat_Error_Nullptr);
    std::array<char, 16> out{};
    EXPECT_EQ(t_abi_storage_copy_to_host(nullptr, out.data(), 4),
              Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_storage_copy_to_host(storage, out.data(), -1),
              Tloat_Error_InputInvalid);
    EXPECT_EQ(t_abi_storage_copy_to_host(storage, out.data(), 9),
              Tloat_Error_OutOfBound);

    EXPECT_EQ(t_abi_storage_destroy(storage), Tloat_Success);
}

TEST_F(StorageAbiTest, StorageToStorageCopyRespectsSizes) {
    Tloat_Storage* src = create_storage(16);
    Tloat_Storage* dst = create_storage(16);
    Tloat_Storage* small = create_storage(4);

    const std::string payload = "1234567890";
    ASSERT_EQ(t_abi_storage_copy_from_host(src, payload.data(),
                                           payload.size()),
              Tloat_Success);
    ASSERT_EQ(t_abi_storage_copy_to(dst, src), Tloat_Success);

    std::array<char, 16> out{};
    ASSERT_EQ(t_abi_storage_copy_to_host(dst, out.data(), payload.size()),
              Tloat_Success);
    EXPECT_EQ(std::string(out.data(), payload.size()), payload);

    EXPECT_EQ(t_abi_storage_copy_to(small, src), Tloat_Error_OutOfBound);
    EXPECT_EQ(t_abi_storage_copy_to(nullptr, src), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_storage_copy_to(dst, nullptr), Tloat_Error_Nullptr);

    EXPECT_EQ(t_abi_storage_destroy(src), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(dst), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(small), Tloat_Success);
}

TEST_F(StorageAbiTest, ViewSharesBlockAndCanReadAndWrite) {
    Tloat_Storage* owner = create_storage(16);
    Tloat_Storage* view = nullptr;

    ASSERT_EQ(t_abi_storage_create_view(&view, owner), Tloat_Success);
    ASSERT_NE(view, nullptr);
    EXPECT_TRUE(view->is_view);
    EXPECT_EQ(view->block, owner->block);

    ASSERT_EQ(t_abi_storage_copy_from_host(view, "view", 5), Tloat_Success);

    std::array<char, 16> out{};
    ASSERT_EQ(t_abi_storage_copy_to_host(owner, out.data(), 5), Tloat_Success);
    EXPECT_STREQ(out.data(), "view");

    std::int64_t size = 0;
    ASSERT_EQ(t_abi_storage_get_byte_size(view, &size), Tloat_Success);
    EXPECT_EQ(size, 16);

    EXPECT_EQ(t_abi_storage_destroy(view), Tloat_Success);
    EXPECT_EQ(t_abi_storage_destroy(owner), Tloat_Success);
}

TEST_F(StorageAbiTest, CreateViewRejectsNullArguments) {
    Tloat_Storage* owner = create_storage();
    Tloat_Storage* view = nullptr;

    EXPECT_EQ(t_abi_storage_create_view(nullptr, owner), Tloat_Error_Nullptr);
    EXPECT_EQ(t_abi_storage_create_view(&view, nullptr), Tloat_Error_Nullptr);
    EXPECT_EQ(view, nullptr);

    EXPECT_EQ(t_abi_storage_destroy(owner), Tloat_Success);
}

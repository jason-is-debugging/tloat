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

#include "internal/include/device_impl.h"
#include "internal/include/storage_impl.h"

namespace {

Tloat_Device make_device(int index = 0) {
    Tloat_Device device{};
    device.device_type_id = 0;
    device.device_index = index;
    return device;
}

} // namespace

TEST(StorageImplTest, AllocateCreatesOwningBlockWithRequestedState) {
    const auto device = make_device();
    const auto storage = tloat::core::tloat_storage_allocate(24, device, 8);

    ASSERT_NE(storage.block, nullptr);
    EXPECT_FALSE(storage.is_view);
    EXPECT_EQ(storage.block->ref_count.load(), 1);
    EXPECT_EQ(storage.size(), 24u);
    EXPECT_EQ(storage.alignment(), 8u);
    EXPECT_EQ(storage.device(), device);
    EXPECT_NE(storage.data(), nullptr);
}

TEST(StorageImplTest, AllocateUsesDefaultAlignmentWhenZero) {
    const auto storage = tloat::core::tloat_storage_allocate(
        8,
        make_device(),
        0);
    EXPECT_EQ(storage.alignment(), alignof(std::max_align_t));
}

TEST(StorageImplTest, OwningCopiesShareTheBlockAndRefCount) {
    const auto storage = tloat::core::tloat_storage_allocate(
        8,
        make_device(),
        8);
    const auto block = storage.block;
    EXPECT_EQ(block->ref_count.load(), 1);

    {
        auto copy = storage;
        EXPECT_EQ(copy.block, block);
        EXPECT_EQ(block->ref_count.load(), 2);

        const auto moved = std::move(copy);
        EXPECT_EQ(moved.block, block);
        EXPECT_EQ(copy.block, nullptr);
        EXPECT_EQ(block->ref_count.load(), 2);
    }

    EXPECT_EQ(block->ref_count.load(), 1);
}

TEST(StorageImplTest, ViewDoesNotChangeRefCount) {
    const auto storage = tloat::core::tloat_storage_allocate(
        8,
        make_device(),
        8);
    const auto block = storage.block;

    {
        const auto view = tloat::core::tloat_storage_make_view(storage);
        EXPECT_TRUE(view.is_view);
        EXPECT_EQ(view.block, block);
        EXPECT_EQ(block->ref_count.load(), 1);

        const auto view_copy = view;
        EXPECT_TRUE(view_copy.is_view);
        EXPECT_EQ(block->ref_count.load(), 1);
    }

    EXPECT_EQ(block->ref_count.load(), 1);
}

TEST(StorageImplTest, ViewSeesWritesMadeThroughOwningStorage) {
    const auto storage = tloat::core::tloat_storage_allocate(
        16,
        make_device(),
        8);
    const auto view = tloat::core::tloat_storage_make_view(storage);

    std::memcpy(storage.data(), "hello", 6);
    EXPECT_STREQ(view.data(), "hello");
    EXPECT_EQ(view.size(), storage.size());
}

TEST(StorageImplTest, CopyDuplicatesDataBetweenStorages) {
    const auto src = tloat::core::tloat_storage_allocate(16, make_device(), 8);
    const auto dst = tloat::core::tloat_storage_allocate(16, make_device(), 8);
    std::memcpy(src.data(), "copy me", 8);

    EXPECT_TRUE(tloat::core::tloat_storage_copy(src, dst));
    EXPECT_STREQ(dst.data(), "copy me");
    EXPECT_STREQ(src.data(), "copy me");
}

TEST(StorageImplTest, CopyRejectsEmptyOrTooSmallDestination) {
    const auto src = tloat::core::tloat_storage_allocate(16, make_device(), 8);
    const auto small = tloat::core::tloat_storage_allocate(4, make_device(), 8);

    EXPECT_FALSE(tloat::core::tloat_storage_copy(src, small));

    const Tloat_Storage_ empty;
    EXPECT_FALSE(tloat::core::tloat_storage_copy(src, empty));
    EXPECT_FALSE(tloat::core::tloat_storage_copy(empty, src));
}
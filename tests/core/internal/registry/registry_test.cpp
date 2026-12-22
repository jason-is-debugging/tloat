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

#include <stdexcept>
#include <string>

#include "internal/include/registry/registry.h"

namespace {

using TestRegistry = tloat::core::registry::Registry<
    "UnitTestRegistry", std::string, int>;

TEST(RegistryTest, RegisterOnlyQueuesPendingEntriesUntilFirstUse) {
    auto& registry = TestRegistry::get_static_instance();
    EXPECT_TRUE(registry.register_single("alpha", 11));
    EXPECT_TRUE(registry.register_single("beta", 12));
    EXPECT_FALSE(registry.is_registered());
    EXPECT_EQ(registry.pending_size(), 2);
    EXPECT_EQ(registry.get_id_by_name("alpha"), 0);
    EXPECT_TRUE(registry.is_registered());
    EXPECT_EQ(registry.pending_size(), 0);
    EXPECT_EQ(registry.get_id_by_name("beta"), 1);
    EXPECT_EQ(registry.get_name(0), "alpha");
    EXPECT_EQ(registry.get_metadata(0), 11);
    EXPECT_EQ(registry.get_metadata("beta"), 12);
}

TEST(RegistryTest, DuplicateRegistrationKeepsOriginalEntry) {
    auto& registry = TestRegistry::get_static_instance();
    EXPECT_FALSE(registry.register_single("alpha", 999));
    EXPECT_EQ(registry.pending_size(), 0);
    EXPECT_EQ(registry.get_id_by_name("alpha"), 0);
    EXPECT_EQ(registry.get_metadata(0), 11);

    EXPECT_FALSE(registry.register_single("alpha", 888));
    EXPECT_EQ(registry.get_metadata("alpha"), 11);
}

TEST(RegistryTest, LookupUnknownNameThrows) {
    auto& registry = TestRegistry::get_static_instance();
    EXPECT_THROW(registry.get_id_by_name("missing"), std::invalid_argument);
    EXPECT_FALSE(registry.contains("missing"));
}

TEST(RegistryTest, LookupInvalidIdThrows) {
    auto& registry = TestRegistry::get_static_instance();
    EXPECT_THROW(registry.get_metadata(-1), std::invalid_argument);
    EXPECT_THROW(registry.get_name(TestRegistry::FailedID),
                 std::invalid_argument);
    EXPECT_FALSE(registry.contains_id(-1));
}

}  // namespace

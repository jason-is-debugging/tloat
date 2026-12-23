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

using StaticRegistry = tloat::core::registry::Registry<
    "StaticRegisterRegistry", std::string, int>;

TloatM_registry_static_register(StaticRegistry, std::string("static_alpha"), 1);
TloatM_registry_static_register(StaticRegistry, std::string("static_beta"), 2);
TloatM_registry_static_register(StaticRegistry, std::string("static_alpha"), 99);

TloatM_registry_static_register_fixed(StaticRegistry, "static_gamma", 3);

TloatM_registry_static_register(StaticRegistry, std::string("static_delta"), 4);

TEST(RegistryTest, RegisterSingleRegistersImmediately) {
    auto& registry = TestRegistry::get_static_instance();
    EXPECT_EQ(registry.register_single("alpha", 11), 0);
    EXPECT_EQ(registry.register_single("beta", 12), 1);
    EXPECT_TRUE(registry.is_registered());
    EXPECT_EQ(registry.pending_size(), 0);
    EXPECT_EQ(registry.get_id_by_name("alpha"), 0);
    EXPECT_EQ(registry.get_id_by_name("beta"), 1);
    EXPECT_EQ(registry.get_name(0), "alpha");
    EXPECT_EQ(registry.get_metadata(0), 11);
    EXPECT_EQ(registry.get_metadata("beta"), 12);
}

TEST(RegistryTest, DuplicateRegistrationKeepsOriginalEntry) {
    auto& registry = TestRegistry::get_static_instance();
    EXPECT_EQ(registry.register_single("alpha", 999), 0);
    EXPECT_EQ(registry.pending_size(), 0);
    EXPECT_EQ(registry.get_id_by_name("alpha"), 0);
    EXPECT_EQ(registry.get_metadata(0), 11);

    EXPECT_EQ(registry.register_single("alpha", 888), 0);
    EXPECT_EQ(registry.get_metadata("alpha"), 11);
}

TEST(RegistryTest, RegisterSingleForceOverwritesExistingEntry) {
    using ForceRegistry = tloat::core::registry::Registry<
        "ForceUnitTestRegistry", std::string, int>;
    auto& registry = ForceRegistry::get_static_instance();
    EXPECT_EQ(registry.register_single("alpha", 11), 0);
    EXPECT_EQ(registry.register_single_force("alpha", 99), 0);
    EXPECT_EQ(registry.size(), 1);
    EXPECT_EQ(registry.get_metadata("alpha"), 99);

    EXPECT_EQ(registry.register_single_force("beta", 22), 1);
    EXPECT_EQ(registry.get_metadata("beta"), 22);
}

TEST(RegistryTest, PretendRegisterQueuesUntilFirstUse) {    using PretendRegistry = tloat::core::registry::Registry<
        "PretendUnitTestRegistry", std::string, int>;
    auto& registry = PretendRegistry::get_static_instance();
    EXPECT_TRUE(registry.pretend_register_single("gamma", 21));
    EXPECT_TRUE(registry.pretend_register_single("delta", 22));
    EXPECT_FALSE(registry.is_registered());
    EXPECT_EQ(registry.pending_size(), 2);
    EXPECT_EQ(registry.get_id_by_name("gamma"), 0);
    EXPECT_TRUE(registry.is_registered());
    EXPECT_EQ(registry.pending_size(), 0);
    EXPECT_EQ(registry.get_metadata("delta"), 22);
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

TEST(RegistryStaticRegisterTest, MacroQueuesEntriesBeforeFirstUse) {
    auto& registry = StaticRegistry::get_static_instance();
    EXPECT_FALSE(registry.is_registered());
    EXPECT_EQ(registry.pending_size(), 4);

    EXPECT_EQ(registry.get_id_by_name("static_alpha"), 0);
    EXPECT_EQ(registry.get_id_by_name("static_beta"), 1);
    EXPECT_EQ(registry.get_id_by_name("static_gamma"), 2);
    EXPECT_TRUE(registry.is_registered());
    EXPECT_EQ(registry.pending_size(), 0);
}

TEST(RegistryStaticRegisterTest, FirstRegistrationWinsForDuplicates) {
    auto& registry = StaticRegistry::get_static_instance();
    EXPECT_EQ(registry.get_metadata("static_alpha"), 1);
}

TEST(RegistryStaticRegisterTest, EntriesQueuedAfterFirstUseAreRegistered) {
    auto& registry = StaticRegistry::get_static_instance();
    EXPECT_EQ(registry.get_id_by_name("static_delta"), 3);
    ASSERT_TRUE(registry.is_registered());

    EXPECT_TRUE(StaticRegistry::register_static(std::string("late"), 7));
    EXPECT_EQ(registry.pending_size(), 1);
    EXPECT_EQ(registry.get_id_by_name("late"), 4);
    EXPECT_EQ(registry.get_metadata("late"), 7);
    EXPECT_EQ(registry.pending_size(), 0);
}

TEST(RegistryStaticRegisterTest, FixedMacroRegistersEntry) {
    auto& registry = StaticRegistry::get_static_instance();
    EXPECT_EQ(registry.get_metadata("static_delta"), 4);
}

}  // namespace

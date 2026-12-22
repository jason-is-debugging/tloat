//  Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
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

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>

#include "internal/include/registry/registry.h"

namespace {

using TestRegistry = tloat::core::registry::Registry<
    "UnitTestRegistry", std::string, int>;

TEST(RegistryTest, RegisterAndLookupEntry) {
    auto& registry = TestRegistry::get_static_instance();
    const auto id = registry.register_single("alpha", 11);
    EXPECT_EQ(registry.get_id_by_name("alpha"), id);
    EXPECT_EQ(registry.get_name(id), "alpha");
    EXPECT_EQ(registry.get_metadata(id), 11);
}

TEST(RegistryTest, DuplicateRegistrationKeepsOriginalIdAndMetadata) {
    auto& registry = TestRegistry::get_static_instance();
    const auto first_id = registry.register_single("beta", 21);
    const auto second_id = registry.register_single("beta", 22);

    EXPECT_EQ(second_id, first_id);
    EXPECT_EQ(registry.get_id_by_name("beta"), first_id);
    EXPECT_EQ(registry.get_metadata(first_id), 21);
}

TEST(RegistryTest, LookupUnknownNameThrows) {
    auto& registry = TestRegistry::get_static_instance();
    EXPECT_THROW(registry.get_id_by_name("missing"), std::invalid_argument);
}

TEST(RegistryTest, LookupInvalidIdThrows) {
    auto& registry = TestRegistry::get_static_instance();
    EXPECT_THROW(registry.get_metadata(-1), std::invalid_argument);
    EXPECT_THROW(registry.get_name(TestRegistry::FailedID),
                 std::invalid_argument);
}

}  // namespace

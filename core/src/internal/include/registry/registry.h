// Copyright (c) 2026-2026 Contributors of
// Tloat(https://github.com/jason-is-debugging/Tloat)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//
// Contributors:
// Jason Shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//
//

#pragma once

#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "internal/include/utils/fixed_string.h"
#include "internal/include/utils/logger.h"

namespace tloat::core::registry {

/**
 * @brief Registry with immediate and deferred registration.
 *
 * - register_single: registers (name, metadata) into the lookup tables right
 *   away and returns the assigned id. Use it for runtime registration.
 * - register_single_force: like register_single, but silently overwrites the
 *   metadata of an existing entry instead of warning and keeping the first.
 * - pretend_register_single: only records (name, metadata) into a pending
 *   list. Actual registration happens on the first query (get_id_by_name /
 *   get_name / get_metadata / ...), controlled by the registered_ flag. Use
 *   it for static initialization, so the work is moved to the first runtime
 *   use.
 */
// BuiltinInit, when provided, is invoked exactly once before the registry
// singleton is returned. Passing it as a template parameter creates a direct
// reference from every translation unit that uses this registry to the
// registration function, so static-library linkers cannot dead-strip the
// translation unit defining builtin registrations.
template <utils::fixed_string Name, typename EntryName, typename EntryMetadata,
          void (*BuiltinInit)() = nullptr>
class Registry {
public:
    using ID = int32_t;
    using NameType = EntryName;
    using MetadataType = EntryMetadata;

    Registry(const Registry&) = delete;
    Registry& operator=(const Registry&) = delete;
    Registry(Registry&&) = delete;
    Registry& operator=(Registry&&) = delete;

    static constexpr ID FailedID = std::numeric_limits<ID>::min();

    static Registry& get_static_instance() {
        static Registry singleton;
        if constexpr (BuiltinInit != nullptr) {
            // Set the flag before invoking BuiltinInit: its static
            // registrations call get_static_instance() again, so this avoids
            // re-entrant initialization and duplicated builtin registration.
            if (!singleton.builtins_loaded_) {
                singleton.builtins_loaded_ = true;
                BuiltinInit();
            }
        }
        return singleton;
    }

    static std::string registry_name() {
        return std::string(std::string_view(Name));
    }

    /** Register an entry immediately.
     *  @return the id of the entry; the original id if already present
     *          (first wins). */
    ID register_single(const EntryName& name, const EntryMetadata& metadata) {
        ensure_registered();
        const auto it = name_to_id_.find(name);
        if (it != name_to_id_.end()) {
            utils::t_warn("register ",
                          name,
                          " more than once in registry{",
                          registry_name(),
                          "}");
            return it->second;
        }
        const auto id = next_id_++;
        names_.push_back(name);
        metadatas_.push_back(metadata);
        name_to_id_.emplace(name, id);
        return id;
    }

    /** Register an entry immediately, overwriting any existing entry with the
     *  same name. No warning is emitted.
     *  @return the id of the entry (the existing id when overwriting). */
    ID register_single_force(const EntryName& name,
                             const EntryMetadata& metadata) {
        ensure_registered();
        const auto it = name_to_id_.find(name);
        if (it != name_to_id_.end()) {
            metadatas_[static_cast<std::size_t>(it->second)] = metadata;
            return it->second;
        }
        const auto id = next_id_++;
        names_.push_back(name);
        metadatas_.push_back(metadata);
        name_to_id_.emplace(name, id);
        return id;
    }

    /** Record an entry to be registered on first use. */
    bool pretend_register_single(const EntryName& name, const EntryMetadata& metadata) {
        if (pending_names_.contains(name) || name_to_id_.contains(name)) {
            utils::t_warn("register ",
                          name,
                          " more than once in registry{",
                          registry_name(),
                          "}");
            return false;
        }
        pending_names_.emplace(name);
        pending_list_.emplace_back(name, metadata);
        return true;
    }

    /** Queue an entry during static initialization.
     *  Safe from any translation unit because the singleton is created on
     *  first use (function-local static), not during static init ordering.
     *  @return true if recorded; false if already present (first wins). */
    static bool register_static(const EntryName& name,
                                const EntryMetadata& metadata) {
        return get_static_instance().pretend_register_single(name, metadata);
    }

    /** Queue an entry during static initialization (fixed_string variant). */
    template <utils::fixed_string StaticName>
    static bool register_static(const EntryMetadata& metadata) {
        return get_static_instance().pretend_register_single(
            EntryName(std::string_view(StaticName)), metadata);
    }

    [[nodiscard]] bool is_registered() const noexcept {
        return registered_;
    }

    void ensure_registered() {
        if (registered_ && pending_list_.empty()) {
            return;
        }
        registered_ = true;

        for (auto& [name, metadata] : pending_list_) {
            const auto id = next_id_++;
            names_.push_back(name);
            metadatas_.push_back(metadata);
            name_to_id_.emplace(name, id);
        }
        pending_list_.clear();
        pending_names_.clear();
    }

    [[nodiscard]] bool contains(const EntryName& name) {
        ensure_registered();
        return name_to_id_.contains(name);
    }

    [[nodiscard]] bool contains_id(const ID& id) {
        ensure_registered();
        return id >= 0 && static_cast<std::size_t>(id) < names_.size();
    }

    [[nodiscard]] std::size_t size() {
        ensure_registered();
        return names_.size();
    }

    [[nodiscard]] std::size_t pending_size() const noexcept {
        return pending_list_.size();
    }

    [[nodiscard]] bool empty() {
        ensure_registered();
        return names_.empty();
    }

    const EntryMetadata& get_metadata(const ID& id) {
        ensure_registered();
        ensure_valid_id(id);
        return metadatas_[static_cast<std::size_t>(id)];
    }

    const EntryMetadata& get_metadata(const EntryName& name) {
        ensure_registered();
        return get_metadata(get_id_by_name(name));
    }

    ID get_id_by_name(const EntryName& name) {
        ensure_registered();
        const auto it = name_to_id_.find(name);
        if (it == name_to_id_.end()) {
            throw std::invalid_argument("there is no entry for name: " + name
                                        + " in this registry{" + registry_name()
                                        + "}");
        }
        return it->second;
    }

    const EntryName& get_name(const ID& id) {
        ensure_registered();
        ensure_valid_id(id);
        return names_[static_cast<std::size_t>(id)];
    }

private:
    Registry() = default;

    void ensure_valid_id(const ID& id) const {
        if (id < 0 || static_cast<std::size_t>(id) >= names_.size()) {
            throw std::invalid_argument(
                "there is no entry for id: " + std::to_string(id)
                + " in this registry{" + registry_name() + "}");
        }
    }

    bool registered_ = false;
    bool builtins_loaded_ = false;
    ID next_id_ = 0;

    std::unordered_map<EntryName, ID> name_to_id_;
    std::vector<EntryName> names_;
    std::vector<EntryMetadata> metadatas_;

    std::unordered_set<EntryName> pending_names_;
    std::vector<std::pair<EntryName, EntryMetadata>> pending_list_;
};
} // namespace tloat::core::registry

// Static registration helpers.
//
// Usage at namespace scope (e.g. in the translation unit that defines an
// operator / allocator):
//
//   TLOAT_REGISTRY_STATIC_REGISTER(MyRegistry, std::string("my_entry"), meta);
//
//   TLOAT_REGISTRY_STATIC_REGISTER_FIXED(MyRegistry, "my_entry", meta);
//
// Both macros queue the entry into the registry's pending list during static
// initialization; the actual ID assignment still happens lazily on first use.
// Entries are deduplicated (first wins).

#define TloatM_registry_concat_impl(a, b) a##b
#define TloatM_registry_concat(a, b) TloatM_registry_concat_impl(a, b)

#define TloatM_registry_static_register_impl(RegistryType, entry_name, ...)    \
    [[maybe_unused]] static const bool TloatM_registry_concat(                 \
        tloat_registry_static_register_, __LINE__) =                           \
        RegistryType::register_static((entry_name), __VA_ARGS__)

#define TloatM_registry_static_register(RegistryType, entry_name, ...)         \
    TloatM_registry_static_register_impl(RegistryType, entry_name, __VA_ARGS__)

#define TloatM_registry_static_register_fixed(RegistryType, static_name, ...)  \
    [[maybe_unused]] static const bool TloatM_registry_concat(                 \
        tloat_registry_static_register_, __LINE__) =                           \
        RegistryType::template register_static<static_name>(__VA_ARGS__)

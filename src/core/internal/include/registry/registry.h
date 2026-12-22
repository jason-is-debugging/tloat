// Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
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
#include <cstddef>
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
 * @brief Registry with deferred registration.
 *
 * register_single only records (name, metadata) into a pending list. Actual
 * registration into the lookup tables happens once, on the first query
 * (get_id_by_name / get_name / get_metadata / ...), controlled by the
 * registered_ flag. This moves registration work from static initialization
 * to the first runtime use.
 */
template <utils::fixed_string Name, typename EntryName, typename EntryMetadata>
class Registry {
public:
    using ID = int;

    Registry(const Registry&) = delete;
    Registry& operator=(const Registry&) = delete;
    Registry(Registry&&) = delete;
    Registry& operator=(Registry&&) = delete;

    static constexpr ID FailedID = std::numeric_limits<ID>::min();

    static Registry& get_static_instance() {
        static Registry singleton;
        return singleton;
    }

    static std::string registry_name() {
        return std::string(std::string_view(Name));
    }

    /** Record an entry to be registered on first use.
     *  @return true if recorded; false if already present (first wins). */
    bool register_single(const EntryName& name, const EntryMetadata& metadata) {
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

    [[nodiscard]] bool is_registered() const noexcept {
        return registered_;
    }

    void ensure_registered() {
        if (registered_) {
            return;
        }
        registered_ = true;

        for (auto& [name, metadata] : pending_list_) {
            const auto id = static_cast<ID>(names_.size());
            name_to_id_.emplace(name, id);
            names_.push_back(name);
            metadatas_.push_back(metadata);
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
            throw std::invalid_argument("there is no entry for name: " + name +
                                        " in this registry{" + registry_name() +
                                        "}");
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
                "there is no entry for id: " + std::to_string(id) +
                " in this registry{" + registry_name() + "}");
        }
    }

    bool registered_ = false;

    std::unordered_map<EntryName, ID> name_to_id_;
    std::vector<EntryName> names_;
    std::vector<EntryMetadata> metadatas_;

    std::unordered_set<EntryName> pending_names_;
    std::vector<std::pair<EntryName, EntryMetadata>> pending_list_;
};
}  // namespace tloat::core::registry

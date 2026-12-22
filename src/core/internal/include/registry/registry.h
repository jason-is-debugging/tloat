//   Copyright (c) 2026-2026 Contributors of
//   Tloat(https://github.com/jason-is-debugging/Tloat)
//
//   Licensed under the Apache License, Version 2.0 (the "License");
//   you may not use this file except in compliance with the License.
//   You may obtain a copy of the License at
//
//        https://www.apache.org/licenses/LICENSE-2.0
//
//   Unless required by applicable law or agreed to in writing, software
//   distributed under the License is distributed on an "AS IS" BASIS,
//   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//   See the License for the specific language governing permissions and
//   limitations under the License.
//
//   Contributors:
//   Jason Shen (jason.shen.gm@gmail.com)
//   (https://github.com/jason-is-debugging)
//
//

#pragma once
#include <limits>
#include <stdexcept>
#include <unordered_map>
#include <vector>

#include "internal/include/utils/fixed_string.h"
#include "internal/include/utils/logger.h"

namespace tloat::core::registry {

/**
 * @brief A template class used to register a specific type with its metadata,
 *      return an int as ID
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

    ID register_single(const EntryName& name, const EntryMetadata& metadata) {
        if (this->registry_.contains(name)) {
            utils::t_warn("register ",
                          name,
                          " more than once in registry{",
                          registry_name(),
                          "}");
            return this->registered_ids_.at(name);
        }
        this->registry_.emplace(name, metadata);
        this->registered_names_vec_.push_back(name);
        this->registered_metadatas_vec_.push_back(metadata);
        this->registered_ids_.emplace(name, this->registered_size_);

        ++this->registered_size_;
        return this->registered_size_ - 1;
    }

    EntryMetadata get_metadata(const ID& id) {
        if (id < 0 || id >= this->registered_size_) {
            throw std::invalid_argument(
                "there is no metadata for this id: " + std::to_string(id)
                + " in this registry{" + registry_name() + "}");
        }
        return this->registered_metadatas_vec_.at(id);
    }

    ID get_id_by_name(const EntryName& name) {
        if (this->registry_.contains(name)) {
            return this->registered_ids_.at(name);
        }
        throw std::invalid_argument("there is no entry for this name: " + name
                                    + " in this registry{" + registry_name()
                                    + "}");
    }

    EntryName get_name(const ID& id) {
        if (id < 0 || id >= this->registered_size_) {
            throw std::invalid_argument(
                "there is no metadata for this id: " + std::to_string(id)
                + " in this registry{" + registry_name() + "}");
        }
        return this->registered_names_vec_.at(id);
    }

private:
    Registry() {
        this->registered_size_ = 0;
    }

    std::unordered_map<EntryName, EntryMetadata> registry_;
    std::vector<EntryName> registered_names_vec_;
    std::vector<EntryMetadata> registered_metadatas_vec_;
    std::unordered_map<EntryName, ID> registered_ids_;

    int registered_size_;
};
} // namespace tloat::core::registry
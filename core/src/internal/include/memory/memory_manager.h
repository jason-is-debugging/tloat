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

#pragma once

#include <cstddef>
#include <string>

#include "tloat/core/device_abi.h"
#include "internal/include/device_impl.h"
#include "internal/include/memory/allocator.h"
#include "internal/include/registry/registry.h"

namespace tloat::core::memory {

/**
 * @brief Registration and lookup of Allocators by device.
 *
 * Registration goes through the deferred Registry: entries are queued until
 * the first lookup, which materializes them all at once.
 */
class MemoryManager {
public:
    using AllocatorRegistry = registry::Registry<
        "AllocatorRegister", std::string, Allocator>;

    MemoryManager() = delete;

    /** Register an allocator for its bound device (type + index). */
    static bool register_allocator(const Allocator& allocator) {
        return AllocatorRegistry::get_static_instance().
            pretend_register_single(key_for(allocator.device()), allocator);
    }

    /** Register an allocator for every device of the given type. */
    static bool register_allocator(Tloat_DeviceTypeId device_type_id,
                                   const Allocator& allocator) {
        return AllocatorRegistry::get_static_instance().
            pretend_register_single(key_for(device_type_id), allocator);
    }

    [[nodiscard]] static bool has_allocator(const Tloat_Device& device) {
        auto& registry = AllocatorRegistry::get_static_instance();
        return registry.contains(key_for(device)) ||
               registry.contains(key_for(device.device_type_id));
    }

    /** Exact device match first, then device-type match, else default. */
    [[nodiscard]] static Allocator get_allocator(const Tloat_Device& device) {
        auto& registry = AllocatorRegistry::get_static_instance();
        const auto exact_key = key_for(device);
        if (registry.contains(exact_key)) {
            return registry.get_metadata(exact_key);
        }
        const auto type_key = key_for(device.device_type_id);
        if (registry.contains(type_key)) {
            return registry.get_metadata(type_key);
        }
        return Allocator(device);
    }

    static void* allocate(const Tloat_Device& device,
                          std::size_t bytes,
                          std::size_t alignment = alignof(std::max_align_t)) {
        return get_allocator(device).allocate(bytes, alignment);
    }

    static void deallocate(const Tloat_Device& device,
                           void* ptr,
                           std::size_t alignment = alignof(std::max_align_t))
    noexcept {
        get_allocator(device).deallocate(ptr, alignment);
    }

private:
    static std::string key_for(const Tloat_Device& device) {
        return std::to_string(device.device_type_id) + ":" +
               std::to_string(device.device_index);
    }

    static std::string key_for(Tloat_DeviceTypeId device_type_id) {
        return std::to_string(device_type_id) + ":*";
    }
};

}  // namespace tloat::core::memory

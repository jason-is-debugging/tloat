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

#include <string>

#include "tloat/core/device_abi.h"

namespace tloat::core_bridge {

/** @brief Core device type identifier; aliases Tloat_DeviceTypeId.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Integer value identifying a registered core device type; no
 *  handle ownership or retain/release is involved.
 */
using device_id_t = Tloat_DeviceTypeId;
/** @brief Core device index; aliases int32_t.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Integer index passed to core device queries; no handle ownership
 *  or retain/release is involved.
 */
using device_index_t = int32_t;

/** @brief Bridge wrapper around a core device handle.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Holds one `Tloat_Device*` created via t_abi_device_create
 *  (`cpp/src/core_bridge/device.cpp:26-28`). Core failures are not converted
 *  to tloat::Error: inspecting methods return `-1` sentinels
 *  (`cpp/src/core_bridge/device.cpp:36-38,43-45`), and no destructor or
 *  release of `device_ptr_` is implemented in this translation unit.
 *  @warning `device_ptr_` is an (out-retained-caller-owned) handle from
 *  t_abi_device_create (`core/src/device_abi.cpp:120-138`): the caller must
 *  release it with t_abi_device_destroy or leak it, and must not destroy it
 *  through the borrowed pointer returned by get_abi_handler_ptr().
 *  @note No thread-safety guarantee is documented for this wrapper.
 */
class DeviceWrapper {
public:
    /** @brief Create a core device from a type name and device index.
     *  @details Calls t_abi_device_create with the type id from
     *  query_device_type_id and stores the resulting handle in `device_ptr_`
     *  (`cpp/src/core_bridge/device.cpp:26-28`); the core return code is
     *  ignored rather than converted to an exception.
     *  @param[in] name Registered core device type name; used only to look up
     *  a type id (in-borrowed).
     *  @param[in] index Core device index.
     *  @post When t_abi_device_create returns @c Tloat_Success,
     *  `get_abi_handler_ptr()` returns `device_ptr_` produced by core; on
     *  failure `device_ptr_` is left uninitialized in this implementation
     *  (`cpp/src/core_bridge/device.cpp:26-28`).
     */
    DeviceWrapper(const std::string& name, device_index_t index);

    DeviceWrapper(device_id_t id, device_index_t index);

    ~DeviceWrapper() noexcept;

    DeviceWrapper& operator=(const DeviceWrapper &) = delete;
    DeviceWrapper(const DeviceWrapper &) = delete;

    DeviceWrapper& operator=(DeviceWrapper&& other) noexcept;
    DeviceWrapper(DeviceWrapper&& other) noexcept;

    /** @brief Return the underlying core device handle without retaining.
     *  @return (out-borrowed-view) The internal `device_ptr_` alias
     *  (`cpp/src/core_bridge/device.cpp:31-32`), bound to this Device's
     *  handle; no retain occurs, so keep this Device's handle alive while
     *  using the pointer and do not destroy it through this pointer.
     */
    [[nodiscard]] Tloat_Device* get_abi_handler_ptr() const;

    /** @brief Query the device's core type id.
     *  @return The core device type id, or `-1` when
     *  t_abi_device_get_type_id does not return @c Tloat_Success
     *  (`cpp/src/core_bridge/device.cpp:35-39`).
     */
    [[nodiscard]] device_id_t get_device_type_id() const;

    /** @brief Query the device's core index.
     *  @return The core device index, or `-1` when
     *  t_abi_device_get_index does not return @c Tloat_Success
     *  (`cpp/src/core_bridge/device.cpp:42-46`).
     */
    [[nodiscard]] device_index_t get_device_index() const;

    /** @brief Format the device name as `"<type name>:<index>"`.
     *  @pre `device_ptr_` is a live core device handle.
     *  @return Formatted string built from get_device_type_id and
     *  get_device_index (`cpp/src/core_bridge/device.cpp:51-57`); a failed
     *  type-id or type-name query contributes an empty type-name prefix.
     */
    [[nodiscard]] std::string get_device_name() const;

private:
    Tloat_Device* device_ptr_{};
};

/** @brief Look up a core device type id by name.
 *  @ingroup tloat_cpp_core_bridge
 *  @param[in] name Registered core device type name; passed as a C string
 *  (in-borrowed) and not retained.
 *  @return The core device type id, or `-1` when
 *  t_abi_device_lookup_type does not return @c Tloat_Success
 *  (`cpp/src/core_bridge/device.cpp:57-62`).
 */
device_id_t query_device_type_id(const std::string& name);

/** @brief Look up a core device type name by id.
 *  @ingroup tloat_cpp_core_bridge
 *  @param[in] id Core device type id value; no ownership.
 *  @return The registered device type name, or `""` when
 *  t_abi_device_get_type_name does not return @c Tloat_Success
 *  (`cpp/src/core_bridge/device.cpp:65-71`).
 */
std::string query_device_type_name(const device_id_t& id);
}
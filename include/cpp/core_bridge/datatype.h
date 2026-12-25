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

#include "core/datatype_abi.h"

namespace tloat::core_bridge {

using datatype_id = Tloat_DataTypeId;
using datatype_rank = Tloat_DataTypeRank;

// Wrapper around a core datatype id resolved by name.
class Datatype {
public:
    explicit Datatype(const datatype_id id) : id_(id) {}

    static Datatype by_name(const std::string& name);

    [[nodiscard]] datatype_id id() const { return id_; }
    [[nodiscard]] int bytes() const;

private:
    datatype_id id_;
};

} // namespace tloat::core_bridge

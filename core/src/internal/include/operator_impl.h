// Copyright (c) 2026-2026 Contributors of Tloat(https://github.com/jason-is-debugging/Tloat)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    https://www.apache.org/licenses/LICENSE-2.0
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
#include "tloat/core/operator_abi.h"

#ifdef __cplusplus
extern "C" {
#endif
struct Tloat_Operator_ {
    Tloat_OperatorId operator_id;

    bool operator==(const Tloat_Operator& rhs) const {
        return operator_id == rhs.operator_id ;
    }
};
#ifdef __cplusplus
}
#endif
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
#include "tloat/core/datatype_abi.h"

namespace tloat::core {

enum Tloat_DataTypeRankTable {
    Tloat_Rank_Bool     = 100,
    Tloat_Rank_Int4     = 1000,
    Tloat_Rank_Int8     = 2000,
    Tloat_Rank_Int16    = 3000,
    Tloat_Rank_Int32    = 4000,
    Tloat_Rank_Int64    = 5000,

    Tloat_Rank_Fp8_e4m3 = 6000,
    Tloat_Rank_Fp8_e5m2 = 7000,
    Tloat_Rank_Fp16     = 8000,
    Tloat_Rank_Bf16     = 9000,
    Tloat_Rank_Fp32     = 10000,
    Tloat_Rank_Fp64     = 11000,

    Tloat_Rank_COMPLEX32 = 12000,
    Tloat_Rank_COMPLEX64 = 13000
};


#ifdef __cplusplus
extern "C" {
#endif

struct Tloat_Datatype_ {
    Tloat_DataTypeId id;
};

#ifdef __cplusplus
}
#endif

}

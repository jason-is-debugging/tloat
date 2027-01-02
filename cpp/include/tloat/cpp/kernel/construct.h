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
//

#pragma once
#include <vector>

namespace tloat::kernel {

enum ConstructType {
    Unknown,
    Value,
    Expression,
    Region,
    Statement,
    ControlFlow
};

enum ValueConstructType {
    Tensor,
    VarTensor,
    Scalar,
    Constant,
};

class Construct {
public:
    Construct();
    Construct(ConstructType type);

    Construct add(Construct& other);
    Construct sub(Construct& other);
    Construct mul(Construct& other);
    Construct div(Construct& other);

    Construct push_statement(Construct& other);

    Construct bind(Construct& other);

private:
    ConstructType construct_type_;
    void *exact_ptr_;
};

}
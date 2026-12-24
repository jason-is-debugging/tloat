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

#include <vector>

#include "core/compute_graph_abi.h"
#include "internal/include/tensor_impl.h"

// Core-owned graph internals. Nodes are refcounted through shared_ptr so the
// DAG outlives individual node handles.
struct Tloat_ComputeGraph_ {
    std::vector<const Tloat_ComputeNode*> inputs;
    Tloat_OperatorId op_id = -1;

    // Leaf only: owning reference to the tensor's storage.
    Tloat_Tensor leaf_tensor{};

    // Evaluated tensor of an operator node (populated once graph execution
    // is wired up); empty for a leaf or an unevaluated node.
    Tloat_Tensor result_tensor{};
    bool has_result = false;
};

struct Tloat_ComputeNode_ {
    std::shared_ptr<Tloat_ComputeGraph_> body;
};

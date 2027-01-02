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

#include <atomic>
#include <cstddef>
#include <vector>

#include "tloat/core/compute_graph_abi.h"
#include "internal/include/tensor_impl.h"

// There is no graph struct: a "graph" is only a conceptual DAG whose sole
// actual entity is Tloat_ComputeNode_ (the sink node transitively represents
// the whole expression).
//
// Core-owned references:
//  - `inputs` holds one core reference per input ComputeNode (one per slot,
//    so repeated inputs are legal); this keeps the upstream subgraph alive.
//  - `outputs` holds non-owning references to the downstream ComputeNodes
//    whose `inputs` contain this node, mirroring `inputs` without creating an
//    ownership cycle. Entries are removed whenever an input link is dropped.
//  - `tensor` is a value reference to a core Tloat_Tensor (the leaf's bound
//    tensor, or an operator's evaluated result); Tloat_Tensor in turn owns a
//    shared reference to its Tloat_Storage.
//  - `ref_count` counts caller handles and core-owned `inputs` links alike,
//    so all lifetime management lives inside core.
struct Tloat_ComputeNode_ {
    std::vector<Tloat_ComputeNode*> inputs;
    std::vector<Tloat_ComputeNode*> outputs;
    Tloat_OperatorId op_id = -1;

    Tloat_Tensor tensor{};
    bool has_result = false;

    mutable std::atomic<std::size_t> ref_count{1};
};

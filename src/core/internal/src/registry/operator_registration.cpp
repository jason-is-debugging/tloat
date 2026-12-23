// Copyright (c) 2026-2026 Contributors of
// Tloat(https://github.com/jason-is-debugging/Tloat)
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

#include "core/constants.h"
#include "core/operator_abi.h"
#include "internal/include/registry/registry.h"

namespace tloat::core::registry {

using operator_registry =
    Registry<"OperatorRegistry", std::string, Tloat_OperatorMetadata>;

// --------------------------- Basic Arithmetic ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Add),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Sub),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Mul),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Div),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Mod),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Pow),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_AddInplace),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_SubInplace),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_MulInplace),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_DivInplace),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Neg),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Abs),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Sign),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Math Unary ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Sin),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Cos),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Tan),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Asin),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Acos),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Atan),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Exp),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Log),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Log10),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Sqrt),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Rsqrt),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Square),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Cbrt),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Comparison & Logic ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Eq),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Ne),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Lt),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Le),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Gt),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Ge),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_And),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Or),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Xor),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Not),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Reduction ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Sum),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Mean),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Max),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Min),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Prod),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Argmax),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Argmin),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Shape / Memory / View ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Reshape),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_View),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Permute),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Transpose),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Squeeze),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Unsqueeze),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Flatten),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Expand),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_BroadcastTo),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Contiguous),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Cat),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Stack),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Split),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Chunk),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Select),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Slice),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Linear Algebra ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Matmul),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Bmm),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Dot),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_TriangularSolve),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Inv),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_TransposeMatmul),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Activation ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Relu),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Gelu),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Silu),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Swish),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Tanh),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Sigmoid),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Softplus),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Softmax),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_LogSoftmax),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- NN / Loss / Normalization ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Conv2d),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_ConvTranspose2d),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_MaxPool2d),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_AvgPool2d),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_BatchNorm),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_LayerNorm),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_RmsNorm),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Dropout),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Embedding),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_CrossEntropy),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_MseLoss),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_L1Loss),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Random ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Randn),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Rand),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Randint),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(constants::OperatorName_Bernoulli),
                                 {.version = constants::version,
                                  .is_backward_supported = true,
                                  .reserved = {}});

} // namespace tloat::core::registry

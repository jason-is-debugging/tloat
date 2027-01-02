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

#include "tloat/core/constants.h"
#include "tloat/core/operator_abi.h"
#include "internal/include/registry/registry_types.h"

namespace tloat::core::registry {

void register_builtin_operators() {

// --------------------------- Basic Arithmetic ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Add),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Sub),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Mul),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Div),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Mod),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Pow),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_AddInplace),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_SubInplace),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_MulInplace),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_DivInplace),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Neg),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Abs),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Sign),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Math Unary ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Sin),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Cos),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Tan),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Asin),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Acos),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Atan),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Exp),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Log),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Log10),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Sqrt),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Rsqrt),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Square),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Cbrt),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Comparison & Logic ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Eq),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Ne),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Lt),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Le),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Gt),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Ge),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_And),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Or),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Xor),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Not),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Reduction ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Sum),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Mean),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Max),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Min),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Prod),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Argmax),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Argmin),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Shape / Memory / View ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Reshape),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_View),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Permute),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Transpose),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Squeeze),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Unsqueeze),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Flatten),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Expand),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_BroadcastTo),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Contiguous),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Cat),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Stack),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Split),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Chunk),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Select),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Slice),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Linear Algebra ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Matmul),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Bmm),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Dot),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_TriangularSolve),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Inv),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_TransposeMatmul),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Activation ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Relu),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Gelu),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Silu),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Swish),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Tanh),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Sigmoid),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Softplus),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Softmax),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_LogSoftmax),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- NN / Loss / Normalization ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Conv2d),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_ConvTranspose2d),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_MaxPool2d),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_AvgPool2d),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_BatchNorm),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_LayerNorm),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_RmsNorm),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Dropout),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Embedding),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_CrossEntropy),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_MseLoss),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_L1Loss),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

// --------------------------- Random ---------------------------
TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Randn),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Rand),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Randint),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

TloatM_registry_static_register(operator_registry,
                                 std::string(Tloat_OperatorName_Bernoulli),
                                 {.version = Tloat_CoreVersion,
                                  .is_backward_supported = true,
                                  .reserved = {}});

}

} // namespace tloat::core::registry

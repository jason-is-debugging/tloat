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

/**
 * @brief Fixed IDs of the built-in primitive operators.
 * @ingroup tloat_core_abi
 * @details Each macro is a stable ID of an operator provided by TLOAT. The
 * values do not change between library versions, so they can be stored in
 * serialized graphs or used as cache keys. Built-in operators cannot be
 * redefined by users.
 *
 * Use @c t_abi_kernel_get_primitive_id to resolve an operator by name, or
 * @c t_abi_kernel_get_primitive_list to enumerate all built-in primitives.
 * User-defined kernels receive IDs starting at @c Tloat_UserOpId_First when
 * registered with @c t_abi_kernel_complete.
 *
 * @see Tloat_KernelId, t_abi_kernel_get_primitive_id,
 *      t_abi_kernel_get_primitive_list
 */

#define Tloat_PrimId_Invalid ((Tloat_OperatorId)0)

// --------------------------- Basic Arithmetic ---------------------------
#define Tloat_PrimId_Add         ((Tloat_OperatorId)1)
#define Tloat_PrimId_Sub         ((Tloat_OperatorId)2)
#define Tloat_PrimId_Mul         ((Tloat_OperatorId)3)
#define Tloat_PrimId_Div         ((Tloat_OperatorId)4)
#define Tloat_PrimId_Mod         ((Tloat_OperatorId)5)
#define Tloat_PrimId_Pow         ((Tloat_OperatorId)6)
#define Tloat_PrimId_AddInplace  ((Tloat_OperatorId)7)
#define Tloat_PrimId_SubInplace  ((Tloat_OperatorId)8)
#define Tloat_PrimId_MulInplace  ((Tloat_OperatorId)9)
#define Tloat_PrimId_DivInplace  ((Tloat_OperatorId)10)
#define Tloat_PrimId_Neg         ((Tloat_OperatorId)11)
#define Tloat_PrimId_Abs         ((Tloat_OperatorId)12)
#define Tloat_PrimId_Sign        ((Tloat_OperatorId)13)

// --------------------------- Math Unary ---------------------------
#define Tloat_PrimId_Sin         ((Tloat_OperatorId)14)
#define Tloat_PrimId_Cos         ((Tloat_OperatorId)15)
#define Tloat_PrimId_Tan         ((Tloat_OperatorId)16)
#define Tloat_PrimId_Asin        ((Tloat_OperatorId)17)
#define Tloat_PrimId_Acos        ((Tloat_OperatorId)18)
#define Tloat_PrimId_Atan        ((Tloat_OperatorId)19)
#define Tloat_PrimId_Exp         ((Tloat_OperatorId)20)
#define Tloat_PrimId_Log         ((Tloat_OperatorId)21)
#define Tloat_PrimId_Log10       ((Tloat_OperatorId)22)
#define Tloat_PrimId_Sqrt        ((Tloat_OperatorId)23)
#define Tloat_PrimId_Rsqrt       ((Tloat_OperatorId)24)
#define Tloat_PrimId_Square      ((Tloat_OperatorId)25)
#define Tloat_PrimId_Cbrt        ((Tloat_OperatorId)26)

// --------------------------- Comparison & Logic ---------------------------
#define Tloat_PrimId_Eq          ((Tloat_OperatorId)27)
#define Tloat_PrimId_Ne          ((Tloat_OperatorId)28)
#define Tloat_PrimId_Lt          ((Tloat_OperatorId)29)
#define Tloat_PrimId_Le          ((Tloat_OperatorId)30)
#define Tloat_PrimId_Gt          ((Tloat_OperatorId)31)
#define Tloat_PrimId_Ge          ((Tloat_OperatorId)32)
#define Tloat_PrimId_And         ((Tloat_OperatorId)33)
#define Tloat_PrimId_Or          ((Tloat_OperatorId)34)
#define Tloat_PrimId_Xor         ((Tloat_OperatorId)35)
#define Tloat_PrimId_Not         ((Tloat_OperatorId)36)

// --------------------------- Reduction ---------------------------
#define Tloat_PrimId_Sum         ((Tloat_OperatorId)37)
#define Tloat_PrimId_Mean        ((Tloat_OperatorId)38)
#define Tloat_PrimId_Max         ((Tloat_OperatorId)39)
#define Tloat_PrimId_Min         ((Tloat_OperatorId)40)
#define Tloat_PrimId_Prod        ((Tloat_OperatorId)41)
#define Tloat_PrimId_Argmax      ((Tloat_OperatorId)42)
#define Tloat_PrimId_Argmin      ((Tloat_OperatorId)43)

// --------------------------- Shape / Memory / View ---------------------------
#define Tloat_PrimId_Reshape      ((Tloat_OperatorId)44)
#define Tloat_PrimId_View         ((Tloat_OperatorId)45)
#define Tloat_PrimId_Permute      ((Tloat_OperatorId)46)
#define Tloat_PrimId_Transpose    ((Tloat_OperatorId)47)
#define Tloat_PrimId_Squeeze      ((Tloat_OperatorId)48)
#define Tloat_PrimId_Unsqueeze    ((Tloat_OperatorId)49)
#define Tloat_PrimId_Flatten      ((Tloat_OperatorId)50)
#define Tloat_PrimId_Expand       ((Tloat_OperatorId)51)
#define Tloat_PrimId_BroadcastTo  ((Tloat_OperatorId)52)
#define Tloat_PrimId_Contiguous   ((Tloat_OperatorId)53)
#define Tloat_PrimId_Cat          ((Tloat_OperatorId)54)
#define Tloat_PrimId_Stack        ((Tloat_OperatorId)55)
#define Tloat_PrimId_Split        ((Tloat_OperatorId)56)
#define Tloat_PrimId_Chunk        ((Tloat_OperatorId)57)
#define Tloat_PrimId_Select       ((Tloat_OperatorId)58)
#define Tloat_PrimId_Slice        ((Tloat_OperatorId)59)

// --------------------------- Linear Algebra ---------------------------
#define Tloat_PrimId_Matmul           ((Tloat_OperatorId)60)
#define Tloat_PrimId_Bmm              ((Tloat_OperatorId)61)
#define Tloat_PrimId_Dot              ((Tloat_OperatorId)62)
#define Tloat_PrimId_TriangularSolve  ((Tloat_OperatorId)63)
#define Tloat_PrimId_Inv              ((Tloat_OperatorId)64)
#define Tloat_PrimId_TransposeMatmul  ((Tloat_OperatorId)65)

// --------------------------- Activation ---------------------------
#define Tloat_PrimId_Relu        ((Tloat_OperatorId)66)
#define Tloat_PrimId_Gelu        ((Tloat_OperatorId)67)
#define Tloat_PrimId_Silu        ((Tloat_OperatorId)68)
#define Tloat_PrimId_Swish       ((Tloat_OperatorId)69)
#define Tloat_PrimId_Tanh        ((Tloat_OperatorId)70)
#define Tloat_PrimId_Sigmoid     ((Tloat_OperatorId)71)
#define Tloat_PrimId_Softplus    ((Tloat_OperatorId)72)
#define Tloat_PrimId_Softmax     ((Tloat_OperatorId)73)
#define Tloat_PrimId_LogSoftmax  ((Tloat_OperatorId)74)

// --------------------------- NN / Loss / Normalization ---------------------------
#define Tloat_PrimId_Conv2d            ((Tloat_OperatorId)75)
#define Tloat_PrimId_ConvTranspose2d   ((Tloat_OperatorId)76)
#define Tloat_PrimId_MaxPool2d         ((Tloat_OperatorId)77)
#define Tloat_PrimId_AvgPool2d         ((Tloat_OperatorId)78)
#define Tloat_PrimId_BatchNorm         ((Tloat_OperatorId)79)
#define Tloat_PrimId_LayerNorm         ((Tloat_OperatorId)80)
#define Tloat_PrimId_RmsNorm           ((Tloat_OperatorId)81)
#define Tloat_PrimId_Dropout           ((Tloat_OperatorId)82)
#define Tloat_PrimId_Embedding         ((Tloat_OperatorId)83)
#define Tloat_PrimId_CrossEntropy      ((Tloat_OperatorId)84)
#define Tloat_PrimId_MseLoss           ((Tloat_OperatorId)85)
#define Tloat_PrimId_L1Loss            ((Tloat_OperatorId)86)

// --------------------------- Random ---------------------------
#define Tloat_PrimId_Randn      ((Tloat_OperatorId)87)
#define Tloat_PrimId_Rand       ((Tloat_OperatorId)88)
#define Tloat_PrimId_Randint    ((Tloat_OperatorId)89)
#define Tloat_PrimId_Bernoulli  ((Tloat_OperatorId)90)

// --------------------------- Structural primitives ---------------------------
// @c Copy creates a new tensor with copied data. @c Assign rebinds a variable
// to an existing tensor reference without creating a tensor or copying data.
#define Tloat_PrimId_Constant   ((Tloat_OperatorId)91)
#define Tloat_PrimId_Copy       ((Tloat_OperatorId)92)
#define Tloat_PrimId_Cast       ((Tloat_OperatorId)93)
#define Tloat_PrimId_Item       ((Tloat_OperatorId)94)
#define Tloat_PrimId_Assign     ((Tloat_OperatorId)95)
#define Tloat_PrimId_Fill       ((Tloat_OperatorId)96)
#define Tloat_PrimId_If         ((Tloat_OperatorId)97)
#define Tloat_PrimId_While      ((Tloat_OperatorId)98)

#define Tloat_PrimId_First  Tloat_PrimId_Add
#define Tloat_PrimId_Last   Tloat_PrimId_While
#define Tloat_PrimId_Count  (Tloat_PrimId_Last - Tloat_PrimId_First + 1)

/** @brief First ID assigned to a user-defined kernel. */
#define Tloat_UserOpId_First ((Tloat_OperatorId)1024)

#ifdef __cplusplus
} // extern "C"
#endif

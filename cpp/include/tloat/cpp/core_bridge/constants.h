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

#include <cstdint>
#include <string_view>

#include "tloat/core/constants.h"

namespace tloat::core_bridge {
/** @defgroup tloat_cpp_core_bridge C++ core bridge
 *  @brief RAII bridge wrappers over Tloat core C ABI handles.
 */

/** @brief Compile-time constants lifted from core C macros.
 *  @ingroup tloat_cpp_core_bridge
 *  @details This layer maps @c core/constants.h macros into typed C++
 *  @c inline constexpr values. Public frontend code should normally use
 *  @c tloat::spec aliases instead of referring to this layer directly.
 */
using CoreVersionT = int32_t;

inline constexpr CoreVersionT core_version = Tloat_CoreVersion;
using NameView = std::string_view;

namespace device {
inline constexpr NameView CPU = Tloat_DeviceName_CPU;
inline constexpr NameView GPU = Tloat_DeviceName_GPU;
inline constexpr NameView Vectorize = Tloat_DeviceName_Vectorize;
inline constexpr NameView CUDA = Tloat_DeviceName_CUDA;
inline constexpr NameView ROCM = Tloat_DeviceName_ROCM;
inline constexpr NameView Metal = Tloat_DeviceName_Metal;
inline constexpr NameView WebGPU = Tloat_DeviceName_WebGPU;
inline constexpr NameView OpenCL = Tloat_DeviceName_OpenCL;
inline constexpr NameView OneAPI = Tloat_DeviceName_OneAPI;
} // namespace device

namespace dtype {
inline constexpr NameView Float32 = Tloat_DTypeName_Float32;
inline constexpr NameView Float64 = Tloat_DTypeName_Float64;
inline constexpr NameView Float16 = Tloat_DTypeName_Float16;
inline constexpr NameView BFloat16 = Tloat_DTypeName_BFloat16;
inline constexpr NameView Int8 = Tloat_DTypeName_Int8;
inline constexpr NameView Int16 = Tloat_DTypeName_Int16;
inline constexpr NameView Int32 = Tloat_DTypeName_Int32;
inline constexpr NameView Int64 = Tloat_DTypeName_Int64;
inline constexpr NameView UInt8 = Tloat_DTypeName_UInt8;
inline constexpr NameView UInt16 = Tloat_DTypeName_UInt16;
inline constexpr NameView UInt32 = Tloat_DTypeName_UInt32;
inline constexpr NameView UInt64 = Tloat_DTypeName_UInt64;
inline constexpr NameView Bool = Tloat_DTypeName_Bool;
} // namespace dtype

namespace op {
inline constexpr NameView Add = Tloat_OperatorName_Add;
inline constexpr NameView Sub = Tloat_OperatorName_Sub;
inline constexpr NameView Mul = Tloat_OperatorName_Mul;
inline constexpr NameView Div = Tloat_OperatorName_Div;
inline constexpr NameView Mod = Tloat_OperatorName_Mod;
inline constexpr NameView Pow = Tloat_OperatorName_Pow;
inline constexpr NameView AddInplace = Tloat_OperatorName_AddInplace;
inline constexpr NameView SubInplace = Tloat_OperatorName_SubInplace;
inline constexpr NameView MulInplace = Tloat_OperatorName_MulInplace;
inline constexpr NameView DivInplace = Tloat_OperatorName_DivInplace;
inline constexpr NameView Neg = Tloat_OperatorName_Neg;
inline constexpr NameView Abs = Tloat_OperatorName_Abs;
inline constexpr NameView Sign = Tloat_OperatorName_Sign;

inline constexpr NameView Sin = Tloat_OperatorName_Sin;
inline constexpr NameView Cos = Tloat_OperatorName_Cos;
inline constexpr NameView Tan = Tloat_OperatorName_Tan;
inline constexpr NameView Asin = Tloat_OperatorName_Asin;
inline constexpr NameView Acos = Tloat_OperatorName_Acos;
inline constexpr NameView Atan = Tloat_OperatorName_Atan;
inline constexpr NameView Exp = Tloat_OperatorName_Exp;
inline constexpr NameView Log = Tloat_OperatorName_Log;
inline constexpr NameView Log10 = Tloat_OperatorName_Log10;
inline constexpr NameView Sqrt = Tloat_OperatorName_Sqrt;
inline constexpr NameView Rsqrt = Tloat_OperatorName_Rsqrt;
inline constexpr NameView Square = Tloat_OperatorName_Square;
inline constexpr NameView Cbrt = Tloat_OperatorName_Cbrt;

inline constexpr NameView Eq = Tloat_OperatorName_Eq;
inline constexpr NameView Ne = Tloat_OperatorName_Ne;
inline constexpr NameView Lt = Tloat_OperatorName_Lt;
inline constexpr NameView Le = Tloat_OperatorName_Le;
inline constexpr NameView Gt = Tloat_OperatorName_Gt;
inline constexpr NameView Ge = Tloat_OperatorName_Ge;
inline constexpr NameView And = Tloat_OperatorName_And;
inline constexpr NameView Or = Tloat_OperatorName_Or;
inline constexpr NameView Xor = Tloat_OperatorName_Xor;
inline constexpr NameView Not = Tloat_OperatorName_Not;

inline constexpr NameView Sum = Tloat_OperatorName_Sum;
inline constexpr NameView Mean = Tloat_OperatorName_Mean;
inline constexpr NameView Max = Tloat_OperatorName_Max;
inline constexpr NameView Min = Tloat_OperatorName_Min;
inline constexpr NameView Prod = Tloat_OperatorName_Prod;
inline constexpr NameView Argmax = Tloat_OperatorName_Argmax;
inline constexpr NameView Argmin = Tloat_OperatorName_Argmin;

inline constexpr NameView Reshape = Tloat_OperatorName_Reshape;
inline constexpr NameView View = Tloat_OperatorName_View;
inline constexpr NameView Permute = Tloat_OperatorName_Permute;
inline constexpr NameView Transpose = Tloat_OperatorName_Transpose;
inline constexpr NameView Squeeze = Tloat_OperatorName_Squeeze;
inline constexpr NameView Unsqueeze = Tloat_OperatorName_Unsqueeze;
inline constexpr NameView Flatten = Tloat_OperatorName_Flatten;
inline constexpr NameView Expand = Tloat_OperatorName_Expand;
inline constexpr NameView BroadcastTo = Tloat_OperatorName_BroadcastTo;
inline constexpr NameView Contiguous = Tloat_OperatorName_Contiguous;
inline constexpr NameView Cat = Tloat_OperatorName_Cat;
inline constexpr NameView Stack = Tloat_OperatorName_Stack;
inline constexpr NameView Split = Tloat_OperatorName_Split;
inline constexpr NameView Chunk = Tloat_OperatorName_Chunk;
inline constexpr NameView Select = Tloat_OperatorName_Select;
inline constexpr NameView Slice = Tloat_OperatorName_Slice;

inline constexpr NameView Matmul = Tloat_OperatorName_Matmul;
inline constexpr NameView Bmm = Tloat_OperatorName_Bmm;
inline constexpr NameView Dot = Tloat_OperatorName_Dot;
inline constexpr NameView TriangularSolve = Tloat_OperatorName_TriangularSolve;
inline constexpr NameView Inv = Tloat_OperatorName_Inv;
inline constexpr NameView TransposeMatmul = Tloat_OperatorName_TransposeMatmul;

inline constexpr NameView Relu = Tloat_OperatorName_Relu;
inline constexpr NameView Gelu = Tloat_OperatorName_Gelu;
inline constexpr NameView Silu = Tloat_OperatorName_Silu;
inline constexpr NameView Swish = Tloat_OperatorName_Swish;
inline constexpr NameView Tanh = Tloat_OperatorName_Tanh;
inline constexpr NameView Sigmoid = Tloat_OperatorName_Sigmoid;
inline constexpr NameView Softplus = Tloat_OperatorName_Softplus;
inline constexpr NameView Softmax = Tloat_OperatorName_Softmax;
inline constexpr NameView LogSoftmax = Tloat_OperatorName_LogSoftmax;

inline constexpr NameView Conv2d = Tloat_OperatorName_Conv2d;
inline constexpr NameView ConvTranspose2d = Tloat_OperatorName_ConvTranspose2d;
inline constexpr NameView MaxPool2d = Tloat_OperatorName_MaxPool2d;
inline constexpr NameView AvgPool2d = Tloat_OperatorName_AvgPool2d;
inline constexpr NameView BatchNorm = Tloat_OperatorName_BatchNorm;
inline constexpr NameView LayerNorm = Tloat_OperatorName_LayerNorm;
inline constexpr NameView RmsNorm = Tloat_OperatorName_RmsNorm;
inline constexpr NameView Dropout = Tloat_OperatorName_Dropout;
inline constexpr NameView Embedding = Tloat_OperatorName_Embedding;
inline constexpr NameView CrossEntropy = Tloat_OperatorName_CrossEntropy;
inline constexpr NameView MseLoss = Tloat_OperatorName_MseLoss;
inline constexpr NameView L1Loss = Tloat_OperatorName_L1Loss;

inline constexpr NameView Randn = Tloat_OperatorName_Randn;
inline constexpr NameView Rand = Tloat_OperatorName_Rand;
inline constexpr NameView Randint = Tloat_OperatorName_Randint;
inline constexpr NameView Bernoulli = Tloat_OperatorName_Bernoulli;
} // namespace op

namespace allocator {
inline constexpr NameView Default = Tloat_AllocatorName_Default;
inline constexpr NameView Managed = Tloat_AllocatorName_Managed;
inline constexpr NameView External = Tloat_AllocatorName_External;
} // namespace allocator

namespace attr {
inline constexpr NameView Dtype = Tloat_AttrKey_Dtype;
inline constexpr NameView Axis = Tloat_AttrKey_Axis;
inline constexpr NameView Dim = Tloat_AttrKey_Dim;
inline constexpr NameView Shape = Tloat_AttrKey_Shape;
inline constexpr NameView Stride = Tloat_AttrKey_Stride;
inline constexpr NameView Padding = Tloat_AttrKey_Padding;
inline constexpr NameView Strides = Tloat_AttrKey_Strides;
inline constexpr NameView KernelSize = Tloat_AttrKey_KernelSize;
inline constexpr NameView Dilation = Tloat_AttrKey_Dilation;
inline constexpr NameView Groups = Tloat_AttrKey_Groups;
inline constexpr NameView Inplace = Tloat_AttrKey_Inplace;
inline constexpr NameView Training = Tloat_AttrKey_Training;
} // namespace attr

} // namespace tloat::core_bridge

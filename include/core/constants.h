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
#include <string_view>
#include <cstdint>

namespace tloat::core::constants {

inline constexpr std::int32_t version = 1;

// --------------------------- Device ---------------------------
inline constexpr std::string_view DeviceName_CPU        = "CPU";
inline constexpr std::string_view DeviceName_GPU        = "GPU";
inline constexpr std::string_view DeviceName_Vectorize  = "Vectorize";
inline constexpr std::string_view DeviceName_CUDA       = "CUDA";
inline constexpr std::string_view DeviceName_ROCM       = "ROCM";
inline constexpr std::string_view DeviceName_Metal      = "Metal";
inline constexpr std::string_view DeviceName_WebGPU     = "WebGPU";
inline constexpr std::string_view DeviceName_OpenCL     = "OpenCL";
inline constexpr std::string_view DeviceName_OneAPI     = "OneAPI";

// --------------------------- DataType ---------------------------
inline constexpr std::string_view DTypeName_Float32     = "float32";
inline constexpr std::string_view DTypeName_Float64     = "float64";
inline constexpr std::string_view DTypeName_Float16     = "float16";
inline constexpr std::string_view DTypeName_BFloat16    = "bfloat16";

inline constexpr std::string_view DTypeName_Int8        = "int8";
inline constexpr std::string_view DTypeName_Int16       = "int16";
inline constexpr std::string_view DTypeName_Int32       = "int32";
inline constexpr std::string_view DTypeName_Int64       = "int64";

inline constexpr std::string_view DTypeName_UInt8       = "uint8";
inline constexpr std::string_view DTypeName_UInt16      = "uint16";
inline constexpr std::string_view DTypeName_UInt32      = "uint32";
inline constexpr std::string_view DTypeName_UInt64      = "uint64";

inline constexpr std::string_view DTypeName_Bool        = "bool";

// --------------------------- Basic Arithmetic ---------------------------
inline constexpr std::string_view OperatorName_Add          = "Add";
inline constexpr std::string_view OperatorName_Sub          = "Sub";
inline constexpr std::string_view OperatorName_Mul          = "Mul";
inline constexpr std::string_view OperatorName_Div          = "Div";
inline constexpr std::string_view OperatorName_Mod          = "Mod";
inline constexpr std::string_view OperatorName_Pow          = "Pow";

inline constexpr std::string_view OperatorName_AddInplace   = "AddInplace";
inline constexpr std::string_view OperatorName_SubInplace   = "SubInplace";
inline constexpr std::string_view OperatorName_MulInplace   = "MulInplace";
inline constexpr std::string_view OperatorName_DivInplace   = "DivInplace";

inline constexpr std::string_view OperatorName_Neg          = "Neg";
inline constexpr std::string_view OperatorName_Abs          = "Abs";
inline constexpr std::string_view OperatorName_Sign         = "Sign";

// --------------------------- Math Unary ---------------------------
inline constexpr std::string_view OperatorName_Sin          = "Sin";
inline constexpr std::string_view OperatorName_Cos          = "Cos";
inline constexpr std::string_view OperatorName_Tan          = "Tan";
inline constexpr std::string_view OperatorName_Asin         = "Asin";
inline constexpr std::string_view OperatorName_Acos         = "Acos";
inline constexpr std::string_view OperatorName_Atan         = "Atan";

inline constexpr std::string_view OperatorName_Exp          = "Exp";
inline constexpr std::string_view OperatorName_Log          = "Log";
inline constexpr std::string_view OperatorName_Log10        = "Log10";
inline constexpr std::string_view OperatorName_Sqrt         = "Sqrt";
inline constexpr std::string_view OperatorName_Rsqrt        = "Rsqrt";
inline constexpr std::string_view OperatorName_Square       = "Square";
inline constexpr std::string_view OperatorName_Cbrt         = "Cbrt";

// --------------------------- Comparison & Logic ---------------------------
inline constexpr std::string_view OperatorName_Eq           = "Eq";
inline constexpr std::string_view OperatorName_Ne           = "Ne";
inline constexpr std::string_view OperatorName_Lt           = "Lt";
inline constexpr std::string_view OperatorName_Le           = "Le";
inline constexpr std::string_view OperatorName_Gt           = "Gt";
inline constexpr std::string_view OperatorName_Ge           = "Ge";

inline constexpr std::string_view OperatorName_And          = "And";
inline constexpr std::string_view OperatorName_Or           = "Or";
inline constexpr std::string_view OperatorName_Xor          = "Xor";
inline constexpr std::string_view OperatorName_Not          = "Not";

// --------------------------- Reduction ---------------------------
inline constexpr std::string_view OperatorName_Sum          = "Sum";
inline constexpr std::string_view OperatorName_Mean         = "Mean";
inline constexpr std::string_view OperatorName_Max          = "Max";
inline constexpr std::string_view OperatorName_Min          = "Min";
inline constexpr std::string_view OperatorName_Prod         = "Prod";
inline constexpr std::string_view OperatorName_Argmax       = "Argmax";
inline constexpr std::string_view OperatorName_Argmin       = "Argmin";

// --------------------------- Shape / Memory / View ---------------------------
inline constexpr std::string_view OperatorName_Reshape      = "Reshape";
inline constexpr std::string_view OperatorName_View         = "View";
inline constexpr std::string_view OperatorName_Permute      = "Permute";
inline constexpr std::string_view OperatorName_Transpose    = "Transpose";
inline constexpr std::string_view OperatorName_Squeeze      = "Squeeze";
inline constexpr std::string_view OperatorName_Unsqueeze    = "Unsqueeze";
inline constexpr std::string_view OperatorName_Flatten      = "Flatten";
inline constexpr std::string_view OperatorName_Expand       = "Expand";
inline constexpr std::string_view OperatorName_BroadcastTo  = "BroadcastTo";
inline constexpr std::string_view OperatorName_Contiguous   = "Contiguous";

inline constexpr std::string_view OperatorName_Cat          = "Cat";
inline constexpr std::string_view OperatorName_Stack        = "Stack";
inline constexpr std::string_view OperatorName_Split        = "Split";
inline constexpr std::string_view OperatorName_Chunk        = "Chunk";
inline constexpr std::string_view OperatorName_Select       = "Select";
inline constexpr std::string_view OperatorName_Slice        = "Slice";

// --------------------------- Linear Algebra ---------------------------
inline constexpr std::string_view OperatorName_Matmul       = "Matmul";
inline constexpr std::string_view OperatorName_Bmm          = "Bmm";
inline constexpr std::string_view OperatorName_Dot          = "Dot";
inline constexpr std::string_view OperatorName_TriangularSolve = "TriangularSolve";
inline constexpr std::string_view OperatorName_Inv          = "Inv";
inline constexpr std::string_view OperatorName_TransposeMatmul = "TransposeMatmul";

// --------------------------- Activation ---------------------------
inline constexpr std::string_view OperatorName_Relu         = "Relu";
inline constexpr std::string_view OperatorName_Gelu         = "Gelu";
inline constexpr std::string_view OperatorName_Silu         = "Silu";
inline constexpr std::string_view OperatorName_Swish        = "Swish";
inline constexpr std::string_view OperatorName_Tanh         = "Tanh";
inline constexpr std::string_view OperatorName_Sigmoid      = "Sigmoid";
inline constexpr std::string_view OperatorName_Softplus     = "Softplus";
inline constexpr std::string_view OperatorName_Softmax      = "Softmax";
inline constexpr std::string_view OperatorName_LogSoftmax   = "LogSoftmax";

// --------------------------- NN / Loss / Normalization ---------------------------
inline constexpr std::string_view OperatorName_Conv2d       = "Conv2d";
inline constexpr std::string_view OperatorName_ConvTranspose2d = "ConvTranspose2d";
inline constexpr std::string_view OperatorName_MaxPool2d    = "MaxPool2d";
inline constexpr std::string_view OperatorName_AvgPool2d    = "AvgPool2d";

inline constexpr std::string_view OperatorName_BatchNorm    = "BatchNorm";
inline constexpr std::string_view OperatorName_LayerNorm    = "LayerNorm";
inline constexpr std::string_view OperatorName_RmsNorm      = "RmsNorm";

inline constexpr std::string_view OperatorName_Dropout      = "Dropout";
inline constexpr std::string_view OperatorName_Embedding    = "Embedding";

inline constexpr std::string_view OperatorName_CrossEntropy = "CrossEntropy";
inline constexpr std::string_view OperatorName_MseLoss      = "MseLoss";
inline constexpr std::string_view OperatorName_L1Loss       = "L1Loss";

// --------------------------- Random ---------------------------
inline constexpr std::string_view OperatorName_Randn        = "Randn";
inline constexpr std::string_view OperatorName_Rand         = "Rand";
inline constexpr std::string_view OperatorName_Randint      = "Randint";
inline constexpr std::string_view OperatorName_Bernoulli    = "Bernoulli";

// --------------------------- Allocator / Registry hint strings ---------------------------
inline constexpr std::string_view AllocatorName_Default    = "DefaultAllocator";
inline constexpr std::string_view AllocatorName_Managed    = "ManagedAllocator";
inline constexpr std::string_view AllocatorName_External    = "ExternalAllocator";

// --------------------------- Graph / Attribute Keys ---------------------------
inline constexpr std::string_view AttrKey_Dtype            = "dtype";
inline constexpr std::string_view AttrKey_Axis             = "axis";
inline constexpr std::string_view AttrKey_Dim              = "dim";
inline constexpr std::string_view AttrKey_Shape            = "shape";
inline constexpr std::string_view AttrKey_Stride           = "stride";
inline constexpr std::string_view AttrKey_Padding          = "padding";
inline constexpr std::string_view AttrKey_Strides          = "strides";
inline constexpr std::string_view AttrKey_KernelSize       = "kernel_size";
inline constexpr std::string_view AttrKey_Dilation         = "dilation";
inline constexpr std::string_view AttrKey_Groups           = "groups";
inline constexpr std::string_view AttrKey_Inplace          = "inplace";
inline constexpr std::string_view AttrKey_Training         = "training";

} // namespace tloat::core::constants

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

/**
 * @brief Compile-time name and version constants for Tloat core (C11).
 * @ingroup tloat_core_abi
 * @details Declares @c Tloat_CoreVersion and C string literal macros for
 * device, datatype, operator, allocator and attribute-key names. These
 * are compile-time values with no runtime error channel; registration of
 * names at runtime is performed through the datatype and device registries.
 */

/**
 * @brief Metadata layout version used by registered builtin datatypes.
 * @ingroup tloat_core_abi
 * @details Integer value 1.
 */
#define Tloat_CoreVersion 1

/**
 * @brief Builtin device type name literals.
 * @ingroup tloat_core_abi
 * @details Compile-time literals such as "CPU", "GPU" and "Vectorize";
 * only names registered by device_registration.cpp are available at
 * runtime.
 */
// --------------------------- Device ---------------------------
#define Tloat_DeviceName_CPU "CPU"
#define Tloat_DeviceName_GPU "GPU"
#define Tloat_DeviceName_Vectorize "Vectorize"
#define Tloat_DeviceName_CUDA "CUDA"
#define Tloat_DeviceName_ROCM "ROCM"
#define Tloat_DeviceName_Metal "Metal"
#define Tloat_DeviceName_WebGPU "WebGPU"
#define Tloat_DeviceName_OpenCL "OpenCL"
#define Tloat_DeviceName_OneAPI "OneAPI"

/**
 * @brief Registered builtin datatype name strings.
 * @ingroup tloat_core_abi
 * @details Compile-time literals matching the 13 builtin datatypes used with
 * t_abi_datatype_lookup and t_abi_datatype_register.
 */
// --------------------------- DataType ---------------------------
#define Tloat_DTypeName_Float32 "float32"
#define Tloat_DTypeName_Float64 "float64"
#define Tloat_DTypeName_Float16 "float16"
#define Tloat_DTypeName_BFloat16 "bfloat16"

#define Tloat_DTypeName_Int8 "int8"
#define Tloat_DTypeName_Int16 "int16"
#define Tloat_DTypeName_Int32 "int32"
#define Tloat_DTypeName_Int64 "int64"

#define Tloat_DTypeName_UInt8 "uint8"
#define Tloat_DTypeName_UInt16 "uint16"
#define Tloat_DTypeName_UInt32 "uint32"
#define Tloat_DTypeName_UInt64 "uint64"

#define Tloat_DTypeName_Bool "bool"

/**
 * @brief Operator name strings for basic arithmetic.
 * @ingroup tloat_core_abi
 */
// --------------------------- Basic Arithmetic ---------------------------
#define Tloat_OperatorName_Add "Add"
#define Tloat_OperatorName_Sub "Sub"
#define Tloat_OperatorName_Mul "Mul"
#define Tloat_OperatorName_Div "Div"
#define Tloat_OperatorName_Mod "Mod"
#define Tloat_OperatorName_Pow "Pow"

#define Tloat_OperatorName_AddInplace "AddInplace"
#define Tloat_OperatorName_SubInplace "SubInplace"
#define Tloat_OperatorName_MulInplace "MulInplace"
#define Tloat_OperatorName_DivInplace "DivInplace"

#define Tloat_OperatorName_Neg "Neg"
#define Tloat_OperatorName_Abs "Abs"
#define Tloat_OperatorName_Sign "Sign"

/**
 * @brief Operator name strings for unary math.
 * @ingroup tloat_core_abi
 */
// --------------------------- Math Unary ---------------------------
#define Tloat_OperatorName_Sin "Sin"
#define Tloat_OperatorName_Cos "Cos"
#define Tloat_OperatorName_Tan "Tan"
#define Tloat_OperatorName_Asin "Asin"
#define Tloat_OperatorName_Acos "Acos"
#define Tloat_OperatorName_Atan "Atan"

#define Tloat_OperatorName_Exp "Exp"
#define Tloat_OperatorName_Log "Log"
#define Tloat_OperatorName_Log10 "Log10"
#define Tloat_OperatorName_Sqrt "Sqrt"
#define Tloat_OperatorName_Rsqrt "Rsqrt"
#define Tloat_OperatorName_Square "Square"
#define Tloat_OperatorName_Cbrt "Cbrt"

/**
 * @brief Operator name strings for comparison and logic.
 * @ingroup tloat_core_abi
 */
// --------------------------- Comparison & Logic ---------------------------
#define Tloat_OperatorName_Eq "Eq"
#define Tloat_OperatorName_Ne "Ne"
#define Tloat_OperatorName_Lt "Lt"
#define Tloat_OperatorName_Le "Le"
#define Tloat_OperatorName_Gt "Gt"
#define Tloat_OperatorName_Ge "Ge"

#define Tloat_OperatorName_And "And"
#define Tloat_OperatorName_Or "Or"
#define Tloat_OperatorName_Xor "Xor"
#define Tloat_OperatorName_Not "Not"

/**
 * @brief Operator name strings for reductions.
 * @ingroup tloat_core_abi
 */
// --------------------------- Reduction ---------------------------
#define Tloat_OperatorName_Sum "Sum"
#define Tloat_OperatorName_Mean "Mean"
#define Tloat_OperatorName_Max "Max"
#define Tloat_OperatorName_Min "Min"
#define Tloat_OperatorName_Prod "Prod"
#define Tloat_OperatorName_Argmax "Argmax"
#define Tloat_OperatorName_Argmin "Argmin"

/**
 * @brief Operator name strings for shape, memory and view ops.
 * @ingroup tloat_core_abi
 */
// --------------------------- Shape / Memory / View ---------------------------
#define Tloat_OperatorName_Reshape "Reshape"
#define Tloat_OperatorName_View "View"
#define Tloat_OperatorName_Permute "Permute"
#define Tloat_OperatorName_Transpose "Transpose"
#define Tloat_OperatorName_Squeeze "Squeeze"
#define Tloat_OperatorName_Unsqueeze "Unsqueeze"
#define Tloat_OperatorName_Flatten "Flatten"
#define Tloat_OperatorName_Expand "Expand"
#define Tloat_OperatorName_BroadcastTo "BroadcastTo"
#define Tloat_OperatorName_Contiguous "Contiguous"

#define Tloat_OperatorName_Cat "Cat"
#define Tloat_OperatorName_Stack "Stack"
#define Tloat_OperatorName_Split "Split"
#define Tloat_OperatorName_Chunk "Chunk"
#define Tloat_OperatorName_Select "Select"
#define Tloat_OperatorName_Slice "Slice"

/**
 * @brief Operator name strings for linear algebra.
 * @ingroup tloat_core_abi
 */
// --------------------------- Linear Algebra ---------------------------
#define Tloat_OperatorName_Matmul "Matmul"
#define Tloat_OperatorName_Bmm "Bmm"
#define Tloat_OperatorName_Dot "Dot"
#define Tloat_OperatorName_TriangularSolve "TriangularSolve"
#define Tloat_OperatorName_Inv "Inv"
#define Tloat_OperatorName_TransposeMatmul "TransposeMatmul"

/**
 * @brief Operator name strings for activation functions.
 * @ingroup tloat_core_abi
 */
// --------------------------- Activation ---------------------------
#define Tloat_OperatorName_Relu "Relu"
#define Tloat_OperatorName_Gelu "Gelu"
#define Tloat_OperatorName_Silu "Silu"
#define Tloat_OperatorName_Swish "Swish"
#define Tloat_OperatorName_Tanh "Tanh"
#define Tloat_OperatorName_Sigmoid "Sigmoid"
#define Tloat_OperatorName_Softplus "Softplus"
#define Tloat_OperatorName_Softmax "Softmax"
#define Tloat_OperatorName_LogSoftmax "LogSoftmax"

/**
 * @brief Operator name strings for NN, loss and normalization ops.
 * @ingroup tloat_core_abi
 */
// --------------------- NN / Loss / Normalization ---------------------
#define Tloat_OperatorName_Conv2d "Conv2d"
#define Tloat_OperatorName_ConvTranspose2d "ConvTranspose2d"
#define Tloat_OperatorName_MaxPool2d "MaxPool2d"
#define Tloat_OperatorName_AvgPool2d "AvgPool2d"

#define Tloat_OperatorName_BatchNorm "BatchNorm"
#define Tloat_OperatorName_LayerNorm "LayerNorm"
#define Tloat_OperatorName_RmsNorm "RmsNorm"

#define Tloat_OperatorName_Dropout "Dropout"
#define Tloat_OperatorName_Embedding "Embedding"

#define Tloat_OperatorName_CrossEntropy "CrossEntropy"
#define Tloat_OperatorName_MseLoss "MseLoss"
#define Tloat_OperatorName_L1Loss "L1Loss"

/**
 * @brief Operator name strings for random sampling.
 * @ingroup tloat_core_abi
 */
// --------------------------- Random ---------------------------
#define Tloat_OperatorName_Randn "Randn"
#define Tloat_OperatorName_Rand "Rand"
#define Tloat_OperatorName_Randint "Randint"
#define Tloat_OperatorName_Bernoulli "Bernoulli"

/**
 * @brief Allocator and registry hint name strings.
 * @ingroup tloat_core_abi
 */
// ------------------- Allocator / Registry hint strings -------------------
#define Tloat_AllocatorName_Default "DefaultAllocator"
#define Tloat_AllocatorName_Managed "ManagedAllocator"
#define Tloat_AllocatorName_External "ExternalAllocator"

/**
 * @brief Graph attribute key strings.
 * @ingroup tloat_core_abi
 */
// ----------------------- Graph / Attribute Keys -----------------------
#define Tloat_AttrKey_Dtype "dtype"
#define Tloat_AttrKey_Axis "axis"
#define Tloat_AttrKey_Dim "dim"
#define Tloat_AttrKey_Shape "shape"
#define Tloat_AttrKey_Stride "stride"
#define Tloat_AttrKey_Padding "padding"
#define Tloat_AttrKey_Strides "strides"
#define Tloat_AttrKey_KernelSize "kernel_size"
#define Tloat_AttrKey_Dilation "dilation"
#define Tloat_AttrKey_Groups "groups"
#define Tloat_AttrKey_Inplace "inplace"
#define Tloat_AttrKey_Training "training"


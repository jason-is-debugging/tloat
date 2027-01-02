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

#include "tloat/cpp/core_bridge/constants.h"

namespace tloat {

/** @defgroup tloat_cpp_frontend C++ frontend
 *  @brief Public C++ frontend API of Tloat.
 */

/** @brief Frontend specification layer over @c tloat::core_bridge constants.
 *  @ingroup tloat_cpp_frontend
 *  @details Layered mapping:
 *  @c core/constants.h (C macros)
 *    -> @c tloat::core_bridge (typed C++ constants)
 *    -> @c tloat::spec (user-facing frontend spec aliases).
 *
 *  Each layer owns its own spelling and types. Frontend implementation uses
 *  @c tloat::spec names rather than reaching into core macros directly.
 */
namespace spec {

using CoreVersionT = core_bridge::CoreVersionT;
using NameView = core_bridge::NameView;

inline constexpr CoreVersionT CoreVersion = core_bridge::core_version;

namespace device {
inline constexpr NameView CPU = core_bridge::device::CPU;
inline constexpr NameView GPU = core_bridge::device::GPU;
inline constexpr NameView Vectorize = core_bridge::device::Vectorize;
inline constexpr NameView CUDA = core_bridge::device::CUDA;
inline constexpr NameView ROCM = core_bridge::device::ROCM;
inline constexpr NameView Metal = core_bridge::device::Metal;
inline constexpr NameView WebGPU = core_bridge::device::WebGPU;
inline constexpr NameView OpenCL = core_bridge::device::OpenCL;
inline constexpr NameView OneAPI = core_bridge::device::OneAPI;
} // namespace device

namespace dtype {
inline constexpr NameView Float32 = core_bridge::dtype::Float32;
inline constexpr NameView Float64 = core_bridge::dtype::Float64;
inline constexpr NameView Float16 = core_bridge::dtype::Float16;
inline constexpr NameView BFloat16 = core_bridge::dtype::BFloat16;
inline constexpr NameView Int8 = core_bridge::dtype::Int8;
inline constexpr NameView Int16 = core_bridge::dtype::Int16;
inline constexpr NameView Int32 = core_bridge::dtype::Int32;
inline constexpr NameView Int64 = core_bridge::dtype::Int64;
inline constexpr NameView UInt8 = core_bridge::dtype::UInt8;
inline constexpr NameView UInt16 = core_bridge::dtype::UInt16;
inline constexpr NameView UInt32 = core_bridge::dtype::UInt32;
inline constexpr NameView UInt64 = core_bridge::dtype::UInt64;
inline constexpr NameView Bool = core_bridge::dtype::Bool;
} // namespace dtype

namespace op {
inline constexpr NameView Add = core_bridge::op::Add;
inline constexpr NameView Sub = core_bridge::op::Sub;
inline constexpr NameView Mul = core_bridge::op::Mul;
inline constexpr NameView Div = core_bridge::op::Div;
inline constexpr NameView Mod = core_bridge::op::Mod;
inline constexpr NameView Pow = core_bridge::op::Pow;
inline constexpr NameView AddInplace = core_bridge::op::AddInplace;
inline constexpr NameView SubInplace = core_bridge::op::SubInplace;
inline constexpr NameView MulInplace = core_bridge::op::MulInplace;
inline constexpr NameView DivInplace = core_bridge::op::DivInplace;
inline constexpr NameView Neg = core_bridge::op::Neg;
inline constexpr NameView Abs = core_bridge::op::Abs;
inline constexpr NameView Sign = core_bridge::op::Sign;

inline constexpr NameView Sin = core_bridge::op::Sin;
inline constexpr NameView Cos = core_bridge::op::Cos;
inline constexpr NameView Tan = core_bridge::op::Tan;
inline constexpr NameView Asin = core_bridge::op::Asin;
inline constexpr NameView Acos = core_bridge::op::Acos;
inline constexpr NameView Atan = core_bridge::op::Atan;
inline constexpr NameView Exp = core_bridge::op::Exp;
inline constexpr NameView Log = core_bridge::op::Log;
inline constexpr NameView Log10 = core_bridge::op::Log10;
inline constexpr NameView Sqrt = core_bridge::op::Sqrt;
inline constexpr NameView Rsqrt = core_bridge::op::Rsqrt;
inline constexpr NameView Square = core_bridge::op::Square;
inline constexpr NameView Cbrt = core_bridge::op::Cbrt;

inline constexpr NameView Eq = core_bridge::op::Eq;
inline constexpr NameView Ne = core_bridge::op::Ne;
inline constexpr NameView Lt = core_bridge::op::Lt;
inline constexpr NameView Le = core_bridge::op::Le;
inline constexpr NameView Gt = core_bridge::op::Gt;
inline constexpr NameView Ge = core_bridge::op::Ge;
inline constexpr NameView And = core_bridge::op::And;
inline constexpr NameView Or = core_bridge::op::Or;
inline constexpr NameView Xor = core_bridge::op::Xor;
inline constexpr NameView Not = core_bridge::op::Not;

inline constexpr NameView Sum = core_bridge::op::Sum;
inline constexpr NameView Mean = core_bridge::op::Mean;
inline constexpr NameView Max = core_bridge::op::Max;
inline constexpr NameView Min = core_bridge::op::Min;
inline constexpr NameView Prod = core_bridge::op::Prod;
inline constexpr NameView Argmax = core_bridge::op::Argmax;
inline constexpr NameView Argmin = core_bridge::op::Argmin;

inline constexpr NameView Reshape = core_bridge::op::Reshape;
inline constexpr NameView View = core_bridge::op::View;
inline constexpr NameView Permute = core_bridge::op::Permute;
inline constexpr NameView Transpose = core_bridge::op::Transpose;
inline constexpr NameView Squeeze = core_bridge::op::Squeeze;
inline constexpr NameView Unsqueeze = core_bridge::op::Unsqueeze;
inline constexpr NameView Flatten = core_bridge::op::Flatten;
inline constexpr NameView Expand = core_bridge::op::Expand;
inline constexpr NameView BroadcastTo = core_bridge::op::BroadcastTo;
inline constexpr NameView Contiguous = core_bridge::op::Contiguous;
inline constexpr NameView Cat = core_bridge::op::Cat;
inline constexpr NameView Stack = core_bridge::op::Stack;
inline constexpr NameView Split = core_bridge::op::Split;
inline constexpr NameView Chunk = core_bridge::op::Chunk;
inline constexpr NameView Select = core_bridge::op::Select;
inline constexpr NameView Slice = core_bridge::op::Slice;

inline constexpr NameView Matmul = core_bridge::op::Matmul;
inline constexpr NameView Bmm = core_bridge::op::Bmm;
inline constexpr NameView Dot = core_bridge::op::Dot;
inline constexpr NameView TriangularSolve = core_bridge::op::TriangularSolve;
inline constexpr NameView Inv = core_bridge::op::Inv;
inline constexpr NameView TransposeMatmul = core_bridge::op::TransposeMatmul;

inline constexpr NameView Relu = core_bridge::op::Relu;
inline constexpr NameView Gelu = core_bridge::op::Gelu;
inline constexpr NameView Silu = core_bridge::op::Silu;
inline constexpr NameView Swish = core_bridge::op::Swish;
inline constexpr NameView Tanh = core_bridge::op::Tanh;
inline constexpr NameView Sigmoid = core_bridge::op::Sigmoid;
inline constexpr NameView Softplus = core_bridge::op::Softplus;
inline constexpr NameView Softmax = core_bridge::op::Softmax;
inline constexpr NameView LogSoftmax = core_bridge::op::LogSoftmax;

inline constexpr NameView Conv2d = core_bridge::op::Conv2d;
inline constexpr NameView ConvTranspose2d = core_bridge::op::ConvTranspose2d;
inline constexpr NameView MaxPool2d = core_bridge::op::MaxPool2d;
inline constexpr NameView AvgPool2d = core_bridge::op::AvgPool2d;
inline constexpr NameView BatchNorm = core_bridge::op::BatchNorm;
inline constexpr NameView LayerNorm = core_bridge::op::LayerNorm;
inline constexpr NameView RmsNorm = core_bridge::op::RmsNorm;
inline constexpr NameView Dropout = core_bridge::op::Dropout;
inline constexpr NameView Embedding = core_bridge::op::Embedding;
inline constexpr NameView CrossEntropy = core_bridge::op::CrossEntropy;
inline constexpr NameView MseLoss = core_bridge::op::MseLoss;
inline constexpr NameView L1Loss = core_bridge::op::L1Loss;

inline constexpr NameView Randn = core_bridge::op::Randn;
inline constexpr NameView Rand = core_bridge::op::Rand;
inline constexpr NameView Randint = core_bridge::op::Randint;
inline constexpr NameView Bernoulli = core_bridge::op::Bernoulli;
} // namespace op

namespace allocator {
inline constexpr NameView Default = core_bridge::allocator::Default;
inline constexpr NameView Managed = core_bridge::allocator::Managed;
inline constexpr NameView External = core_bridge::allocator::External;
} // namespace allocator

namespace attr {
inline constexpr NameView Dtype = core_bridge::attr::Dtype;
inline constexpr NameView Axis = core_bridge::attr::Axis;
inline constexpr NameView Dim = core_bridge::attr::Dim;
inline constexpr NameView Shape = core_bridge::attr::Shape;
inline constexpr NameView Stride = core_bridge::attr::Stride;
inline constexpr NameView Padding = core_bridge::attr::Padding;
inline constexpr NameView Strides = core_bridge::attr::Strides;
inline constexpr NameView KernelSize = core_bridge::attr::KernelSize;
inline constexpr NameView Dilation = core_bridge::attr::Dilation;
inline constexpr NameView Groups = core_bridge::attr::Groups;
inline constexpr NameView Inplace = core_bridge::attr::Inplace;
inline constexpr NameView Training = core_bridge::attr::Training;
} // namespace attr

} // namespace spec

} // namespace tloat

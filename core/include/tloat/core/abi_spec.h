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
//

#pragma once
#include <stdint.h>

#if defined(TLOAT_CORE_STATIC)
#define TloatM_Core_Abi
#elif defined(_WIN32)
#if defined(TLOAT_CORE_EXPORTS)
#define TloatM_Core_Abi __declspec(dllexport)
#else
#define TloatM_Core_Abi __declspec(dllimport)
#endif
#elif defined(__GNUC__) || defined(__clang__)
#define TloatM_Core_Abi __attribute__((visibility("default")))
#else
#define TloatM_Core_Abi
#endif

/** @brief Capacity of the core diagnostic message buffer.
 *  @ingroup tloat_core_abi
 *  @details Value 1024; stores the string returned by get_message().
 */
#define TLOAT_RETURN_MESSAGE_BUFFER_SIZE 1024


#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Retrieve the diagnostic message for the most recent core ABI error.
 * @ingroup tloat_core_abi
 * @details The message length is 1 - 1024(including '\0'), with
 * @c TLOAT_RETURN_MESSAGE_BUFFER_SIZE = 1024. Read it after a failed call that reports
 * an error through @c Tloat_ReturnCodeT.
 * @return Pointer to the core-internal diagnostic string;
  DO NOT FREE IT, Do Not Free It.
 * @warning No thread-safety guarantee is provided for this buffer.
 * @see Tloat_ReturnCodeT
 */
TloatM_Core_Abi const char* t_abi_get_message(void);

/**
 * @defgroup tloat_core_abi Core C ABI
 * @brief C ABI layer of Tloat: opaque handles, return codes and diagnostics.
 * @details Public symbols in the @c tloat/core headers. Errors are
 * reported as @c Tloat_ReturnCodeT and the diagnostic string published by
 * get_message(). Handles are opaque @c Tloat_* types managed through core
 * retain/release and destroy functions; C ABI functions do not throw
 * exceptions.
 */
/**
 * @brief Return code type for all core C ABI functions.
 * @ingroup tloat_core_abi
 * @details Zero (@c Tloat_Success) means success; negative values identify
 * error segments: general (-1..), tensor (-100..), device (-200..),
 * kernel (-300..), graph (-400..), file (-500..) and
 * autograd/graph lifecycle (-600..-). Inspect get_message() for details.
 * @see get_message()
 */
typedef int32_t Tloat_ReturnCodeT;

#define Tloat_Success                       ((Tloat_ReturnCodeT)0)

#define Tloat_Error_Unknown                 ((Tloat_ReturnCodeT)-1)
#define Tloat_Error_InvalidArgument         ((Tloat_ReturnCodeT)-2)
#define Tloat_Error_OutOfMemory             ((Tloat_ReturnCodeT)-3)
#define Tloat_Error_NotSupported            ((Tloat_ReturnCodeT)-4)
#define Tloat_Error_NotImplemented          ((Tloat_ReturnCodeT)-5)
#define Tloat_Error_Timeout                 ((Tloat_ReturnCodeT)-6)
#define Tloat_Error_Internal                ((Tloat_ReturnCodeT)-7)
#define Tloat_Error_ResourceReleased        ((Tloat_ReturnCodeT)-8)
#define Tloat_Error_NotFound                ((Tloat_ReturnCodeT)-9)
#define Tloat_Error_OutOfBound              ((Tloat_ReturnCodeT)-10)
#define Tloat_Error_AllocationFailed        ((Tloat_ReturnCodeT)-11)
#define Tloat_Error_Nullptr                 ((Tloat_ReturnCodeT)-12)
#define Tloat_Error_InputInvalid            ((Tloat_ReturnCodeT)-13)

#define Tloat_Error_TensorShapeMismatch     ((Tloat_ReturnCodeT)-100)
#define Tloat_Error_TensorDtypeMismatch     ((Tloat_ReturnCodeT)-101)
#define Tloat_Error_TensorDeviceMismatch    ((Tloat_ReturnCodeT)-102)
#define Tloat_Error_TensorLayoutMismatch    ((Tloat_ReturnCodeT)-103)
#define Tloat_Error_TensorNoStorage         ((Tloat_ReturnCodeT)-104)
#define Tloat_Error_TensorInvalidDim        ((Tloat_ReturnCodeT)-105)

#define Tloat_Error_DeviceNotFound          ((Tloat_ReturnCodeT)-200)
#define Tloat_Error_DeviceInitFailed        ((Tloat_ReturnCodeT)-201)
#define Tloat_Error_DeviceContextLost       ((Tloat_ReturnCodeT)-202)
#define Tloat_Error_DriverError             ((Tloat_ReturnCodeT)-203)
#define Tloat_Error_StreamSyncFailed        ((Tloat_ReturnCodeT)-204)

#define Tloat_Error_KernelExecuteFailed     ((Tloat_ReturnCodeT)-300)
#define Tloat_Error_KernelNotFound          ((Tloat_ReturnCodeT)-301)
#define Tloat_Error_NumericError            ((Tloat_ReturnCodeT)-302)
#define Tloat_Error_BackwardFailed          ((Tloat_ReturnCodeT)-303)

#define Tloat_Error_GraphBuildFailed        ((Tloat_ReturnCodeT)-400)
#define Tloat_Error_CompileFailed           ((Tloat_ReturnCodeT)-401)
#define Tloat_Error_GraphRunFailed          ((Tloat_ReturnCodeT)-402)
#define Tloat_Error_ShapeInferFailed        ((Tloat_ReturnCodeT)-403)
#define Tloat_Error_Unevaluated             ((Tloat_ReturnCodeT)-404)

#define Tloat_Error_FileOpenFailed          ((Tloat_ReturnCodeT)-500)
#define Tloat_Error_InvalidFileFormat       ((Tloat_ReturnCodeT)-501)
#define Tloat_Error_DeserializeFailed       ((Tloat_ReturnCodeT)-502)
#define Tloat_Error_SerializeFailed         ((Tloat_ReturnCodeT)-503)
#define Tloat_Error_WeightKeyNotFound       ((Tloat_ReturnCodeT)-504)

#define Tloat_Error_NoGrad                  ((Tloat_ReturnCodeT)-600)
#define Tloat_Error_GraphReleased           ((Tloat_ReturnCodeT)-601)

#ifdef __cplusplus
}
#endif
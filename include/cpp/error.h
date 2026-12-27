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

#include <stdexcept>

#include "core/abi_spec.h"

namespace tloat {
/** @defgroup tloat_cpp_frontend C++ frontend
 *  @brief Public C++ frontend API of Tloat.
 */

/** @brief Exception reported by the C++ frontend when a core ABI call fails.
 *  @ingroup tloat_cpp_frontend
 *  @details The C++ frontend translates C ABI status codes into exceptions
 *  derived from std::runtime_error. `code()` exposes the raw
 *  Tloat_ReturnCodeT returned by core, while `what()` combines the call
 *  context with the diagnostic string published by core via get_message().
 *  The diagnostic message is snapshotted at construction; later core calls
 *  do not change the message of an existing Error. The core ABI layer itself
 *  reports failures through return codes rather than throwing.
 *  @note Holds only the status code and the std::runtime_error message;
 *  no core handle is retained or released.
 */
class Error : public std::runtime_error {
public:
    /** @brief Construct an error snapshot from a core status code and context.
     *  @param[in] code Raw Tloat_ReturnCodeT returned by the failing ABI call.
     *  @param[in] context (in-borrowed) Context string prefixed to `what()`;
     *  copied into the runtime_error message at construction, not retained.
     *  @pre @p context != nullptr (passed directly to std::string).
     *  @post `code()` returns `code`; `what()` is
     *  `"<context>: " + get_message()` captured at construction
     *  (`src/cpp/error.cpp:26-28`).
     *  @throws std::bad_alloc When constructing the message string fails.
     *  @see throw_abi_error, check_abi
     */
    Error(Tloat_ReturnCodeT code, const char* context);

    /** @brief Return the raw core status code carried by this error.
     *  @return The Tloat_ReturnCodeT passed to the constructor; no core call
     *  is made and no handle lifetime is involved.
     */
    [[nodiscard]] Tloat_ReturnCodeT code() const noexcept;

private:
    Tloat_ReturnCodeT code_;
};

namespace core_bridge {

/** @brief Throw a tloat::Error carrying `code` and `context`.
 *  @ingroup tloat_cpp_core_bridge
 *  @param[in] code Raw Tloat_ReturnCodeT returned by the failing ABI call.
 *  @param[in] context (in-borrowed) Context string passed to tloat::Error;
 *  copied into the exception message, not retained.
 *  @pre @p context != nullptr (passed directly to tloat::Error).
 *  @throws tloat::Error Always, with the supplied `code` and a `what()`
 *  message snapshotted at construction (`src/cpp/error.cpp:36-38`,
 *  `src/cpp/error.cpp:26-28`).
 *  @see check_abi, tloat::Error
 */
[[noreturn]] void throw_abi_error(Tloat_ReturnCodeT code, const char* context);

/** @brief Convert a non-success core status code into tloat::Error.
 *  @ingroup tloat_cpp_core_bridge
 *  @details Bridge helper used after a C ABI call to cross the C/C++ error
 *  boundary: core signals failure via Tloat_ReturnCodeT, and this helper
 *  raises the frontend exception type.
 *  @param[in] code Raw Tloat_ReturnCodeT returned by the ABI call.
 *  @param[in] context (in-borrowed) Context string forwarded to
 *  throw_abi_error; copied into the exception message, not retained.
 *  @pre @p context != nullptr when `code != Tloat_Success`.
 *  @throws tloat::Error When `code != Tloat_Success`, via throw_abi_error
 *  (`include/cpp/error.h:45-48`, `src/cpp/error.cpp:36-38`).
 *  @see throw_abi_error, tloat::Error
 */
inline void check_abi(const Tloat_ReturnCodeT code, const char* context) {
    if (code != Tloat_Success) {
        throw_abi_error(code, context);
    }
}

} // namespace core_bridge
} // namespace tloat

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


// Internal white-box helpers used by core/tests. Export them from both the
// static and shared core builds so unit tests can link against internal C++
// helpers regardless of TLOAT_BUILD_SHARED_LIBS.
#if defined(_WIN32) && !defined(TLOAT_CORE_STATIC)
#if defined(TLOAT_CORE_EXPORTS)
#define TloatM_Core_Internal_Export __declspec(dllexport)
#else
#define TloatM_Core_Internal_Export __declspec(dllimport)
#endif
#elif defined(__GNUC__) || defined(__clang__)
#define TloatM_Core_Internal_Export __attribute__((visibility("default")))
#else
#define TloatM_Core_Internal_Export
#endif
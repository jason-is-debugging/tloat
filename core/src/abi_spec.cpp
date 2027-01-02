// copyright (c) 2026-2026 contributors of tloat(https://github.com/jason-is-debugging/tloat)
//
// licensed under the apache license, version 2.0 (the "license");
// you may not use this file except in compliance with the license.
// you may obtain a copy of the license at
//
//    https://www.apache.org/licenses/license-2.0
//
// unless required by applicable law or agreed to in writing, software
// distributed under the license is distributed on an "as is" basis,
// without warranties or conditions of any kind, either express or implied.
// see the license for the specific language governing permissions and
// limitations under the license.
//
// contributors:
// jason shen (jason.shen.gm@gmail.com) (https://github.com/jason-is-debugging)
//

#include "tloat/core/abi_spec.h"

#include "internal/include/states.h"

const char* t_abi_get_message() {
    return tloat::core::States::get_message();
}

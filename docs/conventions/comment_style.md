# Comment Style

TLOAT uses one comment style for all C, C++, CMake, Python and YAML files.
Keep comments short. Explain why, not what the code already says.

## License header

Every new source file starts with the Apache-2.0 header from
`dev/copyright.md` (comment syntax adapted to the file type).
Existing headers stay as they are.

```cpp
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
```

For CMake, Python and YAML, use `#` instead of `//`. Keep the same text.

## Public API comments (Doxygen)

Public headers in `core/include/` and `cpp/include/` use `///` or `/** ... */`
with `@brief`, `@param`, `@return`, `@pre`, `@post`, `@note`, `@warning`.

- Document contract: ownership, lifetime, error codes, thread safety.
- Do not repeat the function name or restate the implementation.
- Internal headers under `src/internal/` use plain `//` comments only.

## Inline comments

- Use `//` for line and block comments. Avoid `/* ... */` inside functions.
- One space after `//`. Start with a capital letter; no trailing period for
  short phrases.
- Put the comment above the code it explains, not at the end of the line,
  unless it is a one-word label.
- Do not comment out dead code; delete it.

```cpp
// Storage uses element offsets, not byte offsets.
const auto byte_offset = (tensor.offset + offset) * element_size;
```

## Section banners

Use simple `# ==== Section name ====` markers in CMake and long config files.
Do not use ASCII art boxes or decorative separators.

## TODOs

Use `// TODO(owner): what is missing and why it matters`.
Never commit a TODO without an owner or a concrete condition.

## Formatting

Follow `.clang-format` (LLVM base, 4 spaces, 80 columns). Comments wrap at
the same column limit. Run `clang-format -i` on changed C/C++ files.

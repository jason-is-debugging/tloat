# Public Header Documentation Style & API Contract Guide

This guide defines the documentation style and API vocabulary for Tloat's
public headers. Headers in `include/` are the single source of truth; generated
HTML and review sheets are derived artifacts. Every documented claim must be
traceable to the source (`path:line` in implementation or tests). Do not
document speculative behavior.

## 1. Layers and boundaries

`CMakeLists.txt:3-4` describes Tloat as "C ABI Core + C++ Frontend":
`src/core` builds `tloat_core` (`CMakeLists.txt:31`), `src/cpp` builds
`tloat_cpp_frontend` when `TLOAT_BUILD_CPP_FRONTEND` is ON
(`CMakeLists.txt:12,34-36`).

- **C ABI layer (`@defgroup tloat_core_abi`)** — `include/core/*.h`.
  These headers are C11-consumable: no C++ namespaces, `constexpr`, `inline`,
  or C++ standard headers. Errors are reported as `Tloat_ReturnCodeT`
  (`include/core/abi_spec.h:78`) together with a diagnostic string published by
  `get_message()` (`include/core/abi_spec.h:58`,
  `src/core/abi_spec.cpp:23-24`, `src/core/internal/include/states.h:31-45`,
  `src/core/internal/include/utils/error.h:34`). The message length is
  1..1024 including `'\0'` (`include/core/abi_spec.h:40,52`,
  `TLOAT_RETURN_MESSAGE_BUFFER_SIZE = 1024` at
  `include/core/abi_spec.h:40`). Use the terms `Tloat_ReturnCodeT`,
  `Tloat_Success`, `Tloat_Error_*`, the `set_error`/`get_message` diagnostic
  channel, opaque C handles (`Tloat_*`), and core retain/release semantics.
  Do not describe C ABI functions as throwing exceptions, and do not claim
  thread-safety for the diagnostic buffer
  (`include/core/abi_spec.h:56`).
- **C++ frontend layer (`@defgroup tloat_cpp_frontend`)** — `include/cpp/*.h`.
  Errors are reported as `tloat::Error` derived from `std::runtime_error`
  (`include/cpp/error.h:43`, `src/cpp/error.cpp:26-28`), carrying
  `code()` = raw `Tloat_ReturnCodeT` (`include/cpp/error.h:58`,
  `src/cpp/error.cpp:30-32`) and `what()` =
  `"<context>: " + get_message()` snapshotted at construction
  (`src/cpp/error.cpp:27`). Use the terms `tloat::Error`, `throw_abi_error`,
  `check_abi`, `tloat::Tensor`, `ElementTraits`, concepts, RAII.
  Actual bridge exception policies vary; see
  `dev/DocContractsApproved.md` for the per-API behavior.
- **C++ core bridge (`@defgroup tloat_cpp_core_bridge`)** —
  `include/cpp/core_bridge/*.h`, namespace `tloat::core_bridge`. This is the
  RAII translation layer between the two: for example,
  `ComputeNodeWrapper` owns one `Tloat_ComputeNode*` handle
  (`include/cpp/core_bridge/compute_node_wrapper.h:60-62`). Name the
  underlying C ABI call and express the boundary using the four ownership
  tags in Section 2.

`@file` is not used in existing headers. Do not add file-level groups that
conflict with symbol groups; use `@ingroup` at entity level.

## 2. Ownership vocabulary

Use exactly these four tags for pointer parameters (including `const T*`
outputs written through `T**`) and aliasing return values:

| Tag | Meaning |
| --- | --- |
| `in-borrowed` | Input read for the call; callee does not retain. |
| `out-retained-caller-owned` | Retained output; caller releases it. |
| `out-borrowed-view` | Aliases another object; keep the binding alive. |
| `in-out-mutable` | Caller-owned object modified in place by the call. |

Scalar or buffer output pointers (`int*`, `int64_t*`, `uint64_t*`, `char*`,
struct outputs) that write into caller-provided storage are
`in-out-mutable`. Do not invent synonyms ("borrowed", "owned", "caller owns",
"view" alone) or a fifth tag. Cite the exact retain/release evidence when
documenting ownership.

### Handle destruction map

| Handle type | Destroy function | Evidence |
| --- | --- | --- |
| `Tloat_ComputeNode` | `t_abi_graph_destroy_node` | `include/core/compute_graph_abi.h:118` |
| `Tloat_Tensor` | `t_abi_tensor_destroy` | `include/core/tensor_abi.h:112` |
| `Tloat_Storage` | `t_abi_storage_destroy` | `include/core/storage_abi.h:78` |
| `Tloat_Device` | `t_abi_device_destroy` | `include/core/device_abi.h:149` |
| `Tloat_Dispatcher` | `t_abi_dispatcher_destroy` | `include/core/dispatcher_abi.h:66` |
| `Tloat_TensorStride` | `t_abi_tensor_stride_destroy` | `include/core/tensor_stride_abi.h:58` |
| `Tloat_TensorShape` | `t_abi_tensor_shape_destroy` | `include/core/tensor_shape_abi.h:60` |

`Tloat_Operator`, `Tloat_OperatorMetadata`, `Tloat_DataTypeMetadata`,
`Tloat_DeviceTypeMetadata`, and `Tloat_DispatchKey` are not opaque handles
with destroy functions. `Tloat_Operator` is an opaque forward declaration
with no public definition (`include/core/operator_abi.h:39`,
`src/core/internal/include/operator_impl.h:26-35`).

## 3. Return-code segments

`typedef int Tloat_ReturnCodeT;` (`include/core/abi_spec.h:78`);
`Tloat_Success` = 0 (`include/core/abi_spec.h:80`). Segment boundaries and
macro names in `include/core/abi_spec.h:82-126`:

- General `-1..-13` (`abi_spec.h:82-94`): `Tloat_Error_Unknown` (-1),
  `Tloat_Error_InvalidArgument` (-2), `Tloat_Error_OutOfMemory` (-3),
  `Tloat_Error_NotSupported` (-4), `Tloat_Error_NotImplemented` (-5),
  `Tloat_Error_Timeout` (-6), `Tloat_Error_Internal` (-7),
  `Tloat_Error_ResourceReleased` (-8), `Tloat_Error_NotFound` (-9),
  `Tloat_Error_OutOfBound` (-10), `Tloat_Error_AllocationFailed` (-11),
  `Tloat_Error_Nullptr` (-12), `Tloat_Error_InputInvalid` (-13).
- Tensor `-100..-105` (`abi_spec.h:96-101`):
  `Tloat_Error_TensorShapeMismatch`, `Tloat_Error_TensorDtypeMismatch`,
  `Tloat_Error_TensorDeviceMismatch`, `Tloat_Error_TensorLayoutMismatch`,
  `Tloat_Error_TensorNoStorage`, `Tloat_Error_TensorInvalidDim`.
- Device `-200..-204` (`abi_spec.h:103-107`):
  `Tloat_Error_DeviceNotFound`, `Tloat_Error_DeviceInitFailed`,
  `Tloat_Error_DeviceContextLost`, `Tloat_Error_DriverError`,
  `Tloat_Error_StreamSyncFailed`.
- Kernel `-300..-303` (`abi_spec.h:109-112`):
  `Tloat_Error_KernelExecuteFailed`, `Tloat_Error_KernelNotFound`,
  `Tloat_Error_NumericError`, `Tloat_Error_BackwardFailed`.
- Graph `-400..-404` (`abi_spec.h:114-118`):
  `Tloat_Error_GraphBuildFailed`, `Tloat_Error_CompileFailed`,
  `Tloat_Error_GraphRunFailed`, `Tloat_Error_ShapeInferFailed`,
  `Tloat_Error_Unevaluated`.
- File `-500..-504` (`abi_spec.h:120-124`):
  `Tloat_Error_FileOpenFailed`, `Tloat_Error_InvalidFileFormat`,
  `Tloat_Error_DeserializeFailed`, `Tloat_Error_SerializeFailed`,
  `Tloat_Error_WeightKeyNotFound`.
- Autograd/graph lifecycle `-600..-601` (`abi_spec.h:126-127`):
  `Tloat_Error_NoGrad`, `Tloat_Error_GraphReleased`.

A `@return` line may list only `@c Tloat_Success` and those
`@c Tloat_Error_*` codes actually returned by the corresponding `.cpp`
function (`set_error(...)` + `return ...;` or a direct `return ...;` branch)
or asserted by a test (`dev/DocContractsApproved.md` records the verified
codes per API). Never list a code from the segment table speculatively, and
never write vacuous returns such as "Returns 0 on success, error otherwise".

## 4. Doxygen group structure and comment templates

| `@defgroup` | `@ingroup` scope | Definition anchor |
| --- | --- | --- |
| `tloat_core_abi` | Public symbols in `include/core/*.h` | `include/core/abi_spec.h:64-68` |
| `tloat_cpp_frontend` | `include/cpp/error.h`, `include/cpp/tensor.h` | `include/cpp/error.h:27-29` |
| `tloat_cpp_core_bridge` | `include/cpp/core_bridge/*.h` | `include/cpp/core_bridge/compute_node_wrapper.h:32-34` |

Each public symbol carries `@ingroup <one group>`. Cross-group references use
`@ref` or `@see` with the exact symbol name. Do not duplicate `@ingroup` on
a `@defgroup` block, and do not introduce a fourth group name.

Comment blocks use `/** ... */` immediately above the declaration. Preserve
existing `//` design-intent comments verbatim, or move their content into
`@details` / `@note` without information loss. Leave code, blank lines,
include order, and copyright headers untouched. Keep every line <= 80
columns (`.clang-format:29`, `ColumnLimit: 80`).

- **Group**: `@defgroup <name> <short title>` + `@brief` + `@details` for
  architectural boundaries.
- **C ABI function**:
  ```
  /** @brief <one sentence: responsibility, not signature restatement>
   *  @ingroup tloat_core_abi
   *  @details <design intent from existing // comments>
   *  @param[in] <name> (<ownership tag>) <constraint>
   *  @param[out] <name> (<ownership tag>) <constraint + destroy fn>
   *  @pre <null checks, ranges, node state, thread constraints>
   *  @post <state changes, invalidated pointers/handles>
   *  @return @c Tloat_Success or @c Tloat_Error_* (only evidenced codes)
   *  @note / @warning / @see <as needed>
   */
  ```
- **C++ class / template**:
  ```
  /** @brief <one sentence>
   *  @ingroup tloat_cpp_frontend | tloat_cpp_core_bridge
   *  @details <ownership, exception policy, design intent>
   *  @tparam <param> <constraint>
   *  @pre / @post / @note / @see <as needed>
   */
  ```
- **C++ method**:
  ```
  /** @brief <one sentence>
   *  @param[in] / @param[out] <name> (<ownership tag if pointer/handle>)
   *  @pre / @post
   *  @return <value semantics and lifetime>
   *  @throws tloat::Error <evidenced conditions>
   */
  ```
- **Concept / traits**: `@brief`, `@ingroup`, `@details` (semantics and
  extension mechanism), `@tparam`, and `@code ... @endcode` example when
  extension is documented. `ElementTraits<QF16>` in
  `include/cpp/tensor_traits.h:91-107` is the model.
- **Macro / typedef / constant**: `@brief`, `@ingroup`, `@details` (numeric
  value, segment, usage), no invented semantics. For `TLOAT_CORE_API`,
  document only the branch conditions in `include/core/abi_spec.h:22-35`.

Additional rules: do not expose internal STL containers, algorithms, or lock
implementations as public contract; do not fabricate return codes, thread-safety
guarantees, or ownership rules; do not modify code when documentation and
implementation conflict — report the conflict with `file:line` evidence and
record the observed behavior in `dev/DocContractsApproved.md`.
Diagnostics about implementation details belong in that developer notes file
or `dev/Architecture.md`, not in public header comments.

## 5. Regenerating documentation

`dev/Doxyfile` generates the public API reference from `include/`,
`README.md`, and `dev/Architecture.md` into `docs/html/index.html`. The
generated `docs/` directory is ignored by `.gitignore` and kept only as a
local build artifact.

```bash
doxygen /home/jason/CodeProject/tloat/dev/Doxyfile
```
# Developer Architecture Guide

@page developer_architecture Developer Architecture Guide

This page is for **maintainers and developers** of Tloat. It records the
internal architecture, the public-header documentation rules, verified
conflict rulings, and known implementation gaps that must NOT be copied into
public API headers. For
caller-facing usage, start at the [README mainpage](index.html) and the three
public API groups (`tloat_core_abi`, `tloat_cpp_frontend`,
`tloat_cpp_core_bridge`).

All line references below are relative to the repository root and were checked
against the current working tree.

## 1. Build layout: C++20 core behind a pure C11 ABI

- `CMakeLists.txt:1-6`: CMake >= 4.0, project `TLOAT` version 0.1.0,
  languages `C CXX`, `CMAKE_CXX_STANDARD 20`, description
  "Tloat ML Library: C ABI Core + C++ Frontend".
- `CMakeLists.txt:11-20`: options `TLOAT_BUILD_SHARED_LIBS` (ON),
  `TLOAT_BUILD_CPP_FRONTEND` (ON), `TLOAT_BUILD_TESTS` (OFF); when tests are
  enabled and `TLOAT_BUILD_SHARED_LIBS` was not explicitly defined, core is
  forced to static so tests run without an adjacent shared object.
- `src/core/CMakeLists.txt:2-27`: `tloat_core` compiles all
  `src/core/*.cpp` (C++20) and exports `include/core/*.h` as public headers;
  static builds define `TLOAT_CORE_STATIC` publicly.
- `src/cpp/CMakeLists.txt:2-38`: `tloat_cpp_frontend` compiles
  `src/cpp/` (recursive `.cpp` files), exports `include/cpp/*.h`, and links `tloat_core`
  publicly.
- `include/core/abi_spec.h:20-35`: `TLOAT_CORE_API` export branch conditions
  (`TLOAT_CORE_STATIC`, `_WIN32` + `TLOAT_CORE_EXPORTS`, GCC/Clang visibility).
- `include/core/*.h` (11 headers): C11-consumable — no C++ namespaces,
  `<cstdint>`/`constexpr`/`inline`, only `<stdint.h>`, `extern "C"` guards,
  typedefs, value structs, opaque handles and macros. `Tloat_CoreVersion = 1`
  and 127 `Tloat_*` name macros live in `include/core/constants.h:26-256`
  (see `dev/DocContractsApproved.md:70-75,290-292`, R8).
- `include/cpp/error.h:27`, `include/cpp/core_bridge/compute_node_wrapper.h:33`:
  the C++ namespace layer exists only under `include/cpp/` (`namespace tloat`,
  `namespace tloat::core_bridge`).

## 2. Internal object model: opaque handles and refcounts

No graph object exists. A "graph" is the conceptual DAG reachable from a sink
`Tloat_ComputeNode*` handle (`include/core/compute_graph_abi.h:32-58`,
`src/core/internal/include/compute_graph_impl.h:28-51`):

- `struct Tloat_ComputeNode_` holds `inputs` (one core-owned reference per
  input slot, so repeated inputs are legal), `outputs` (non-owning downstream
  links, no ownership cycle), `op_id` (`-1` for leaves), a
  `Tloat_Tensor tensor` value, `bool has_result`, and
  `std::atomic<std::size_t> ref_count{1}` counting caller handles and core
  input links (`compute_graph_impl.h:44-51`).
- `t_abi_graph_destroy_node` decrements `ref_count` and cascades release of
  reachable inputs at zero; intermediate handles can be released while a sink
  still reaches them (`include/core/compute_graph_abi.h:104-119`,
  `src/core/compute_graph_abi.cpp:58-78`).
- `struct Tloat_Storage_Block` owns the allocation (`pointer`, `size`,
  `alignment`, `device`, `std::atomic<int32_t> ref_count{1}`).
  `struct Tloat_Storage_` is a handle with `is_view`: an owning handle holds
  one `ref_count` via copy ctor `add_ref()` and releases via `release()`
  (`src/core/internal/include/storage_impl.h:36-131`), while a view created by
  `t_abi_storage_create_view` aliases the block without `add_ref()` —
  destroying the last owning handle leaves the view dangling
  (`include/core/storage_abi.h:144-160`,
  `dev/DocContractsApproved.md:10-25`, R1).
- `t_abi_tensor_create` copies `shape`/`stride` and takes its own shared
  block reference when `storage` is an owning handle
  (`src/core/tensor_abi.cpp:196`, `include/core/tensor_abi.h:62-93`).
- In-place metadata setters (`t_abi_tensor_set_dim`,
  `t_abi_tensor_set_stride`, `t_abi_tensor_set_offset`) do **not** revalidate;
  callers must call `t_abi_tensor_validate` explicitly
  (`include/core/tensor_abi.h:285-360`, `tests/core/tensor_abi_test.cpp:369-379`,
  R4).

### Handle destruction map

From `dev/DocContract.md:68-79` (cross-checked against `include/core/*.h`):

| Handle type | Destroy function | Evidence |
| --- | --- | --- |
| `Tloat_ComputeNode` | `t_abi_graph_destroy_node` | `include/core/compute_graph_abi.h:119` |
| `Tloat_Tensor` | `t_abi_tensor_destroy` | `include/core/tensor_abi.h:109` |
| `Tloat_Storage` | `t_abi_storage_destroy` | `include/core/storage_abi.h:78` |
| `Tloat_Device` | `t_abi_device_destroy` | `include/core/device_abi.h:148` |
| `Tloat_Dispatcher` | `t_abi_dispatcher_destroy` | `include/core/dispatcher_abi.h:66` |
| `Tloat_TensorStride` | `t_abi_tensor_stride_destroy` | `include/core/tensor_stride_abi.h:57` |
| `Tloat_TensorShape` | `t_abi_tensor_shape_destroy` | `include/core/tensor_shape_abi.h:57` |

`Tloat_Operator`, `Tloat_OperatorMetadata`, `Tloat_DataTypeMetadata`,
`Tloat_DeviceTypeMetadata`, `Tloat_DispatchKey` are not opaque handles with a
destroy function; `Tloat_Operator` is an opaque forward declaration with no
public definition (`dev/DocContract.md:79-80`, R5,
`include/core/operator_abi.h:35-38`).

## 3. Diagnostics and registries

- `get_message()` forwards to `tloat::core::States::get_message()`
  (`src/core/abi_spec.cpp:23-25`), backed by
  `inline static char return_message_buf_[1024]` in
  `src/core/internal/include/states.h:29-47` with `set_error` helper in
  `src/core/internal/include/utils/error.h:34-36`. Core ABI reports failure by
  `Tloat_ReturnCodeT` (`include/core/abi_spec.h:47,69-127`), never exceptions;
  no thread-safety guarantee is claimed (R2).
- `src/core/internal/include/registry/registry.h:38-49,75-89,110-160,250-260`:
  `Registry<Name, EntryName, EntryMetadata>` provides immediate
  `register_single` (first registration wins; duplicate emits `t_warn` and
  returns the original id), `register_single_force`, and deferred
  `pretend_register_single`/`register_static` via
  `TloatM_registry_static_register` macros; pending entries are materialized
  lazily on first query (`ensure_registered()` at `registry.h:147-159`).
- Builtin registrations (static init, lazy materialization):
  - 13 datatypes in `src/core/internal/src/registry/datatype_registration.cpp:29-149`
    (`Tloat_DTypeName_*` with `Tloat_CoreVersion` metadata, including `float16`
    / `bfloat16`, int8..int64, uint8..uint64, `bool`).
  - 3 device types in `src/core/internal/src/registry/device_registration.cpp:26-39`
    (`Tloat_DeviceName_CPU`, `Tloat_DeviceName_GPU`,
    `Tloat_DeviceName_Vectorize`); other `Tloat_DeviceName_*` macros in
    `constants.h` are compile-time literals, NOT proof of runtime registration
    (`dev/DocContractsApproved.md:290-292`).
  - 90 operators in `src/core/internal/src/registry/operator_registration.cpp:27-570`
    (all with `.version = Tloat_CoreVersion` and
    `.is_backward_supported = true`).
- `include/core/dispatcher_abi.h` declares `Tloat_DispatchKey`,
  `Tloat_OpKernelFn`, `Tloat_Dispatcher` and 5 functions, but there is **no**
  `src/core/dispatcher_abi.cpp` and no dispatcher tests
  (`dev/DocContractsApproved.md:234-240`).

## 4. Documentation rules: vocabulary, evidence, groups

Developer documentation: `dev/DocContract.md` (public-header style and API
contract guide) and `dev/DocContractsApproved.md` (verified ABI behavior and
decision notes). `include/core/abi_spec.h` semantics remain stable except for
the recorded 2026-12-26 pure-C conversion.

- **Evidence priority** (`dev/DocContractsApproved.md:3-6`):
  tests > `.cpp` implementation > `.h` declaration > existing `//` comments >
  inference. Every claim must be traceable to a source location (`path:line`);
  otherwise leave it undocumented and record it as a known gap.
- **Only four ownership labels** (`dev/DocContract.md:54-64`):
  `in-borrowed`, `out-retained-caller-owned`, `out-borrowed-view`,
  `in-out-mutable`. Never invent synonyms or a fifth label (R6).
- **`@return` evidence rule** (`dev/DocContract.md:114-120`): list only
  `Tloat_Success` and `Tloat_Error_*` codes actually returned in the
  corresponding `.cpp` (`set_error(...)` + `return ...;` or direct `return`
  branch) or asserted by a test.
- **Only three `@defgroup` names** (`dev/DocContract.md:122-140`):
  `tloat_core_abi` anchored in `include/core/abi_spec.h:60-68`,
  `tloat_cpp_frontend` anchored in `include/cpp/error.h:27-29`,
  `tloat_cpp_core_bridge` anchored in
  `include/cpp/core_bridge/compute_node_wrapper.h:32-34`. Use `@ingroup` at
  entity level, `@ref`/`@see` across groups; do not add file-level groups.
- **Style**: `/** ... */` immediately above declarations, no code/blank/include
  order/copyright changes, <= 80 columns (`.clang-format:29`,
  `dev/DocContract.md:144-148,203`).
- **Where `src/...cpp:line` evidence belongs**: in the maintainer fact tables
  (`dev/DocContractsApproved.md`) and on **this** developer page. Public
  headers should state caller-observable contracts (ownership, preconditions,
  evidenced return codes), not implementation line numbers or translation-unit
  internals such as "no destructor is implemented in this translation unit".

## 5. Conflict rulings R1–R11 (summary)

From `dev/DocContractsApproved.md`, Section 1; implementation and tests
define observed behavior where declarations or comments disagree:

| ID | Conflict and ruling | Evidence |
| --- | --- | --- |
| R1 | `Tloat_Storage` ownership across slices: `tensor` input of `t_abi_tensor_create` is `in-borrowed` with a separate shared block ref; `tensor` input of `t_abi_graph_add_tensor_node` is `in-borrowed`; `t_abi_graph_get_node_tensor` output is `out-borrowed-view`; `t_abi_storage_create_view` `dst` is `out-borrowed-view` with no `add_ref()` | `tensor_abi.cpp:196`, `storage_impl.h:59-62,119-131`, `dev/DocContractsApproved.md:10-25` |
| R2 | Older "thread-local" diagnostic string description vs actual `inline static char[1024]`; report only, claim no thread-safety | `include/core/abi_spec.h:56`, `states.h:29-47` |
| R3 | Caller no-cycle duty + active cycle detection returning `Tloat_Error_GraphBuildFailed` | `compute_graph_abi.h:126-127`, `compute_graph_abi.cpp:319-322` |
| R4 | Nonexistent `t_abi_tensor_validate`: revalidation only via `t_abi_tensor_validate` | `tensor_abi.h:122-123,141`, `tensor_abi.cpp:479-482`, `tensor_abi_test.cpp:369-379` |
| R5 | `Tloat_Operator` is an opaque forward declaration, not a constructible value struct | `operator_abi.h:28`, `operator_impl.h:26-35` |
| R6 | Adopting constructor transfers ownership; document as `in-out-mutable`, never a fifth label | `compute_node_wrapper.h:51-54`, `compute_node_wrapper.cpp:28-30` |
| R7 | C++ bridge exception-style split: `Error` thrown in `error.cpp`/`datatype.cpp`/`compute_node_wrapper.cpp`; `device.cpp`/`storage.cpp` use `-1`/`""` sentinels or `std::runtime_error`; document actual behavior | `src/cpp/error.cpp:26-38`, `src/cpp/core_bridge/device.cpp:26-71`, `storage.cpp:33-56` |
| R8 | `constants.h` belongs to `tloat_core_abi` and stays pure C11 with `Tloat_*` macros, no C++ namespace/`std::string_view` | `dev/DocContract.md:119,205`, `include/core/constants.h:20-32` |
| R9–R10 | Corrected path/line offsets: `include/core/stride_abi.h:31` (actual `include/core/tensor_stride_abi.h:31`); `include/cpp/tensor.h:62-69` (actual `include/cpp/tensor_traits.h:80-101`) | `dev/DocContractsApproved.md`, R9-R10 |
| R11 | `ComputeNodeWrapper::get_abi_handler_ptr()` returns `out-borrowed-view` alias; no retain, no destroy via pointer | `compute_node_wrapper.h:36`, `compute_node_wrapper.cpp:98-100` |

## 6. Known implementation gaps (never encode as facts)

`dev/DocContractsApproved.md`:

- **Dispatcher**: all 9 symbols in `include/core/dispatcher_abi.h` have no
  implementation or tests — only syntactic `@brief` is permitted, no
  `@pre`/`@post`/`@return`/ownership claims.
- **Empty bridge placeholders**: `include/cpp/core_bridge/{operator,
  tensor_data,tensor_shape,tensor_stride}.h` are include guards only, no
  `.cpp`; no symbols to document.
- **C++ frontend `Tensor<T>`**: all runtime `@pre`/`@post`/`@throws` and
  ownership of methods are not implemented — constructors are "Declared only"
  (`include/cpp/tensor.h:77-83`), `src/cpp/CMakeLists.txt:2-6` lists no
  `src/cpp/tensor*.cpp`, and `tests/cpp/test_main.cpp:3-5` is an empty `main`.
  Only declaration-level intent, `ElementTraits` mapping, concepts and
  `noexcept` where declared may be documented.
- **R2, R3, R4, R6, R7, R9-R11**: declaration/implementation divergences
  listed above; keep them in the decision notes and on this page, not as
  fabricated public guarantees.

## 7. Documentation generation workflow

Three complementary artifacts, each with one job:

1. **Source (`include/` (recursive `.h` headers)) = single truth**: the only place Doxygen
   comment blocks are authored. Edit comments here; never duplicate prose into
   generated files.
2. **Doxygen HTML = caller API reference**:
   ```bash
   doxygen dev/Doxyfile
   # or, from any cwd:
   doxygen /home/jason/CodeProject/tloat/dev/Doxyfile
   ```
   Config `dev/Doxyfile:10-47`: `INPUT` = `include/` + `README.md` +
   `dev/Architecture.md` (a distinct sidebar entry, not part of the three
   public `@defgroup` pages), `USE_MDFILE_AS_MAINPAGE = README.md`,
   `FILE_PATTERNS = *.h *.md`, `EXCLUDE_PATTERNS = */internal/*`,
   `EXTRACT_ALL = YES`, `WARN_IF_UNDOCUMENTED = YES`, `WARN_AS_ERROR = YES`,
   `HTML_COLORSTYLE = LIGHT`. Output `docs/html/index.html`; this page renders
   at `docs/html/developer_architecture.html` ("Developer Architecture Guide").

Do not edit `dev/DocContract.md` or `dev/DocContractsApproved.md` when
regenerating documentation; they are developer reference documents, not
generated output.

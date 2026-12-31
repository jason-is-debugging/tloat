# Verified ABI Behavior & Decision Notes

Companion to `dev/DocContract.md`. Records implementation-verified ABI and
C++ bridge behavior, resolved design conflicts, and known implementation gaps.
Evidence priority, highest first: tests > `.cpp` implementation > `.h`
declarations > existing `//` comments > inference. Each fact cites its
`path:line` evidence. Where a declaration or comment disagrees with the
implementation or tests, the implementation and tests define the observed
behavior; the divergence is recorded below rather than hidden.

## 1. Resolved behavior decisions (R1-R11)

**R1. `Tloat_Storage` ownership.**
`t_abi_tensor_create` takes `storage` as `in-borrowed`: the new tensor copies
`*storage`, and the copy constructor calls `add_ref()` on the owning block
(`src/core/tensor_abi.cpp:195`,
`src/core/internal/include/storage_impl.h:59-62,119-122`).
`t_abi_graph_add_tensor_node` takes `tensor` as `in-borrowed` and copies
`*tensor` into the node, which holds its own shared storage reference
(`src/core/compute_graph_abi.cpp:164`,
`src/core/internal/include/compute_graph_impl.h:40`).
`t_abi_graph_add_tensor_node` callers may destroy their own tensor handle
afterwards (`tests/core/tensor_abi_test.cpp:75-77`).
`t_abi_graph_get_node_tensor` returns `out-borrowed-view` bound to `node`
with no retain (`src/core/compute_graph_abi.cpp:229`).
`t_abi_storage_create_view` allocates a new `out-borrowed-view` handle with
`is_view=true` and no `add_ref()`, so destroying the last owning handle leaves
the view dangling (`src/core/storage_abi.cpp:163`,
`src/core/internal/include/storage_impl.h:119-131`,
`tests/core/storage_abi_test.cpp:192-213`).
`t_abi_graph_add_tensor_node` preserves a shared storage reference across
tensor handle destruction (`tests/core/compute_graph_abi_test.cpp:181-185`).

**R2. Diagnostic buffer is not thread-local.**
`include/core/abi_spec.h:52` says the message is returned for the most recent
core ABI error and `include/core/abi_spec.h:56` warns that no thread-safety
guarantee is provided. The implementation uses
`inline static char return_message_buf_[1024]`, not `thread_local`
(`src/core/internal/include/states.h:29-47`, set through
`src/core/internal/include/utils/error.h:34-36`). Do not claim thread-local
storage or concurrent diagnostic safety.

**R3. Cycle prevention: caller duty plus active detection.**
`include/core/compute_graph_abi.h:235-240` places no-cycle responsibility on
the caller; `t_abi_graph_set_node_inputs` also checks reachability via
`is_reachable` and returns `Tloat_Error_GraphBuildFailed` when replacement
inputs introduce a cycle
(`src/core/compute_graph_abi.cpp:319-323`). Document both the precondition
and the runtime return code.

**R4. Revalidation uses `t_abi_tensor_validate`.**
`include/core/tensor_abi.h:122-123,141` previously mentioned a
nonexistent revalidation function. The implemented function is `t_abi_tensor_validate`
(`include/core/tensor_abi.h:366`,
`src/core/tensor_abi.cpp:477-484`); the in-place setters
`t_abi_tensor_set_dim`, `t_abi_tensor_set_stride`, and
`t_abi_tensor_set_offset` do not revalidate, so callers must invoke
`t_abi_tensor_validate` explicitly
(`tests/core/tensor_abi_test.cpp:365-379`).

**R5. `Tloat_Operator` is opaque.**
`include/core/operator_abi.h:34-39` forward-declares
`typedef struct Tloat_Operator_ Tloat_Operator;` with no public definition;
`src/core/internal/include/operator_impl.h:26-35` holds the internal
definition. It is not a constructible value struct. The value structs with
destroy functions are `Tloat_OperatorMetadata`
(`include/core/operator_abi.h:48`), `Tloat_DataTypeMetadata`
(`include/core/datatype_abi.h:51`), `Tloat_DeviceTypeMetadata`
(`include/core/device_abi.h:33`), and `Tloat_DispatchKey`
(`include/core/dispatcher_abi.h:36`).

**R6. Handle adoption uses `in-out-mutable`.**
`ComputeNodeWrapper::ComputeNodeWrapper(Tloat_ComputeNode* node) noexcept`
adopts a raw caller handle without any retain/release call
(`include/cpp/core_bridge/compute_node_wrapper.h:68-76`,
`src/cpp/core_bridge/compute_node_wrapper.cpp:29-30`). Keep the existing
four-tag vocabulary and describe the adopted parameter as `in-out-mutable`:
ownership transfers to the wrapper and the caller must not destroy the handle
after construction.

**R7. C++ bridge exception policies differ by wrapper.**
`src/cpp/error.cpp:26-38`, `src/cpp/core_bridge/datatype.cpp:26-38`, and
`src/cpp/core_bridge/compute_node_wrapper.cpp` convert core failures into
`tloat::Error` through `check_abi` or direct throws. In contrast,
`src/cpp/core_bridge/device.cpp:34-71` returns `-1` or `""` sentinels and
`src/cpp/core_bridge/storage.cpp:30-56` throws `std::runtime_error`, not
`tloat::Error`. Document each wrapper's actual behavior; do not claim a
uniform exception policy across the bridge.

**R8. `constants.h` is pure C and belongs to `tloat_core_abi`.**
`include/core/constants.h:21-35` defines `Tloat_CoreVersion` (1) and C string
literal macros, with `@ingroup tloat_core_abi` and no C++ namespace or
`std::string_view`. C++ namespaces live only under `include/cpp/`
(`include/cpp/error.h:26`, `include/cpp/core_bridge/compute_node_wrapper.h:31`).

**R9. Correct path for stride destroy evidence.**
The earlier style guide cited `include/core/stride_abi.h:31`; the actual
header is `include/core/tensor_stride_abi.h:31,58`
(`t_abi_tensor_stride_destroy`).

**R10. Correct lines for the `ElementTraits<QF16>` example.**
The example appears at `include/cpp/tensor_traits.h:80-101` (Doxygen `@code`
block at `:95-101`), not `tensor.h:62-69`. Line 61 is `concept BitExactElement`,
and line 64 is inside that concept.

**R11. `ComputeNodeWrapper::get_abi_handler_ptr()` returns an alias.**
`src/cpp/core_bridge/compute_node_wrapper.cpp:99-101` returns `node_ptr_`
directly with no retain; callers must not destroy the returned pointer. The
wrapper retains ownership and releases the handle in `reset()` via
`ComputeNodeWrapper::reset()` calls `t_abi_graph_destroy_node`
(`src/cpp/core_bridge/compute_node_wrapper.cpp:107-111`).

## 2. Compute graph API (`include/core/compute_graph_abi.h`)

`Tloat_ComputeNode` is an opaque handle (`compute_graph_abi.h:58`); no graph
object exists. A "graph" is the DAG reachable from a sink handle. Node
`ref_count` counts caller handles and core-owned input links
(`src/core/internal/include/compute_graph_impl.h:43-52`). Sinks survive
destruction of intermediate caller handles
(`tests/core/compute_graph_abi_test.cpp:240-250`). Structural mutation must
not run concurrently with traversal of the same nodes
(`include/core/compute_graph_abi.h:51-53`).

Return codes below are taken from `src/core/compute_graph_abi.cpp` unless
noted; all functions also return `Tloat_Success` on success. Line numbers in
the `Codes` entries refer to `src/core/compute_graph_abi.cpp`.

| Symbol (header line)                       | Ownership and preconditions                                                                                                                                                                               | Codes                                                                                                                |
|--------------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------|
| `t_abi_graph_add_tensor_node` (`:76`)      | `tensor` `in-borrowed`; `out_node` `out-retained-caller-owned`; both non-null                                                                                                                             | `Nullptr` `:160`; `AllocationFailed` `:169`                                                                          |
| `t_abi_graph_add_node` (`:98`)             | `inputs` `in-borrowed` (one retain per slot); `out_node` `out-retained-caller-owned`; `out_node != nullptr`, `n_inputs >= 1`, `inputs != nullptr`, `inputs[i] != nullptr`, no cycle; rollback on failure  | `Nullptr` `:180,:96`; `InputInvalid` `:92,:101`; `AllocationFailed` `:187,:125`                                      |
| `t_abi_graph_destroy_node` (`:118`)        | `node` `in-out-mutable`; nullptr is a no-op (`:202`)                                                                                                                                                      | `Tloat_Success` only `:203`                                                                                          |
| `t_abi_graph_copy_node` (`:134`)           | `node` `in-borrowed`; `out_node` `out-retained-caller-owned`; both non-null; increments `ref_count` without copying body/tensor/storage                                                                   | `Nullptr` `:211`                                                                                                     |
| `t_abi_graph_get_node_tensor` (`:157`)     | `node` `in-borrowed`; `out_tensor` `out-borrowed-view`; operator nodes require `inputs.empty() \|\| has_result`                                                                                           | `Nullptr` `:223`; `Unevaluated` `:227`                                                                               |
| `t_abi_graph_get_node_op` (`:170`)         | `node` `in-borrowed`; `out_op_id` `in-out-mutable`; both non-null                                                                                                                                         | `Nullptr` `:238`                                                                                                     |
| `t_abi_graph_get_node_num_inputs` (`:182`) | `node` `in-borrowed`; `out_count` `in-out-mutable`; both non-null                                                                                                                                         | `Nullptr` `:249`                                                                                                     |
| `t_abi_graph_get_node_input` (`:201`)      | `node` `in-borrowed`; `out_input` `out-retained-caller-owned` (retains upstream node); `0 <= index < num_inputs`; repeated slots return the same handle (`tests/core/compute_graph_abi_test.cpp:271-273`) | `Nullptr` `:261`; `OutOfBound` `:265`                                                                                |
| `t_abi_graph_set_node_op` (`:222`)         | `node` `in-out-mutable`; `op_id` registered; resets `has_result` and `tensor` when inputs exist, invalidating prior tensor views                                                                          | `Nullptr` `:278`; `NotFound` `:282`                                                                                  |
| `t_abi_graph_set_node_inputs` (`:250`)     | `node` `in-out-mutable`; `inputs` `in-borrowed`; `n_inputs >= 1`, non-null array/entries, no cycle; retains new links before releasing old ones, resets `has_result`/`tensor`                             | `Nullptr` `:299,:307,:96`; `InputInvalid` `:303,:312,:92,:101`; `GraphBuildFailed` `:322`; `AllocationFailed` `:125` |

## 3. Operator API (`include/core/operator_abi.h`)

`Tloat_OperatorId` is `int` (`operator_abi.h:33`), with `-1` as the leaf-node
sentinel (`src/core/internal/include/compute_graph_impl.h:46`).
`Tloat_OperatorMetadata` has `version`, `is_backward_supported`, and
`reserved[16]` (`operator_abi.h:48`). First registration of a name wins
(`tests/core/operator_abi_test.cpp:69-89`,
`src/core/internal/include/registry/registry.h:75-89`). All error codes below
come from `src/core/operator_abi.cpp`.

| Symbol (header line)                   | Ownership and preconditions                                                                                          | Codes                                                                           |
|----------------------------------------|----------------------------------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------|
| `t_abi_operator_register` (`:70`)      | `op_name`, `metadata` `in-borrowed`; `out_op_id` `in-out-mutable`; all three non-null                                | `InputInvalid` `:54`; `Nullptr` `:59,:64`                                       |
| `t_abi_operator_lookup` (`:86`)        | `op_name` `in-borrowed`; `out_op_id` `in-out-mutable`; both non-null                                                 | `InputInvalid` `:81`; `Nullptr` `:86`; `NotFound` `:97`                         |
| `t_abi_operator_get_name` (`:103`)     | `out_name` `in-out-mutable` (caller buffer); `out_name != nullptr`, `max_buf_len > 0` and at least `name.size() + 1` | `Nullptr` `:108`; `InputInvalid` `:113`; `OutOfBound` `:122`; `NotFound` `:129` |
| `t_abi_operator_get_metadata` (`:118`) | `out_metadata` `in-out-mutable`; non-null                                                                            | `Nullptr` `:139`; `NotFound` `:148`                                             |

## 4. Tensor API (`include/core/tensor_abi.h`)

`Tloat_Tensor` is an opaque handle (`tensor_abi.h:57`) whose copy holds its own
shared storage reference when the source storage is an owning handle
(`src/core/tensor_abi.cpp:195`,
`src/core/internal/include/storage_impl.h:59-62,119-122`). Error codes below
come from `src/core/tensor_abi.cpp`; all functions also return
`Tloat_Success` on success.

| Symbol (header line)                   | Ownership and behavior                                                                                                                                                                           | Codes                                                                                                                                 |
|----------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------|
| `t_abi_tensor_create` (`:96`)          | `out_tensor` `out-retained-caller-owned`; `storage`, `shape`, `stride` `in-borrowed`; `shape`/`stride` copied, compact row-major strides when `stride == nullptr`; validates via `validate_impl` | `Nullptr` `:160,:164`; `OutOfBound` `:169`; `TensorShapeMismatch` `:183`; `AllocationFailed` `:209` (plus codes from `validate_impl`) |
| `t_abi_tensor_destroy` (`:112`)        | `tensor` `in-out-mutable`; nullptr no-op                                                                                                                                                         | `Tloat_Success` only `:216`                                                                                                           |
| `t_abi_tensor_get_ndim` (`:126`)       | `tensor` `in-borrowed`; `out_ndim` `in-out-mutable`                                                                                                                                              | `Nullptr` `:226`                                                                                                                      |
| `t_abi_tensor_get_shape` (`:144`)      | `out_dims` `in-out-mutable`; `max_size > 0` even for a scalar (`tests/core/tensor_abi_test.cpp:292-297`)                                                                                         | `Nullptr` `:238,:242`; `InputInvalid` `:246`; `OutOfBound` `:250,:256`                                                                |
| `t_abi_tensor_get_stride` (`:162`)     | `out_strides` `in-out-mutable`; `max_size > 0`                                                                                                                                                   | `Nullptr` `:269,:273`; `InputInvalid` `:277`; `OutOfBound` `:281,:287`                                                                |
| `t_abi_tensor_get_dtype` (`:176`)      | `out_dtype` `in-out-mutable`                                                                                                                                                                     | `Nullptr` `:299`                                                                                                                      |
| `t_abi_get_tensor_device` (`:191`)     | `out_device` `in-out-mutable` (value, no retain/release)                                                                                                                                         | `Nullptr` `:312`                                                                                                                      |
| `t_abi_tensor_get_offset` (`:205`)     | `out_offset` `in-out-mutable`                                                                                                                                                                    | `Nullptr` `:325`                                                                                                                      |
| `t_abi_tensor_get_data` (`:222`)       | `out_ptr` `out-borrowed-view` aliasing block memory; missing storage yields `Internal`, not `TensorNoStorage`                                                                                    | `Nullptr` `:336`; `Internal` `:341`; `NotFound` `:346`                                                                                |
| `t_abi_tensor_get_numel` (`:237`)      | `out_numel` `in-out-mutable`                                                                                                                                                                     | `Nullptr` `:357`; `OutOfBound` `:361`                                                                                                 |
| `t_abi_tensor_get_nbytes` (`:253`)     | `out_nbytes` `in-out-mutable`                                                                                                                                                                    | `Nullptr` `:371`; `NotFound` `:376`; `OutOfBound` `:381,:386`                                                                         |
| `t_abi_tensor_is_contiguous` (`:266`)  | `out_is_contiguous` `in-out-mutable`                                                                                                                                                             | `Nullptr` `:398`                                                                                                                      |
| `t_abi_tensor_shares_storage` (`:280`) | `other`, `tensor` `in-borrowed`; `out_shares` `in-out-mutable`                                                                                                                                   | `Nullptr` `:410,:414`                                                                                                                 |
| `t_abi_tensor_set_dim` (`:306`)        | `tensor` `in-out-mutable`; no revalidation                                                                                                                                                       | `Nullptr` `:431`; `OutOfBound` `:435`; `InputInvalid` `:439`                                                                          |
| `t_abi_tensor_set_stride` (`:326`)     | `tensor` `in-out-mutable`; no revalidation                                                                                                                                                       | `Nullptr` `:451`; `OutOfBound` `:455`                                                                                                 |
| `t_abi_tensor_set_offset` (`:346`)     | `tensor` `in-out-mutable`; no revalidation                                                                                                                                                       | `Nullptr` `:466`; `OutOfBound` `:471`                                                                                                 |
| `t_abi_tensor_validate` (`:366`)       | `tensor` `in-borrowed`; revalidates shape, stride, dtype, and offset                                                                                                                             | `Nullptr` `:481` (plus codes from `validate_impl`, see `tests/core/tensor_abi_test.cpp:369-379`)                                      |

## 5. Storage API (`include/core/storage_abi.h`)

`Tloat_Storage` handles are owning (`is_view = false`) or views
(`is_view = true`); only owning handles change block `ref_count`
(`src/core/internal/include/storage_impl.h:44-62,119-133`). Error codes below
come from `src/core/storage_abi.cpp`.

| Symbol (header line)                    | Ownership and behavior                                                          | Codes                                                               |
|-----------------------------------------|---------------------------------------------------------------------------------|---------------------------------------------------------------------|
| `t_abi_storage_create` (`:59`)          | `device` `in-borrowed`; `out_storage` `out-retained-caller-owned`               | `Nullptr` `:49,:53`; `InputInvalid` `:57`; `AllocationFailed` `:66` |
| `t_abi_storage_destroy` (`:78`)         | `storage` `in-out-mutable`                                                      | `Tloat_Success` only `:74`                                          |
| `t_abi_storage_get_data` (`:94`)        | `out_ptr` `out-borrowed-view` aliasing `block->pointer` (`:88`)                 | `Nullptr` `:81`; `Internal` `:86`                                   |
| `t_abi_storage_get_byte_size` (`:109`)  | `out_size` `in-out-mutable`                                                     | `Nullptr` `:97`; `Internal` `:102`                                  |
| `t_abi_storage_get_device` (`:124`)     | `out_device` `in-out-mutable` (value copy at `:120`, no retain/release)         | `Nullptr` `:113`; `Internal` `:118`                                 |
| `t_abi_storage_copy_to` (`:141`)        | `dst`, `src` `in-borrowed`                                                      | `Nullptr` `:129`; `Internal` `:135`; `OutOfBound` `:139`            |
| `t_abi_storage_create_view` (`:162`)    | `src` `in-borrowed`; `dst` `out-borrowed-view` newly allocated with no `add_ref()` (`:163`, R1) | `Nullptr` `:156`; `AllocationFailed` `:167`; `Internal` `:160` |
| `t_abi_storage_copy_from_host` (`:179`) | `src` `in-borrowed`; `dst` `in-out-mutable`                                     | `Nullptr` `:168`; `Internal` `:173`; `OutOfBound` `:177`            |
| `t_abi_storage_copy_to_host` (`:197`)   | `src` `in-borrowed`; `dst` `in-out-mutable`                                     | `Nullptr` `:191`; `Internal` `:196`; `OutOfBound` `:200`            |

## 6. Shape, stride, datatype, device, and constants

Error codes below are taken from each corresponding `.cpp` implementation;
every function also returns `Tloat_Success` on success.

### Shape (`include/core/tensor_shape_abi.h`)

`Tloat_TensorShape` is an opaque handle (`:35`). Destroy with
`t_abi_tensor_shape_destroy` (`:60`), which returns `Tloat_Success` only
(`src/core/tensor_shape_abi.cpp:74`).

- `t_abi_tensor_shape_create` (`:50`): `shape` `out-retained-caller-owned`;
  `Nullptr` `tensor_shape_abi.cpp:52`, `InputInvalid` `:56`,
  `AllocationFailed` `:66`.
- `t_abi_tensor_shape_create_from_data` (`:76`): `Nullptr` `:83,:92`,
  `InputInvalid` `:87,:99`, `AllocationFailed` `:113`; rejects negative dims
  (`:95-100`).
- `t_abi_tensor_shape_broadcast` (`:99`): NumPy-style trailing alignment;
  `dst` is unchanged on failure (`tensor_shape_abi.cpp:132-153`,
  `tests/core/tensor_shape_abi_test.cpp:225-226,268-271`); `Nullptr`
  `:124,:129`, `TensorShapeMismatch` `:148`, `AllocationFailed` `:156`.
- `t_abi_tensor_shape_get_dims` (`:114`): `Nullptr` `:165,:169`,
  `OutOfBound` `:175`.
- `t_abi_tensor_shape_get_data` (`:130`): `Nullptr` `:187,:192`,
  `InputInvalid` `:197`, `OutOfBound` `:202,:208`.
- `t_abi_tensor_shape_set_dim` (`:146`): `Nullptr` `:221`,
  `OutOfBound` `:226`, `InputInvalid` `:231`.
- `t_abi_tensor_shape_compare` (`:160`): `Nullptr` `:247,:251`.

### Stride (`include/core/tensor_stride_abi.h`)

`Tloat_TensorStride` is an opaque handle (`:35`). Destroy with
`t_abi_tensor_stride_destroy` (`:58`), which returns `Tloat_Success` only
(`src/core/tensor_stride_abi.cpp:68`). Unlike shape dimensions, stride values
may be negative (`tensor_stride_abi.cpp:87-92`).

- `t_abi_tensor_stride_create` (`:50`): `Nullptr`
  `tensor_stride_abi.cpp:46`, `InputInvalid` `:50`, `AllocationFailed` `:60`.
- `t_abi_create_tensor_stride_from_data` (`:72`): `Nullptr` `:76,:84`,
  `InputInvalid` `:80`, `AllocationFailed` `:97`.
- `t_abi_get_tensor_stride_ndim` (`:84`): `Nullptr` `:106,:110`,
  `OutOfBound` `:116`.
- `t_abi_tensor_stride_get_data` (`:98`): `Nullptr` `:128,:132`,
  `InputInvalid` `:137`, `OutOfBound` `:142,:148`.
- `t_abi_tensor_stride_set_dim` (`:110`): `Nullptr` `:161`,
  `OutOfBound` `:166`.
- `t_abi_tensor_stride_compare` (`:121`): `Nullptr` `:181,:185`.

### DatatypeWrapper (`include/core/datatype_abi.h`)

`Tloat_DataTypeId` is `int` (`:36`). First registration of a name wins
(`src/core/datatype_abi.cpp:70-72`,
`src/core/internal/include/registry/registry.h:75-89`).

- `t_abi_datatype_register` (`:75`): `InputInvalid` `datatype_abi.cpp:61`,
  `Nullptr` `:66`.
- `t_abi_datatype_lookup` (`:90`): `InputInvalid` `:83`, `Nullptr` `:88`,
  `NotFound` `:97`.
- `t_abi_datatype_get_bytes` (`:104`): `Nullptr` `:107`, `NotFound` `:118`.
- `t_abi_datatype_get_name` (`:121`): `Nullptr` `:129`, `InputInvalid`
  `:134`, `OutOfBound` `:143`, `NotFound` `:150`.
- `t_abi_datatype_get_metadata` (`:136`): `Nullptr` `:160`,
  `NotFound` `:169`.
- `t_abi_datatype_get_promotion_rank` (`:151`): `Nullptr` `:179`,
  `NotFound` `:190`.

### Device (`include/core/device_abi.h`)

`Tloat_DeviceTypeMetadata` is a value struct (`:33`). First registration of a
name wins (`registry.h:75-89`). Do not treat missing null checks as enforced
return codes.

- `t_abi_device_register_type` (`:71`): `InputInvalid`
  `device_abi.cpp:44` (no null check on `metadata` at `:46-49`).
- `t_abi_device_lookup_type` (`:88`): `NotFound` `:66`, `Unknown` `:69`.
- `t_abi_device_get_type_name` (`:105`): `OutOfBound` `:85`, `NotFound`
  `:94`, `Unknown` `:97`.
- `t_abi_device_get_type_metadata` (`:121`): `NotFound` `:113`,
  `Unknown` `:116`.
- `t_abi_device_create` (`:137`): `AllocationFailed` `:135`.
- `t_abi_device_destroy` (`:149`): `Tloat_Success` only (`:143`).
- `t_abi_device_get_type_id` (`:161`): `Nullptr` `:150`.
- `t_abi_device_get_index` (`:174`): `Nullptr` `:162,:167`.
- `t_abi_device_compare` (`:191`): `Nullptr` `:181`; `lhs`/`rhs` may be null
  (`device_abi.cpp:186-187`, `tests/core/device_abi_test.cpp:242-266`).

### Constants (`include/core/constants.h`)

`Tloat_CoreVersion = 1` (`:35`) and C string literal macros for device,
datatype, operator, allocator, and attribute-key names (`:37-257`). No
functions and no runtime errors. Runtime builtins: 13 datatypes in
`src/core/internal/src/registry/datatype_registration.cpp:30-149`, 3 device
types in `device_registration.cpp:25-38`, and 90 operators in
`operator_registration.cpp:27-572`. Not every `Tloat_DeviceName_*` macro is
registered at runtime.

## 7. C++ bridge and frontend (`include/cpp/`)

**`tloat::Error`** (`include/cpp/error.h:43,56,62`): `what()` is
`"<context>: " + get_message()` snapshotted at construction
(`src/cpp/error.cpp:26-28`); `context` is `in-borrowed`; `code()` returns the
raw `Tloat_ReturnCodeT` and is `noexcept` (`:30-32`).
`throw_abi_error` is `[[noreturn]]` and throws `tloat::Error`
(`include/cpp/error.h:81`, `src/cpp/error.cpp:36-38`); `check_abi` throws when
`code != Tloat_Success` (`include/cpp/error.h:96-100`).

**`ComputeNodeWrapper`**
(`include/cpp/core_bridge/compute_node_wrapper.h:60`): owns one
`Tloat_ComputeNode*` released via `t_abi_graph_destroy_node`
(`compute_node_wrapper.cpp:107-111`); copy uses `t_abi_graph_copy_node`
(`:62-63,:79-82`); the adopting constructor is `noexcept` (`:29-30`, R6);
`get_abi_handler_ptr()` returns `out-borrowed-view` (`:99-101`, R11).
Exception behavior by method:

- `from_tensor`: `tloat::Error` for `Nullptr`
  (`compute_graph_abi.cpp:160` via `compute_node_wrapper.cpp:35-36`) and
  `AllocationFailed` (`compute_graph_abi.cpp:169`).
- `from_inputs`: `Nullptr` (`compute_node_wrapper.cpp:47-48`), plus
  `InputInvalid`/`AllocationFailed` propagated by `t_abi_graph_add_node`
  (`compute_graph_abi.cpp:90-101,123-125,180,187`).
- `tensor()`: `Nullptr` (`compute_node_wrapper.cpp:115-116`);
  `Unevaluated` maps to `nullptr` (`:121-122`).
- `input()`: `Nullptr`/`OutOfBound` (`compute_graph_abi.cpp:260-265`).
- `set_op_id`: `Nullptr`/`NotFound` (`compute_graph_abi.cpp:277-282`).
- `set_inputs`: `Nullptr`/`InputInvalid`/`GraphBuildFailed`/
  `AllocationFailed` (`compute_graph_abi.cpp:299-323`).
- `set_op_id` and `set_inputs` invalidate prior `tensor()` views
  (`compute_graph_abi.cpp:287-289,341-342`).

**`DatatypeWrapper`** (`include/cpp/core_bridge/datatype.h:48`):
`by_name` uses `check_abi(t_abi_datatype_lookup(...))`
(`src/cpp/core_bridge/datatype.cpp:26-31`), throwing `tloat::Error` for
`InputInvalid`/`Nullptr`/`NotFound`
(`src/core/datatype_abi.cpp:61,66,83,88,97`).
`bytes()` uses `check_abi(t_abi_datatype_get_bytes(...))`
(`datatype.cpp:33-38`), throwing for `Nullptr`/`NotFound`
(`datatype_abi.cpp:107,118`).

**`Device`** (`include/cpp/core_bridge/device.h:54`): no `tloat::Error`;
`get_device_type_id`, `get_device_index`, and `query_device_type_id` return
`-1`, and `query_device_type_name` returns `""` on core failure
(`src/cpp/core_bridge/device.cpp:34-48,57-73`).
`get_abi_handler_ptr()` returns `out-borrowed-view` alias `device_ptr_`
(`:30-32`). Core error codes are `src/core/device_abi.cpp` facts only.

**`Storage`** (`include/cpp/core_bridge/storage.h:42`): throws
`std::runtime_error`, not `tloat::Error`
(`src/cpp/core_bridge/storage.cpp:34-35,43-45,53-55`). `get()` returns an
`out-borrowed-view` `std::span` aliasing block memory (`:39-48`);
`get_abi_handler_pointer()` returns `out-borrowed-view` (`:59-61`). Core
failure codes are `src/core/storage_abi.cpp` facts only.

**`Tensor<T>`** (`include/cpp/tensor.h:62`): four concepts —
`TensorElement` (`include/cpp/tensor_traits.h:46`), `BitExactElement` (`:61`),
`ArithmeticElement` (`:75`), `HasElementTraits` (`:251`, relaxed to
`std::string_view` for `dtype_name`); `ElementTraits<T>`
(`include/cpp/tensor_traits.h:108`) plus 11 specializations (`:110-239`)
mapping C++ element types to `tloat::core_bridge::dtype` constants
(`include/cpp/core_bridge/constants.h`, sourced from
`include/core/constants.h:37-257` and `datatype_registration.cpp:30-149`);
the `ElementTraits<QF16>` extension example at `tensor_traits.h:82-101`.
`Tensor<T>` (`include/cpp/tensor.h:62-229`) holds `ComputeNodeWrapper`
(`include/cpp/tensor.h:226`); `data()`/`at()` declaration-level intent is at
`tensor.h:176-223`. Method runtime behavior is not implemented (Section 8).

## 8. Known gaps / implementation notes

These areas have no implementation or no supporting tests; do not invent
runtime guarantees, ownership rules, or error codes for them.

- **Dispatcher has no implementation.** `include/core/dispatcher_abi.h`
  declares `Tloat_DispatchKey` (`:36`), `Tloat_OpKernelFn` (`:45`),
  `Tloat_Dispatcher` (`:56`), and six functions (`:61,66,72,82,94,103`) —
  nine public symbols in total — but there is no `src/core/dispatcher_abi.cpp`
  and no dispatcher tests. Only declaration-level `@brief` descriptions are
  verifiable; no `@pre`, `@post`, `@return`, or ownership claims.
- **Empty C++ bridge placeholders.** `include/cpp/core_bridge/operator.h:20-22`,
  `tensor_data.h:21-23`, `tensor_shape.h:20-22`, and `tensor_stride.h:20-22`
  contain only include guards, and there are no corresponding `.cpp` files.
- **`Tensor<T>` is declared only.** Constructors and methods in
  `include/cpp/tensor.h:77-223` have no definitions:
  `src/cpp/CMakeLists.txt:2-6` uses a recursive glob for `.cpp` sources but
  no `src/cpp/tensor*.cpp` exists, and `tests/cpp/test_main.cpp:21-24` only
  provides a GoogleTest `main` (`InitGoogleTest` + `RUN_ALL_TESTS()`) with no
  test cases or dtype/traits checks.
  Document only declaration-level intent, `ElementTraits`, concepts, and
  declared `noexcept`, along with `compute_node()` returning
  `const ComputeNodeWrapper&` as an alias fact derivable from
  `include/cpp/tensor.h:128-134`.
- **Diagnostics are not thread-safe** (R2), and **C++ bridge exception styles
  diverge** (R7). These are real implementation divergences from older
  uniform-sounding prose, not items awaiting assignment.
- **Stale references in prior documentation.** The old style guide cited
  `include/core/tensor_stride_abi.h:31` (R9) and
  `include/cpp/tensor_traits.h:61-64` (R10); `include/core/tensor_abi.h`
  mentioned a nonexistent revalidation function (R4); `src/core/device_abi.cpp:29-30`
  has a `static_assert` message reading `"the ID of Registry is not same with
  ABI Operator Id definition"` in the device ABI file. Cite actual paths and
  lines from the current tree instead.

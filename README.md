# Tloat

Tloat is a machine learning library organized as a **C ABI Core + C++ Frontend** (`CMakeLists.txt:4`). The core is implemented in C++20, but exports pure C11 headers and undecorated C symbols. Therefore, C, C++, and any other languages capable of calling the C ABI can integrate directly.

The current release provides storage/tensor metadata, device and datatype registries, a directed acyclic graph (DAG) of computation graph nodes, and RAII bridges. Operator execution and graph evaluation are not yet wired up. Calling an operator node via `t_abi_graph_get_node_tensor` returns `Tloat_Error_Unevaluated` (`include/core/compute_graph_abi.h:144-147`). The construction and runtime behavior of `tloat::Tensor<T>` are currently only declared (`include/cpp/tensor.h:77-83`, `dev/DocContractsApproved.md:358-369`).

## Three API Layers: Which One to Choose?

| Layer | Headers / Doxygen Group | Error Model | Use Case |
| --- | --- | --- | --- |
| C ABI Core | `include/core/*.h` / [tloat_core_abi](group__tloat__core__abi.html) | `Tloat_ReturnCodeT` + `get_message()` | Cross-language / stable ABI requirements, or manual handle lifecycle control |
| C++ Core Bridge | `include/cpp/core_bridge/*.h` / [tloat_cpp_core_bridge](group__tloat__cpp__core__bridge.html) | Most functions throw `tloat::Error`; `Device`/`Storage` return sentinels or `std::runtime_error` | Wrap `Tloat_*` handles with RAII in C++ to avoid manual release |
| C++ Frontend | `include/cpp/*.h` / [tloat_cpp_frontend](group__tloat__cpp__frontend.html) | `tloat::Error` (inherits `std::runtime_error`; `code()` exposes the raw return code) | C++ usage centered on `tloat::Tensor<T>`, `ElementTraits<T>` and concept constraints |

Core name literals are bridged into C++ as `inline constexpr std::string_view`
constants in `include/cpp/core_bridge/constants.h` (e.g.
`tloat::core_bridge::dtype::Float32` from `Tloat_DTypeName_Float32`).
`ElementTraits<T>::dtype_name` uses these constants, and
`DatatypeWrapper::by_name(std::string_view)` accepts them directly. A custom trait
may still use a `const char*` literal.

Non-C/C++ callers such as Python integrate via the C ABI layer. Regular C++ callers should prefer the RAII bridge layer, but note that `tloat::Tensor<T>` is not implemented yet and cannot serve as a runnable entry point.

## Build

Requires CMake >= 4.0 and a C++20 compiler (`CMakeLists.txt:1-6`). Run from the project root:

```
cmake -S . -B build -DTLOAT_BUILD_CPP_FRONTEND=ON -DTLOAT_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

Available options (`CMakeLists.txt:11-20`):

- `TLOAT_BUILD_SHARED_LIBS` (default `ON`): Build `tloat_core` as a shared library. When set to `OFF`, `TLOAT_CORE_STATIC` is automatically defined. Note: when `TLOAT_BUILD_TESTS=ON` and this option is not explicitly specified, it is automatically switched to `OFF` so that tests are statically linked.
- `TLOAT_BUILD_CPP_FRONTEND` (default `ON`): Build `tloat_cpp_frontend`.
- `TLOAT_BUILD_TESTS` (default `OFF`): Build and enable `ctest`.

## Conventions: Error Checking and Handle Release

- C ABI functions return `Tloat_ReturnCodeT`: `Tloat_Success` = 0, all other values are negative error codes (`include/core/abi_spec.h:69-127`). On failure, call `get_message()` to retrieve the core diagnostic string, with length from 1 to 1024 (including the terminating `'\0'`, `TLOAT_RETURN_MESSAGE_BUFFER_SIZE = 1024`, `include/core/abi_spec.h:40,45-56`). **Do not `free` this pointer**, and the core provides no thread-safety guarantee.
- `out-retained-caller-owned` handles are released by the caller. `out-borrowed-view` handles are merely aliases: do not destroy them, and you must ensure the aliased object remains alive. Primary destruction functions: `t_abi_graph_destroy_node`, `t_abi_tensor_destroy`, `t_abi_storage_destroy`, `t_abi_device_destroy`, `t_abi_dispatcher_destroy` (`dev/DocContract.md:68-79`). Passing `nullptr` to a destroy function is a safe no-op.
- On the C++ side, `tloat::Error::code()` returns the raw `Tloat_ReturnCodeT`, and `what()` holds a snapshot captured at construction in the form `"<context>: " + get_message()` (`include/cpp/error.h:43-63`).

## Minimal C Example (C ABI Core)

Create a CPU device and storage, write 6 `float32` values, build a tensor with shape `(2, 3)`, query the data pointer, then release all handles in reverse order:

```
#include <stdalign.h>
#include <stdio.h>
#include <string.h>

#include "core/abi_spec.h"
#include "core/constants.h"
#include "core/datatype_abi.h"
#include "core/device_abi.h"
#include "core/storage_abi.h"
#include "core/tensor_abi.h"
#include "core/tensor_shape_abi.h"

#define CHECK(expr)                                                     \
    do {                                                                \
        Tloat_ReturnCodeT rc_ = (expr);                                 \
        if (rc_ != Tloat_Success) {                                     \
            fprintf(stderr, "Tloat error %d: %s\n", (int)rc_,           \
                    get_message());                                     \
            goto done;                                                  \
        }                                                               \
    } while (0)

int main(void) {
    Tloat_DeviceTypeId cpu_type = -1;
    Tloat_DataTypeId f32 = -1;
    Tloat_Device* dev = NULL;
    Tloat_Storage* storage = NULL;
    Tloat_TensorShape* shape = NULL;
    Tloat_Tensor* tensor = NULL;
    float host[6] = {1.f, 2.f, 3.f, 4.f, 5.f, 6.f};
    void* data = NULL;
    int status = 1;

    CHECK(t_abi_device_lookup_type(Tloat_DeviceName_CPU, &cpu_type));
    CHECK(t_abi_device_create(&dev, cpu_type, 0));
    CHECK(t_abi_datatype_lookup(Tloat_DTypeName_Float32, &f32));
    CHECK(t_abi_storage_create(&storage, sizeof(host), alignof(float), dev));
    CHECK(t_abi_storage_copy_from_host(storage, host, sizeof(host)));
    CHECK(t_abi_tensor_shape_create_from_data(&shape, 2,
                                              (const int[]){2, 3}));
    CHECK(t_abi_tensor_create(&tensor, storage, shape, NULL, f32, 0));
    CHECK(t_abi_tensor_get_data(tensor, &data));
    printf("first element = %.1f\n", ((const float*)data)[0]);
    status = 0;

done:
    /* Release in reverse order: consumers first, then the owning dependencies. */
    t_abi_tensor_destroy(tensor);
    t_abi_tensor_shape_destroy(shape);
    t_abi_storage_destroy(storage);
    t_abi_device_destroy(dev);
    return status;
}
```

Compilation (shared library by default; since the core implementation is C++, add `-lstdc++` for C linking, and set `LD_LIBRARY_PATH` to the library directory at runtime. Adjust the `-L` path to your actual build directory, e.g. default `-Lbuild/src/core`, `-Lbuild/src/cpp`):

```
gcc -std=c11 -Wall -Wextra -Iinclude example.c \
    -Lbuild/src/core -ltloat_core -lstdc++ -lm -o example
```

## Minimal C++ Example (RAII Core Bridge)

`tloat::core_bridge::ComputeNodeWrapper` takes exclusive ownership of a `Tloat_ComputeNode*` and invokes `t_abi_graph_destroy_node` in its destructor (`include/cpp/core_bridge/compute_node_wrapper.h:36-58`), so the node handle does not need manual release. Other C handles are released as in the previous example:

```
#include <iostream>

#include "core/constants.h"
#include "core/datatype_abi.h"
#include "core/device_abi.h"
#include "core/storage_abi.h"
#include "core/tensor_abi.h"
#include "core/tensor_shape_abi.h"
#include "cpp/core_bridge/compute_node_wrapper.h"
#include "cpp/core_bridge/constants.h"
#include "cpp/core_bridge/datatype.h"
#include "cpp/error.h"

int main() {
    try {
        Tloat_DeviceTypeId cpu_type = -1;
        Tloat_DataTypeId f32 = -1;
        tloat::core_bridge::check_abi(
            t_abi_device_lookup_type(Tloat_DeviceName_CPU, &cpu_type),
            "lookup CPU device type");

        Tloat_Device* dev = nullptr;
        tloat::core_bridge::check_abi(
            t_abi_device_create(&dev, cpu_type, 0), "create device");
        struct DeviceGuard {
            Tloat_Device* p;
            ~DeviceGuard() { t_abi_device_destroy(p); }
        } dev_guard{dev};

        const auto dtype = tloat::core_bridge::DatatypeWrapper::by_name(
            tloat::core_bridge::dtype::Float32);
        f32 = dtype.id();

        const int dims[2] = {2, 3};
        const float host[6] = {1.f, 2.f, 3.f, 4.f, 5.f, 6.f};
        Tloat_Storage* storage = nullptr;
        Tloat_TensorShape* shape = nullptr;
        Tloat_Tensor* tensor = nullptr;
        tloat::core_bridge::check_abi(
            t_abi_storage_create(&storage, sizeof(host), alignof(float), dev),
            "create storage");
        tloat::core_bridge::check_abi(
            t_abi_storage_copy_from_host(storage, host, sizeof(host)),
            "copy host data");
        tloat::core_bridge::check_abi(
            t_abi_tensor_shape_create_from_data(&shape, 2, dims),
            "create shape");
        tloat::core_bridge::check_abi(
            t_abi_tensor_create(&tensor, storage, shape, nullptr, f32, 0),
            "create tensor");

        /* The leaf node retains a shared storage reference of the tensor,
           so local handles can be released immediately. */
        auto node = tloat::core_bridge::ComputeNodeWrapper::from_tensor(tensor);
        t_abi_tensor_destroy(tensor);
        t_abi_tensor_shape_destroy(shape);
        t_abi_storage_destroy(storage);

        const Tloat_Tensor* bound = node.tensor();
        void* data = nullptr;
        tloat::core_bridge::check_abi(
            t_abi_tensor_get_data(bound, &data), "get tensor data");
        std::cout << "first element = " << static_cast<const float*>(data)[0]
                  << "\n";
    } catch (const tloat::Error& e) {
        std::cerr << "Tloat failure (" << e.code() << "): " << e.what()
                  << "\n";
        return 1;
    }
    return 0;
}
```

Compilation:

```
g++ -std=c++20 -Wall -Wextra -Iinclude example.cpp \
    -Lbuild/src/cpp -Lbuild/src/core -ltloat_cpp_frontend -ltloat_core -lm -o example
```

>
> Note: Under static library builds (`-DTLOAT_BUILD_SHARED_LIBS=OFF`), the existing static archive in `src/core` may suffer from missing static initialization if all object files are not linked in dependency order. The default shared-library build is recommended.

## Regenerate HTML Documentation

After modifying comments under `include/` or this page, run from the project root:

```
doxygen dev/Doxyfile
```

The entry point is `docs/html/index.html` (light theme, left navigation tree, full-text search). `dev/Doxyfile` uses absolute paths; running `doxygen /home/jason/CodeProject/tloat/dev/Doxyfile` from any working directory produces identical results. `WARN_AS_ERROR = YES`: any documentation warning will fail the generation.

Symbol contracts and implementation rationale are documented in the [Developer Architecture Guide](developer_architecture.html) (`dev/Architecture.md`).

---

#include <cstdint>
#include <string_view>
#include <type_traits>

#include "core/constants.h"
#include "cpp/core_bridge/constants.h"
#include "cpp/core_bridge/datatype_wrapper.h"
#include "cpp/tensor.h"

namespace {

using namespace tloat::core_bridge;

// All 13 bridged dtype constants mirror the core C macros exactly.
static_assert(std::is_same_v<decltype(dtype::Float32),
                             const std::string_view>);
static_assert(dtype::Float32 == Tloat_DTypeName_Float32);
static_assert(dtype::Float64 == Tloat_DTypeName_Float64);
static_assert(dtype::Float16 == Tloat_DTypeName_Float16);
static_assert(dtype::BFloat16 == Tloat_DTypeName_BFloat16);
static_assert(dtype::Int8 == Tloat_DTypeName_Int8);
static_assert(dtype::Int16 == Tloat_DTypeName_Int16);
static_assert(dtype::Int32 == Tloat_DTypeName_Int32);
static_assert(dtype::Int64 == Tloat_DTypeName_Int64);
static_assert(dtype::UInt8 == Tloat_DTypeName_UInt8);
static_assert(dtype::UInt16 == Tloat_DTypeName_UInt16);
static_assert(dtype::UInt32 == Tloat_DTypeName_UInt32);
static_assert(dtype::UInt64 == Tloat_DTypeName_UInt64);
static_assert(dtype::Bool == Tloat_DTypeName_Bool);
static_assert(CoreVersion == Tloat_CoreVersion);

// All 11 ElementTraits specializations use the bridged constants.
static_assert(tloat::ElementTraits<float>::dtype_name == dtype::Float32);
static_assert(tloat::ElementTraits<double>::dtype_name == dtype::Float64);
static_assert(tloat::ElementTraits<std::int8_t>::dtype_name == dtype::Int8);
static_assert(tloat::ElementTraits<std::int16_t>::dtype_name == dtype::Int16);
static_assert(tloat::ElementTraits<std::int32_t>::dtype_name == dtype::Int32);
static_assert(tloat::ElementTraits<std::int64_t>::dtype_name == dtype::Int64);
static_assert(tloat::ElementTraits<std::uint8_t>::dtype_name == dtype::UInt8);
static_assert(tloat::ElementTraits<std::uint16_t>::dtype_name == dtype::UInt16);
static_assert(tloat::ElementTraits<std::uint32_t>::dtype_name == dtype::UInt32);
static_assert(tloat::ElementTraits<std::uint64_t>::dtype_name == dtype::UInt64);
static_assert(tloat::ElementTraits<bool>::dtype_name == dtype::Bool);

static_assert(tloat::HasElementTraits<float>);
static_assert(tloat::HasElementTraits<bool>);
static_assert(!tloat::HasElementTraits<void>);

// Custom traits with a const char* dtype_name still satisfy the concept.
struct CustomElement { std::uint16_t bits; };
} // namespace

template <>
struct tloat::ElementTraits<CustomElement> {
    static constexpr const char* dtype_name = Tloat_DTypeName_Float16;
    static constexpr std::size_t alignment = alignof(std::uint16_t);
};

namespace {
static_assert(tloat::HasElementTraits<CustomElement>);

} // namespace

int main() {
    // Verify by_name accepts a string_view dtype constant from ElementTraits.
    return DatatypeWrapper::by_name(tloat::ElementTraits<float>::dtype_name).bytes()
           == 4
           ? 0
           : 1;
}

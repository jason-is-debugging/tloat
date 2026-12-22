#include <string>
struct Meta { int version; int reserved[16]; };
template <int N> struct Reg {
    static bool register_static(const std::string&, const Meta&) { return true; }
};
#define CONCAT_IMPL(a, b) a##b
#define CONCAT(a, b) CONCAT_IMPL(a, b)
#define M_REG(RegistryType, entry_name, metadata) \
    [[maybe_unused]] inline const bool CONCAT(dummy_, __LINE__) = \
        RegistryType::register_static((entry_name), (metadata))

using device_registry = Reg<0>;
M_REG(device_registry, std::string("CPU"), {1, int[16]{0}});
int main() { return 0; }

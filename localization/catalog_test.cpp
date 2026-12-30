#include "catalog.hpp"

#include <cstdio>
#include <string_view>

using viron::i18n::lookup;

constexpr char original[] = "fallback";
static_assert(lookup(false, "item.reactor", original) == original);
static_assert(lookup(true, "item.missing", original) == original);
static_assert(lookup(true, "", nullptr) == nullptr);
static_assert(std::string_view{lookup(true, "item.reactor", original)} == "方舟反应堆");
static_assert(std::string_view{lookup(true, "scan.value_prefix", original)} == "高价值  ");
static_assert(std::string_view{lookup(true, "reactor.output_quad", original)} == "输出 400%");

int main() {
    for (const auto& entry : viron::i18n::kCatalog) {
        if (entry.id.empty() || !entry.zh || !entry.zh[0]) return 1;
        if (lookup(true, entry.id, nullptr) != entry.zh) return 2;
        if (lookup(false, entry.id, original) != original) return 3;
    }

    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), lookup(true, "car.occupancy_format", ""), 2, 4);
    if (std::string_view{buffer} != "已占 2/4") return 4;
    std::snprintf(buffer, sizeof(buffer), lookup(true, "car.occupied_format", ""), 2);
    if (std::string_view{buffer} != "已占 2") return 5;
    std::snprintf(buffer, sizeof(buffer), lookup(true, "flight.ground_format", ""), "15 m");
    if (std::string_view{buffer} != "距地 15 m") return 6;
    std::snprintf(buffer, sizeof(buffer), lookup(true, "flight.mach_format", ""), 1.25);
    if (std::string_view{buffer} != "1.25 马赫") return 7;
}

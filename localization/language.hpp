#pragma once

#include <string_view>
#include <cstdint>

namespace viron::i18n {

enum class Language { unknown, english, chinese, other };

constexpr bool sameAscii(std::string_view a, std::string_view b) noexcept {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i) {
        const auto c = a[i];
        if ((c >= 'A' && c <= 'Z' ? c + 'a' - 'A' : c) != b[i]) return false;
    }
    return true;
}

// Resolve only auto mode. Explicit pack names still belong to the host.
// The returned view borrows the configuration string for explicit names.
constexpr std::string_view resolvePack(std::string_view configured, bool chinese) noexcept {
    if (!configured.empty() && !sameAscii(configured, "auto")) return configured;
    return chinese ? "zh-CN" : "en";
}

constexpr Language fromLocale(std::string_view tag) noexcept {
    if (tag.empty() || sameAscii(tag, "auto") || sameAscii(tag, "system")) return Language::unknown;
    const auto primary = tag.substr(0, tag.find_first_of("-_"));
    if (sameAscii(primary, "zh")) return Language::chinese;
    if (sameAscii(primary, "en")) return Language::english;
    return Language::other;
}

// Inspect a known label, never guess Chinese from arbitrary Han characters in player names.
constexpr Language fromSettings(std::string_view text) noexcept {
    if (text.empty()) return Language::unknown;
    if (text == "设置" || text == "設置") return Language::chinese;
    // Japanese and Traditional Chinese can both display this exact label.
    if (text == "設定") return Language::unknown;
    if (sameAscii(text, "settings")) return Language::english;
    return Language::other;
}

// GET_CURRENT_LANGUAGE returns a 32-bit token, not a zero-based language index.
// Observed alongside the stock pause row on game build 1.0.2.1.
constexpr Language fromNative(std::uint32_t id) noexcept {
    switch (id) {
    case 0xB45136C5U: return Language::chinese;
    case 0x08659ED8U: return Language::english;
    default: return Language::unknown;
    }
}

class Selection {
    Language startup_;
    Language language_;
public:
    explicit constexpr Selection(Language startup = Language::unknown) noexcept
        : startup_(startup), language_(startup) {}
    constexpr bool chinese() const noexcept { return language_ == Language::chinese; }
    constexpr bool observe(std::uint32_t id, std::string_view settings) noexcept {
        auto next = fromSettings(settings);
        if (next == Language::unknown) next = fromNative(id);
        if (next == Language::unknown && settings == "設定")
            next = startup_ == Language::chinese ? Language::chinese : Language::other;
        // Missing data during a reload must not flip the HUD back to English.
        if (next == Language::unknown) return false;
        language_ = next;
        return true;
    }
};

} // namespace viron::i18n

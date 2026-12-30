#pragma once

#include <vise_builtins.hpp>
#include <vise_natives.hpp>
#include "language.hpp"
#include <array>
#include <cstdint>
#include <string_view>

namespace viron::i18n {

// Call on a VISE script tick. No game-owned pointers escape the call.
struct GameText {
    std::uint32_t language = 0;
    std::array<char, 128> settings{};
    std::size_t length = 0;
    std::string_view label() const noexcept { return {settings.data(), length}; }
};

inline GameText readGameText(const vise_host_api_v1& api) noexcept {
    GameText sample;
    if (api.abi_major != VISE_ABI_MAJOR || api.abi_minor < 1) return sample;
    vise::Host host(&api);
    vise::NativeCall language{};
    if (host.invoke_native(vise::natives::LOCALIZATION::GET_CURRENT_LANGUAGE, language) == VISE_OK &&
        language.ctx.return_count != 0) sample.language = language.return_u32();

    // The unmodified pause menu label, independent of text overrides by other mods.
    constexpr std::uint32_t pauseSettings = 0x2226FB22U;
    const auto size = vise::text::get_label(host, pauseSettings, sample.settings.data(),
                                             static_cast<int>(sample.settings.size()));
    if (size && *size > 0 && static_cast<std::size_t>(*size) < sample.settings.size() &&
        sample.settings[*size] == 0) sample.length = static_cast<std::size_t>(*size);
    return sample;
}

// Keep one instance per plugin. Never call the game from the render thread.
class GameLanguage {
    Selection selection_;
    double elapsed_ = 1.0;
public:
    explicit GameLanguage(std::string_view startup = {}) noexcept : selection_(fromLocale(startup)) {}
    bool chinese() const noexcept { return selection_.chinese(); }

    bool poll(const vise_host_api_v1& api, double dt, GameText& output) noexcept {
        if (dt > 0) elapsed_ += dt;
        if (elapsed_ < 1.0) return false;
        elapsed_ = 0;
        output = readGameText(api);
        selection_.observe(output.language, output.label());
        return true;
    }
};

} // namespace viron::i18n

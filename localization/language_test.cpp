#include "vise_language.hpp"
#include <cstring>

using namespace viron::i18n;

static_assert(fromLocale("ZH_hans_CN") == Language::chinese);
static_assert(fromLocale("en-GB") == Language::english);
static_assert(fromLocale("zhong") == Language::other);
static_assert(fromLocale("auto") == Language::unknown);
static_assert(resolvePack("AUTO", true) == "zh-CN");
static_assert(resolvePack("", false) == "en");
static_assert(resolvePack("zh-CN", false) == "zh-CN");
static_assert(resolvePack("en", true) == "en");
static_assert(resolvePack("de", true) == "de");
static_assert(fromSettings("設定") == Language::unknown);
static_assert([] {
    Selection japanese(fromLocale("ja-JP"));
    Selection traditional(fromLocale("zh-TW"));
    Selection automatic;
    japanese.observe(123, "設定");
    traditional.observe(123, "設定");
    automatic.observe(0xB45136C5u, "设置");
    automatic.observe(123, "設定");
    if (japanese.chinese() || !traditional.chinese() || automatic.chinese()) return false;
    traditional.observe(0x08659ED8u, "設定");
    automatic.observe(0xB45136C5u, "設定");
    return !traditional.chinese() && automatic.chinese();
}());
static_assert(fromSettings("設定メニュー") == Language::other);
static_assert(fromSettings("SETTINGS") == Language::english);

struct FakeGame {
    std::uint32_t language;
    const char* label;
    int calls = 0;
};

static vise_status_t VISE_CALL invoke(void* ctx, std::uint64_t hash, vise_native_ctx_v1* call) {
    auto& game = *static_cast<FakeGame*>(ctx);
    ++game.calls;
    if (hash == vise::natives::LOCALIZATION::GET_CURRENT_LANGUAGE && !call->arg_count) {
        if (!game.language) return VISE_ERR_UNAVAILABLE;
        call->returns[0] = game.language;
    } else if (hash == vise::text::get_label_hash && call->arg_count == 3 &&
               call->args[0] == 0x2226FB22u) {
        if (!game.label) return VISE_ERR_UNAVAILABLE;
        const auto len = std::strlen(game.label);
        if (len >= call->args[2]) return VISE_ERR_INVALID_ARG;
        std::memcpy(reinterpret_cast<void*>(call->args[1]), game.label, len + 1);
        call->returns[0] = len;
    } else return VISE_ERR_NOT_FOUND;
    call->return_count = 1;
    return VISE_OK;
}

int main() {
    FakeGame game{0xB45136C5u, "设置"};
    vise_host_api_v1 host{};
    host.size = sizeof(host);
    host.abi_major = VISE_ABI_MAJOR;
    host.abi_minor = VISE_ABI_MINOR;
    host.ctx = &game;
    host.invoke_native = invoke;
    GameLanguage language("en-US");
    GameText sample;
    if (language.chinese() || !language.poll(host, 0, sample) || !language.chinese()) return 1;
    if (sample.label() != "设置" || sample.language != game.language) return 2;
    if (language.poll(host, .25, sample) || game.calls != 2) return 3;
    game = {0, nullptr};
    if (!language.poll(host, .75, sample) || !language.chinese()) return 4;
    game = {0x08659ed8u, nullptr};
    if (!language.poll(host, 1, sample) || language.chinese()) return 5;
    game = {0x08659ed8u, "设置"};
    if (!language.poll(host, 1, sample) || !language.chinese()) return 6;
    game = {0, "Settings"};
    if (!language.poll(host, 1, sample) || language.chinese()) return 7;
    game = {0xB45136C5u, nullptr};
    if (!language.poll(host, 1, sample) || !language.chinese()) return 8;
    game = {123, "Paramètres"};
    if (!language.poll(host, 1, sample) || language.chinese()) return 9;
    if (resolvePack("auto", language.chinese()) != "en") return 10;
}

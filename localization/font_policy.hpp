#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>

namespace viron::i18n::font {

// 字形采用归一化 UV，尺寸、偏移和步进采用 em。调用方持有原字体和像素。
// 任一检查失败时保留整行原文，避免混用无效字形与正常的英文标签。
namespace detail {
template<class Glyph>
inline bool usable(const Glyph& g) noexcept {
    return 0.f <= g.u0 && g.u0 < g.u1 && g.u1 <= 1.f &&
           0.f <= g.v0 && g.v0 < g.v1 && g.v1 <= 1.f &&
           std::abs(g.x) <= 4.f && std::abs(g.y) <= 4.f &&
           g.w > 0.f && g.w <= 4.f && g.h > 0.f && g.h <= 4.f &&
           g.advance > 0.f && g.advance <= 4.f;
}
} // namespace detail

struct Fit {
    float horizontal{};
    float vertical{};
    float advance{};
    float center{};
    float bottomUV{};

    explicit operator bool() const noexcept {
        return horizontal > 0.f && vertical > 0.f && advance > 0.f;
    }

    // 只接受完全位于新增字库上方的原字形。透明的 SDF 边框也属于已用区域。
    bool clearOf(std::size_t firstRow, std::size_t atlasHeight) const noexcept {
        return *this && firstRow < atlasHeight &&
               bottomUV <= static_cast<float>(firstRow) / static_cast<float>(atlasHeight);
    }

    // 仅调整按行复制的补充字形。原字体、原 UV 和颜色动画始终由宿主保管。
    template<class Glyph>
    bool apply(Glyph& copy) const noexcept {
        if (!*this || !detail::usable(copy)) return false;
        Glyph out = copy;
        out.x *= horizontal;
        out.w *= horizontal;
        out.y = (out.y - center) * vertical + center;
        out.h *= vertical;
        out.advance *= advance;
        if (!detail::usable(out)) return false;
        copy = out;
        return true;
    }
};

// 每套字体按空格至 '~'，再加度数符号排列。用实测大写 H 的字面框和步进
// 识别字面比例，不假定机器一定装有指定字体，也不根据字体名称推测语言。
template<class Glyph>
inline Fit inspect(const Glyph* original, std::size_t count = 96) noexcept {
    if (!original || count < 96) return {};
    const auto& space = original[0];
    if (!(space.advance > 0.f && space.advance <= 4.f)) return {};
    float bottom = 0.f;
    for (std::size_t i = 0; i < 96; ++i) {
        const auto& g = original[i];
        if (i == 0 && g.w == 0.f && g.h == 0.f) continue;
        if (!detail::usable(g)) return {};
        bottom = (std::max)(bottom, g.v1);
    }
    const auto& cap = original['H' - ' '];
    if (cap.h < .5f || cap.h > 2.f || cap.advance < .2f || cap.advance > 2.f) return {};
    // 对照字体在 64 px/em 下的 H 为高 62 像素，步进 35.25 像素。
    // 限制中西文字面的差异，避免较窄的备用字体使方块字过度变形。
    const float sy = std::clamp(cap.h / (62.f / 64.f), .85f, 1.15f);
    const float sx = std::clamp(cap.advance / (35.25f / 64.f), .9f * sy, 1.1f * sy);
    const float center = std::round((cap.y + cap.h * .5f) * 100.f) / 100.f;
    return {.86f * sx, .865f * sy, .90f * sx, center, bottom};
}

// 单通道紧凑图集。只读取拟写入的整行字节，先做除法校验，避免乘法溢出。
inline bool room(const unsigned char* pixels, std::size_t bytes, std::size_t width,
                 std::size_t height, std::size_t firstRow, std::size_t extraBytes) noexcept {
    if (!pixels || !width || firstRow >= height || height > bytes / width ||
        !extraBytes || extraBytes % width || extraBytes / width > height - firstRow) return false;
    const auto* begin = pixels + firstRow * width;
    return std::all_of(begin, begin + extraBytes, [](unsigned char p) { return p == 0; });
}

template<class Glyph>
inline bool inBand(const Glyph& g, std::size_t firstRow, std::size_t rows,
                   std::size_t atlasHeight) noexcept {
    if (!rows || firstRow >= atlasHeight || rows > atlasHeight - firstRow ||
        !detail::usable(g)) return false;
    const float height = static_cast<float>(atlasHeight);
    return g.v0 >= static_cast<float>(firstRow) / height &&
           g.v1 <= static_cast<float>(firstRow + rows) / height;
}

} // namespace viron::i18n::font

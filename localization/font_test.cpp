#include "font_policy.hpp"

#include <array>
#include <cstdio>
#include <limits>

namespace font = viron::i18n::font;

namespace {
struct Glyph {
    float u0, v0, u1, v1, x, y, w, h, advance;
};

std::array<Glyph, 96> referenceFace(float v) {
    std::array<Glyph, 96> face{};
    face[0].advance = .234375f;
    for (std::size_t i = 1; i < face.size(); ++i) {
        const float u = static_cast<float>(i) / 128.f;
        face[i] = {u, v, u + 1.f / 128.f, v + .125f, -.05859375f, -.8359375f,
                   .671875f, .96875f, .55078125f};
    }
    return face;
}

bool near(float a, float b) { return std::abs(a-b) < 1e-6f; }
} // namespace

// 发布配置也必须执行检查。报告首个不符合约定的表达式和行号。
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "%s:%d %s\n", __FILE__, __LINE__, #expr); return 1; \
} } while (false)

int main() {
    const Glyph sample{.1f, .25f, .15f, .375f, -.1f, -.9f, 1.25f, 1.1875f, 1.f};
    for (float v : {0.f, .125f}) {
        const auto face = referenceFace(v);
        const auto fit = font::inspect(face.data(), face.size());
        CHECK(fit && fit.clearOf(64, 256));
        CHECK(!fit.clearOf(31, 256));
        CHECK(!fit.clearOf(0, 0));
        auto copy = sample;
        CHECK(fit.apply(copy));
        CHECK(near(copy.x, sample.x*.86f) && near(copy.w, sample.w*.86f));
        CHECK(near(copy.y, (sample.y+.35f)*.865f-.35f) && near(copy.h, sample.h*.865f));
        CHECK(near(copy.advance, sample.advance*.90f));
        CHECK(copy.u0 == sample.u0 && copy.v0 == sample.v0 &&
              copy.u1 == sample.u1 && copy.v1 == sample.v1);
    }
    auto narrow = referenceFace(0.f);
    narrow['H'-' '].advance *= .95f;
    const auto adapted = font::inspect(narrow.data());
    CHECK(adapted && adapted.horizontal < .86f && near(adapted.vertical, .865f));
    CHECK(!font::inspect<Glyph>(nullptr));
    CHECK(!font::inspect(narrow.data(), 95));
    narrow[95].u1 = narrow[95].u0;
    const auto missingDegree = font::inspect(narrow.data());
    CHECK(!missingDegree);
    auto copy = sample;
    CHECK(!missingDegree.apply(copy) && copy.advance == sample.advance);
    copy.w = 0.f;
    CHECK(!adapted.apply(copy) && copy.x == sample.x);
    narrow = referenceFace(0.f);
    narrow[7].advance = std::numeric_limits<float>::quiet_NaN();
    CHECK(!font::inspect(narrow.data()));
    CHECK(font::inBand(sample, 64, 32, 256));
    CHECK(!font::inBand(sample, 65, 32, 256));
    CHECK(!font::inBand(sample, 64, 31, 256));
    CHECK(!font::inBand(sample, 0, 0, 0));
    const auto huge = (std::numeric_limits<std::size_t>::max)();
    CHECK(!font::inBand(sample, 64, huge, 256));
    std::array<unsigned char, 128> pixels{};
    pixels[31] = pixels[64] = 255;
    CHECK(font::room(pixels.data(), pixels.size(), 8, 16, 4, 32));
    pixels[63] = 1;
    CHECK(!font::room(pixels.data(), pixels.size(), 8, 16, 4, 32));
    CHECK(!font::room(pixels.data(), pixels.size(), 8, 16, 15, 16));
    CHECK(!font::room(pixels.data(), pixels.size(), 8, 16, 8, 11));
    CHECK(!font::room(pixels.data(), pixels.size()-1, 8, 16, 0, 8));
    CHECK(!font::room(pixels.data(), pixels.size(), huge, 16, 0, huge));
    CHECK(!font::room(nullptr, 0, 0, 0, 0, 0));
    return 0;
}

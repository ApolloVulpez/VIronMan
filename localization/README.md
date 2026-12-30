# 战甲 HUD 随游戏切换语言（zh-CN / en）

这是一组供插件工程接入的 C++20 头文件。公开仓库没有插件工程，因此这里的构建只生成测试程序。合入后仍需在插件中接入脚本回调、文本绘制和轮盘名称，重新构建插件才能让玩家使用。

## 语言和文本

每个插件实例在脚本线程持有一个 `GameLanguage`。可在构造时传入启动语言，例如 `"zh-CN"`；省略时默认英文。每个脚本 tick 传入以秒计的间隔，首次立即采样，之后约每秒一次。不要在绘制线程调用游戏接口。

```cpp
#include "vise_language.hpp"
#include "catalog.hpp"
#include <atomic>

struct HudText {
    viron::i18n::GameLanguage language;
    std::atomic<bool> wantsChinese{false};

    void tick(const vise_host_api_v1& api, double seconds) {
        viron::i18n::GameText sample;
        if (language.poll(api, seconds, sample))
            wantsChinese.store(language.chinese());
    }

    const char* reactor(bool fontReady, const char* original) const {
        return viron::i18n::lookup(fontReady && wantsChinese.load(), "item.reactor", original);
    }
};
```

- 游戏的暂停菜单标签优先于启动提示。读取不到标签时，使用游戏语言编号；两者都缺失时保持上次选择。编号来自游戏 1.0.2.1 的中英文实测，其他版本需复核。仅凭“設定”无法区分繁体中文和日文，需要中文编号或中文启动提示佐证。
- 中文选择简体译文；英文、其他语言和未知词条使用调用方的原文。每帧开始时取得语言及字体就绪状态的快照，测宽和绘制使用同一结果。切换时一并更新轮盘物品名称，避免缓存旧文案。原文指针由调用方持有。
- 词条以语义 ID 查找，只有后缀为 `_format` 的四条按格式串处理。座位数使用一个或两个 `int`，距地读数使用 `const char*`，马赫数使用 `double`。含百分号的普通词条按纯文本绘制。

## 字体接入

宿主提供支持中文的字形和像素。字体文件名不能表明玩家当前使用的语言。在每次创建或重建 HUD 图集时执行以下检查：

1. 对每套字体调用 `font::inspect(glyphs, count)`。输入按空格到 `~`、再接度数符号排列，共 96 个字形；字段为归一化的 `u0/v0/u1/v1` 和以 em 计的 `x/y/w/h/advance`。根据实际大写 H 的高度、中心和步进计算适配比例。
2. 对单通道紧密排列的图集，逐套检查 `fit.clearOf(firstRow, height)`，调用 `font::room` 检查预留行的容量和像素。宿主还需保证该区域没有被图标等其他资源预留。用 `font::inBand` 确认补充字形都在预留行内，再由宿主上传像素。
3. 仅对中文补充字形的副本调用 `fit.apply(copy)`。沿用原字母、数字、按键图标、对齐和动画。任一检查失败或单行缺字时，测宽和绘制一起回退到整行原文。

## 构建与测试

在仓库根目录运行。完整测试使用 VISE 1.2.2 的 `sdk/include`，示例假定 VISE 与本仓库同级。已在 MSVC x64 上验证。无需启动游戏。

```sh
cmake -S localization -B build-i18n "-DVISE_SDK_INCLUDE=../VISE/sdk/include"
cmake --build build-i18n --config Release
ctest --test-dir build-i18n -C Release --output-on-failure
```

省略 SDK 路径可单独测试词库及字体。提供 SDK 时还会用模拟的 VISE 主机测试语言切换、短暂读不到数据、轮询间隔和语言回退。这里的测试不验证游戏渲染或字体资产。

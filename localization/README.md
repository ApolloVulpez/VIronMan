# 战甲 HUD 随游戏切换语言（zh-CN / en）

[简体中文包](../plugins/VIronMan/lang/zh-CN.ini) 可直接用于 0.3.2RC1。放在插件的 `VIronMan/lang` 下，设置 `[HUD]` 的 `Language = zh-CN` 即可。模板中的 158 项均已提供，方向和单位保留原仪表缩写。字体留空，由插件选择能显示中文的字体。

0.3.2RC1 的 `auto` 读取 Windows 语言，游戏资料可能使用另一种语言。下列 C++20 接口供插件维护者接入游戏语言判断。公开仓库没有插件工程，因此这里的构建只生成测试程序。仅放入语言包不会更改现有的自动判断逻辑。

## 语言和文本

每个插件实例在脚本线程持有一个 `GameLanguage`。可在构造时传入启动语言，例如 `"zh-CN"`；省略时默认英文。每个脚本 tick 传入以秒计的间隔，首次立即采样，之后约每秒一次。不要在绘制线程调用游戏接口。

```cpp
#include "vise_language.hpp"
#include <atomic>

struct HudText {
    viron::i18n::GameLanguage language;
    std::atomic<bool> wantsChinese{false};

    void tick(const vise_host_api_v1& api, double seconds) {
        viron::i18n::GameText sample;
        if (language.poll(api, seconds, sample))
            wantsChinese.store(language.chinese());
    }

    std::string_view pack(std::string_view configured) const {
        return viron::i18n::resolvePack(configured, wantsChinese.load());
    }
};
```

- 游戏的暂停菜单标签优先于启动提示。读取不到标签时，使用游戏语言编号；两者都缺失时保持上次选择。编号来自游戏 1.0.2.1 的中英文实测，其他版本需复核。仅凭“設定”无法区分繁体中文和日文，需要中文编号或中文启动提示佐证。
- 在现有语言包加载器选择文件前调用 `pack`。仅空配置和 `auto` 参与自动选择：中文使用 `zh-CN`，其余使用 `en`。显式指定的文件名原样返回，此时返回值引用传入的配置字符串。使用现有热加载机制，仅在选择变化时重新加载，并同步更新轮盘名称。
- 每帧开始时取得语言及字体就绪状态的快照，测宽和绘制使用同一结果。游戏原生轮盘使用游戏自己的字体；缺字时沿用英文。保留原有的 `{0}` 和 `{1}` 替换规则。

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

无需 SDK 即可测试字体；提供 SDK 时还会用模拟的 VISE 主机测试语言切换、短暂读不到数据、轮询间隔和语言回退。安装 Python 3 后 CTest 还会校验中文包，也可运行 `python localization/check_pack.py path/to/en.ini` 与插件生成的英文模板逐项比较。这里的测试不验证游戏渲染或字体资产。

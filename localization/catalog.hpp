#pragma once

#include <cstddef>
#include <string_view>

namespace viron::i18n {

struct Entry {
    std::string_view id;
    const char* zh;
};

// Keep IDs sorted. Only IDs ending in _format accept printf arguments.
inline constexpr Entry kCatalog[] = {
    {"alert.armor", "战甲严重受损"},
    {"alert.terrain", "拉升！"},
    {"armor.chest", "胸部"},
    {"armor.head", "头部"},
    {"armor.integrity", "完整度"},
    {"armor.left_foot", "左脚"},
    {"armor.left_forearm", "左前臂"},
    {"armor.left_hand", "左手"},
    {"armor.left_shin", "左小腿"},
    {"armor.left_thigh", "左大腿"},
    {"armor.left_upper_arm", "左上臂"},
    {"armor.repairing", "修复中"},
    {"armor.right_foot", "右脚"},
    {"armor.right_forearm", "右前臂"},
    {"armor.right_hand", "右手"},
    {"armor.right_shin", "右小腿"},
    {"armor.right_thigh", "右大腿"},
    {"armor.right_upper_arm", "右上臂"},
    {"car.alarm", "警报器"},
    {"car.alarm_suffix", " + 警报器"},
    {"car.condition", "车况"},
    {"car.locked", "已锁"},
    {"car.none", "无"},
    {"car.occupancy_format", "已占 %d/%d"},
    {"car.occupied", "已占用"},
    {"car.occupied_format", "已占 %d"},
    {"car.price", "标价"},
    {"car.resale", "转售价"},
    {"car.seat_separator", "/"},
    {"car.seats", "座位"},
    {"car.security", "防盗"},
    {"car.speed", "极速"},
    {"car.tracker", "定位器"},
    {"car.unknown_model", "未知型号"},
    {"car.unlocked", "未锁"},
    {"combat.enemies_suffix", " / 仅敌人"},
    {"combat.lethal", "致命"},
    {"combat.nonlethal", "非致命"},
    {"combat.overheat", "过热"},
    {"combat.single", "单发"},
    {"combat.single_suffix", " / 单发"},
    {"combat.target", "目标"},
    {"combat.targets", "目标"},
    {"detail.chest", "反应堆发射蓄力光束"},
    {"detail.head_multi", "每人一枚，瞄准头部"},
    {"detail.head_single", "瞄准单个目标的头部"},
    {"detail.knee_multi", "每人一枚，瞄准膝部"},
    {"detail.knee_single", "瞄准单个目标的膝部"},
    {"detail.laser", "右腕发射切割激光"},
    {"detail.palms", "双掌交替开火"},
    {"detail.rocket_multi", "每个目标一枚火箭弹"},
    {"detail.rocket_single", "攻击准星下的目标"},
    {"detail.unarmed", "徒手"},
    {"flight.altitude", "高度"},
    {"flight.ground", "距地"},
    {"flight.ground_format", "距地 %s"},
    {"flight.ground_unknown", "距地 ---"},
    {"flight.mach", "马赫"},
    {"flight.mach_format", "%.2f 马赫"},
    {"flight.speed", "速度"},
    {"hud.assistant", "星期五"},
    {"hud.climb", "爬升"},
    {"hud.load", "过载"},
    {"hud.mode", "模式"},
    {"hud.position", "坐标"},
    {"hud.speed_graph", "速度曲线"},
    {"hud.suit", "马克 85"},
    {"hud.time", "时间"},
    {"input.mouse_left", "左键"},
    {"input.mouse_right", "右键"},
    {"item.reactor", "方舟反应堆"},
    {"loot.bills", "纸币"},
    {"loot.cash", "现金"},
    {"loot.cash_drawer", "收银抽屉"},
    {"loot.diamond", "钻石"},
    {"loot.diamonds", "钻石"},
    {"loot.gold", "黄金"},
    {"loot.jewellery", "珠宝"},
    {"loot.jewelry", "珠宝"},
    {"loot.lockbox", "带锁箱"},
    {"loot.money", "现金"},
    {"loot.painting", "画作"},
    {"loot.register", "收银机"},
    {"loot.safe", "保险柜"},
    {"loot.stash", "藏匿物"},
    {"loot.strongbox", "保险箱"},
    {"loot.supplies", "物资"},
    {"loot.treasure", "宝物"},
    {"loot.vault", "金库"},
    {"mode.drive", "驾驶"},
    {"mode.flight", "飞行"},
    {"mode.hover", "悬停"},
    {"mode.landed", "已着陆"},
    {"mode.overdrive", "超速推进"},
    {"mode.standby", "待机"},
    {"mode.supersonic", "超音速"},
    {"mode.unpowered", "无推力"},
    {"mode.walk", "步行"},
    {"notice.deploy_thruster", "正在展开推进器"},
    {"notice.enemies", "发现敌人"},
    {"notice.flight_ready", "飞行系统已就绪"},
    {"notice.friday_ready", "星期五已上线"},
    {"notice.landing", "已着陆"},
    {"notice.overdrive", "超速推进已启动"},
    {"notice.scan_off", "扫描器已关闭"},
    {"notice.scan_on", "扫描器已开启"},
    {"notice.thrust_off", "推进器已关闭"},
    {"notice.thrust_on", "推进器已启动"},
    {"notice.valuables", "发现贵重物品"},
    {"reactor.label", "方舟反应堆"},
    {"reactor.output_double", "输出 200%"},
    {"reactor.output_normal", "输出正常"},
    {"reactor.output_quad", "输出 400%"},
    {"scan.animal", "动物"},
    {"scan.civilian", "平民"},
    {"scan.driver", "驾驶员"},
    {"scan.dying", "濒死"},
    {"scan.enemy", "敌人"},
    {"scan.incapacitated", "失去行动能力"},
    {"scan.no_vitals", "无生命体征"},
    {"scan.passenger", "乘客"},
    {"scan.valuables", "贵重物品"},
    {"scan.value", "高价值"},
    {"scan.value_prefix", "高价值  "},
    {"security.advanced", "高级"},
    {"security.standard", "标准"},
    {"vehicle.bicycle", "自行车"},
    {"vehicle.boat", "船只"},
    {"vehicle.classic", "经典车"},
    {"vehicle.commercial", "商用车"},
    {"vehicle.compact", "小型车"},
    {"vehicle.coupe", "轿跑"},
    {"vehicle.emergency", "应急车"},
    {"vehicle.generic", "载具"},
    {"vehicle.helicopter", "直升机"},
    {"vehicle.industrial", "工业车"},
    {"vehicle.military", "军用车"},
    {"vehicle.motorcycle", "摩托车"},
    {"vehicle.muscle", "肌肉车"},
    {"vehicle.offroad", "越野车"},
    {"vehicle.pickup", "皮卡"},
    {"vehicle.plane", "飞机"},
    {"vehicle.sedan", "轿车"},
    {"vehicle.service", "服务车"},
    {"vehicle.sports", "跑车"},
    {"vehicle.supercar", "超跑"},
    {"vehicle.train", "火车"},
    {"vehicle.utility", "多用途车"},
    {"vehicle.van", "厢车"},
    {"weapon.chest", "胸炮"},
    {"weapon.darts", "制导飞镖"},
    {"weapon.holster", "收起"},
    {"weapon.laser", "激光"},
    {"weapon.palms", "掌心炮"},
    {"weapon.rockets", "火箭弹"},
    {"wheel.all_visible", "视野内全部"},
    {"wheel.enemies", "仅敌人"},
    {"wheel.everyone", "所有人"},
    {"wheel.shots", "射击"},
    {"wheel.switch", "切换"},
};

inline constexpr std::size_t kCatalogSize = sizeof(kCatalog) / sizeof(kCatalog[0]);

static_assert([] {
    for (std::size_t i = 1; i < kCatalogSize; ++i) {
        if (!(kCatalog[i - 1].id < kCatalog[i].id)) return false;
    }
    return true;
}(), "Catalog IDs must be sorted and unique");

// The caller owns the fallback. Unknown IDs and non-Chinese requests preserve it.
constexpr const char* lookup(bool chinese, std::string_view id, const char* fallback) noexcept {
    if (!chinese) return fallback;
    std::size_t first = 0;
    std::size_t last = kCatalogSize;
    while (first < last) {
        const auto mid = first + (last - first) / 2;
        const auto order = id.compare(kCatalog[mid].id);
        if (order == 0) return kCatalog[mid].zh;
        if (order < 0) last = mid;
        else first = mid + 1;
    }
    return fallback;
}

} // namespace viron::i18n

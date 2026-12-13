#include "Kit.hpp"

using namespace geode::prelude;

namespace ir {
    static int getInt(matjson::Value const& js, char const* key, int fallback) {
        return static_cast<int>(js[key].asInt().unwrapOr(fallback));
    }

    static Kit parseKit(matjson::Value const& js) {
        Kit k;
        k.cube = getInt(js, "playerCube", 1);
        k.ship = getInt(js, "playerShip", 1);
        k.ball = getInt(js, "playerBall", 1);
        k.ufo = getInt(js, "playerBird", 1);
        k.wave = getInt(js, "playerDart", 1);
        k.robot = getInt(js, "playerRobot", 1);
        k.spider = getInt(js, "playerSpider", 1);
        k.swing = getInt(js, "playerSwing", 1);
        k.jetpack = getInt(js, "playerJetpack", 1);
        k.streak = getInt(js, "playerStreak", 1);
        k.death = getInt(js, "playerExplosion", 1);
        k.color1 = getInt(js, "primaryColor", 0);
        k.color2 = getInt(js, "secondaryColor", 0);
        k.glowColor = getInt(js, "glowColor", 0);
        k.glow = js["glowEnabled"].asBool().unwrapOr(false);
        k.name = js["kitName"].asString().unwrapOr("Unnamed Kit");

        // Icon Save sometimes stores names wrapped in quotes
        if (k.name.starts_with('"')) k.name = k.name.substr(1);
        if (k.name.ends_with('"')) k.name = k.name.substr(0, k.name.size() - 1);

        k.key = fmt::format(
            "{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}|{}",
            k.name, k.cube, k.ship, k.ball, k.ufo, k.wave, k.robot, k.spider, k.swing, k.jetpack,
            k.streak, k.death, k.color1, k.color2, k.glowColor, k.glow ? 1 : 0
        );
        return k;
    }

    std::vector<Kit> loadKits() {
        std::vector<Kit> kits;
        auto iks = Loader::get()->getLoadedMod(IKS_ID);
        if (!iks) return kits;

        auto saved = iks->getSavedValue<std::vector<matjson::Value>>("saved-icons-v2");
        kits.reserve(saved.size());
        for (auto const& js : saved) kits.push_back(parseKit(js));
        return kits;
    }

    std::vector<std::string> getPool(int player) {
        return Mod::get()->getSavedValue<std::vector<std::string>>(player == 0 ? "p1-kits" : "p2-kits");
    }

    void setPool(int player, std::vector<std::string> const& keys) {
        Mod::get()->setSavedValue(player == 0 ? "p1-kits" : "p2-kits", keys);
    }

    bool isEnabled() {
        return Mod::get()->getSettingValue<bool>("enabled");
    }
}

#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <vector>

namespace ir {
    // A kit saved by Icon Save (thesillydoggo.icon_kit_switcher).
    struct Kit {
        std::string name;
        std::string key; // stable identity, survives reordering/deleting kits in Icon Save
        int cube = 1, ship = 1, ball = 1, ufo = 1, wave = 1, robot = 1, spider = 1, swing = 1, jetpack = 1;
        int streak = 1, death = 1;
        int color1 = 0, color2 = 0, glowColor = 0;
        bool glow = false;
    };

    constexpr auto IKS_ID = "thesillydoggo.icon_kit_switcher";

    // Reads "saved-icons-v2" from Icon Save. Empty if Icon Save is not loaded.
    std::vector<Kit> loadKits();

    // Selected kits (by Kit::key) for a player: 0 = Player 1, 1 = Player 2.
    std::vector<std::string> getPool(int player);
    void setPool(int player, std::vector<std::string> const& keys);

    bool isEnabled();
}

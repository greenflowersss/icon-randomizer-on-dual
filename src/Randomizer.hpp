#pragma once

#include "Kit.hpp"
#include <optional>

namespace ir {
    // Kits chosen for the current attempt. Only valid for `owner`.
    struct Active {
        PlayLayer* owner = nullptr;
        std::optional<Kit> p1, p2;
    };

    Active& active();

    // The kit that applies to this PlayerObject right now, or nullptr (vanilla behaviour).
    Kit const* kitFor(PlayerObject* player);

    // Picks new kits for both players and applies them to the level's players.
    void rollAndApply(PlayLayer* layer);
}

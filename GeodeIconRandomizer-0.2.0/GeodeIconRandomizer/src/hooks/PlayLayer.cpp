#include "../Randomizer.hpp"
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(IRPlayLayer, PlayLayer) {
    void startGame() {
        PlayLayer::startGame();

        // First attempt, in case resetLevel did not run yet
        if (ir::active().owner != this) ir::rollAndApply(this);
    }

    void resetLevel() {
        PlayLayer::resetLevel();

        // Every attempt (death, restart, practice respawn)
        ir::rollAndApply(this);
    }
};

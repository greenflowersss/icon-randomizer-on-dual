#include "Randomizer.hpp"
#include <Geode/utils/random.hpp>
#include <algorithm>
#include <array>

using namespace geode::prelude;

namespace ir {
    Active& active() {
        static Active instance;
        return instance;
    }

    Kit const* kitFor(PlayerObject* player) {
        if (!player) return nullptr;

        auto layer = PlayLayer::get();
        auto& a = active();
        if (!layer || layer != a.owner) return nullptr;

        auto& slot = player->m_isSecondPlayer ? a.p2 : a.p1;
        return slot ? &*slot : nullptr;
    }

    static std::optional<Kit> pick(std::vector<Kit> const& all, int player) {
        auto keys = getPool(player);
        if (keys.empty()) return std::nullopt;

        std::vector<Kit const*> pool;
        for (auto const& kit : all) {
            if (std::find(keys.begin(), keys.end(), kit.key) != keys.end()) pool.push_back(&kit);
        }
        if (pool.empty()) return std::nullopt;

        static std::array<size_t, 2> cycle = { 0, 0 };
        static std::array<std::string, 2> last;

        size_t index = 0;
        if (Mod::get()->getSettingValue<std::string>("mode") == "Cycle") {
            index = cycle[player]++ % pool.size();
        }
        else {
            index = random::generate<size_t>(size_t(0), pool.size());
            if (pool.size() > 1 && pool[index]->key == last[player]) {
                // move to a different entry
                index = (index + 1 + random::generate<size_t>(size_t(0), pool.size() - 1)) % pool.size();
            }
        }

        last[player] = pool[index]->key;
        return *pool[index];
    }

    static void applyKit(PlayerObject* player, Kit const& kit, int index) {
        auto gm = GameManager::get();

        // Icons. The PlayerObject hooks also swap these ids whenever the game
        // re-applies them (portals, gamemode changes), so they stay on the kit.
        player->updatePlayerFrame(kit.cube);
        player->updatePlayerShipFrame(kit.ship);
        player->updatePlayerRollFrame(kit.ball);
        player->updatePlayerBirdFrame(kit.ufo);
        player->updatePlayerDartFrame(kit.wave);
        player->updatePlayerSwingFrame(kit.swing);
        player->updatePlayerJetpackFrame(kit.jetpack);
        if (player->m_robotSprite) player->m_robotSprite->updateFrame(kit.robot);
        if (player->m_spiderSprite) player->m_spiderSprite->updateFrame(kit.spider);

        // Colors and glow
        player->setColor(gm->colorForIdx(kit.color1));
        player->setSecondColor(gm->colorForIdx(kit.color2));
        player->m_hasGlow = kit.glow;
        if (kit.glow) player->enableCustomGlowColor(gm->colorForIdx(kit.glowColor));
        else player->disableCustomGlowColor();
        player->updateGlowColor();
        player->updatePlayerGlow();

        // Trail: only rebuilt when it actually changes
        static std::array<int, 2> lastStreak = { -1, -1 };
        static PlayLayer* lastLayer = nullptr;
        auto layer = PlayLayer::get();
        if (layer != lastLayer) {
            lastLayer = layer;
            lastStreak = { -1, -1 };
        }

        if (Mod::get()->getSettingValue<bool>("apply-trail") && lastStreak[index] != kit.streak) {
            lastStreak[index] = kit.streak;
            player->m_playerStreak = kit.streak;
            player->setupStreak();
        }
    }

    void rollAndApply(PlayLayer* layer) {
        auto& a = active();
        a.owner = layer;
        a.p1.reset();
        a.p2.reset();

        if (!layer || !isEnabled()) return;

        auto kits = loadKits();
        if (kits.empty()) return;

        a.p1 = pick(kits, 0);
        a.p2 = pick(kits, 1);

        if (a.p1 && layer->m_player1) applyKit(layer->m_player1, *a.p1, 0);
        if (a.p2 && layer->m_player2) applyKit(layer->m_player2, *a.p2, 1);
    }
}

#include "../Randomizer.hpp"
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(IRPlayerObject, PlayerObject) {
    // Whenever the game (re)applies an icon id, use the kit's id for this player.
    void updatePlayerFrame(int frame) {
        auto kit = ir::kitFor(this);
        PlayerObject::updatePlayerFrame(kit ? kit->cube : frame);
    }

    void updatePlayerShipFrame(int frame) {
        auto kit = ir::kitFor(this);
        PlayerObject::updatePlayerShipFrame(kit ? kit->ship : frame);
    }

    void updatePlayerRollFrame(int frame) {
        auto kit = ir::kitFor(this);
        PlayerObject::updatePlayerRollFrame(kit ? kit->ball : frame);
    }

    void updatePlayerBirdFrame(int frame) {
        auto kit = ir::kitFor(this);
        PlayerObject::updatePlayerBirdFrame(kit ? kit->ufo : frame);
    }

    void updatePlayerDartFrame(int frame) {
        auto kit = ir::kitFor(this);
        PlayerObject::updatePlayerDartFrame(kit ? kit->wave : frame);
    }

    void updatePlayerSwingFrame(int frame) {
        auto kit = ir::kitFor(this);
        PlayerObject::updatePlayerSwingFrame(kit ? kit->swing : frame);
    }

    void updatePlayerJetpackFrame(int frame) {
        auto kit = ir::kitFor(this);
        PlayerObject::updatePlayerJetpackFrame(kit ? kit->jetpack : frame);
    }

    void toggleRobotMode(bool enable, bool noEffects) {
        PlayerObject::toggleRobotMode(enable, noEffects);
        if (!enable || !m_robotSprite) return;
        if (auto kit = ir::kitFor(this)) m_robotSprite->updateFrame(kit->robot);
    }

    void toggleSpiderMode(bool enable, bool noEffects) {
        PlayerObject::toggleSpiderMode(enable, noEffects);
        if (!enable || !m_spiderSprite) return;
        if (auto kit = ir::kitFor(this)) m_spiderSprite->updateFrame(kit->spider);
    }

    void playDeathEffect() {
        auto kit = ir::kitFor(this);
        if (!kit) return PlayerObject::playDeathEffect();

        auto gm = GameManager::get();
        auto previous = gm->getPlayerDeathEffect();
        gm->setPlayerDeathEffect(kit->death);
        PlayerObject::playDeathEffect();
        gm->setPlayerDeathEffect(previous);
    }

    void setupStreak() {
        auto kit = Mod::get()->getSettingValue<bool>("apply-trail") ? ir::kitFor(this) : nullptr;
        if (!kit) return PlayerObject::setupStreak();

        auto gm = GameManager::get();
        auto previous = gm->getPlayerStreak();
        gm->setPlayerStreak(kit->streak);
        m_playerStreak = kit->streak;
        PlayerObject::setupStreak();
        gm->setPlayerStreak(previous);
    }
};

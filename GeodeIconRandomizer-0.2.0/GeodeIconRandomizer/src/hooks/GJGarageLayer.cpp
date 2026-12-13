#include "../IRPopup.hpp"
#include <Geode/modify/GJGarageLayer.hpp>

using namespace geode::prelude;

class $modify(IRGarageLayer, GJGarageLayer) {
    bool init() {
        if (!GJGarageLayer::init()) return false;

        auto sprite = CCSprite::create("random_cube.png"_spr);
        if (!sprite) sprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");

        auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(IRGarageLayer::onIconRandomizer));
        button->setID("icon-randomizer-button"_spr);

        if (auto shardsMenu = this->getChildByID("shards-menu")) {
            shardsMenu->addChild(button);
            shardsMenu->updateLayout();
        }
        else {
            auto winSize = CCDirector::get()->getWinSize();
            auto menu = CCMenu::create();
            menu->setID("icon-randomizer-menu"_spr);
            menu->setPosition({ winSize.width - 25.f, winSize.height / 2.f });
            menu->addChild(button);
            this->addChild(menu);
        }

        return true;
    }

    void onIconRandomizer(CCObject*) {
        if (auto popup = IRPopup::create()) popup->show();
    }
};

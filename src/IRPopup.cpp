#include "IRPopup.hpp"
#include <algorithm>

using namespace geode::prelude;

IRPopup* IRPopup::create() {
    auto ret = new IRPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool IRPopup::init() {
    if (!Popup::init(380.f, 250.f)) return false;

    this->setID("IRPopup");
    this->setTitle("Icon Randomizer");

    m_kits = ir::loadKits();
    m_pools[0] = ir::getPool(0);
    m_pools[1] = ir::getPool(1);

    if (m_kits.empty()) {
        auto none = CCLabelBMFont::create("No kits saved in Icon Save", "bigFont.fnt");
        none->setScale(0.5f);
        none->setPosition({ 190.f, 135.f });
        m_mainLayer->addChild(none);

        auto hint = CCLabelBMFont::create("Save kits with Icon Save to add kits", "chatFont.fnt");
        hint->setScale(0.8f);
        hint->setPosition({ 190.f, 112.f });
        m_mainLayer->addChild(hint);
    }
    else {
        auto info = CCLabelBMFont::create(fmt::format("{} kits from Icon Save", m_kits.size()).c_str(), "chatFont.fnt");
        info->setScale(0.8f);
        info->setPosition({ 120.f, 205.f });
        m_mainLayer->addChild(info);

        for (int p = 0; p < 2; p++) {
            auto header = CCLabelBMFont::create(p == 0 ? "P1" : "P2", "goldFont.fnt");
            header->setScale(0.5f);
            header->setPosition({ p == 0 ? 290.f : 338.f, 205.f });
            m_mainLayer->addChild(header);
        }

        // Page arrows
        auto prevSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        auto prevButton = CCMenuItemSpriteExtra::create(prevSprite, this, menu_selector(IRPopup::onPrev));
        prevButton->setPosition({ 12.f, 125.f });
        m_buttonMenu->addChild(prevButton);

        auto nextSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        nextSprite->setFlipX(true);
        auto nextButton = CCMenuItemSpriteExtra::create(nextSprite, this, menu_selector(IRPopup::onNext));
        nextButton->setPosition({ 368.f, 125.f });
        m_buttonMenu->addChild(nextButton);

        m_pageLabel = CCLabelBMFont::create("", "goldFont.fnt");
        m_pageLabel->setScale(0.5f);
        m_pageLabel->setPosition({ 345.f, 24.f });
        m_mainLayer->addChild(m_pageLabel);

        // Bulk buttons
        auto allP1 = CCMenuItemSpriteExtra::create(ButtonSprite::create("All P1", 0.6f), this, menu_selector(IRPopup::onAllP1));
        allP1->setPosition({ 115.f, 24.f });
        m_buttonMenu->addChild(allP1);

        auto allP2 = CCMenuItemSpriteExtra::create(ButtonSprite::create("All P2", 0.6f), this, menu_selector(IRPopup::onAllP2));
        allP2->setPosition({ 185.f, 24.f });
        m_buttonMenu->addChild(allP2);

        auto clear = CCMenuItemSpriteExtra::create(ButtonSprite::create("Clear", 0.6f), this, menu_selector(IRPopup::onClear));
        clear->setPosition({ 250.f, 24.f });
        m_buttonMenu->addChild(clear);
    }

    // Enabled toggle
    auto enabled = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(IRPopup::onEnabled), 0.6f);
    enabled->setPosition({ 30.f, 24.f });
    enabled->toggle(ir::isEnabled());
    m_buttonMenu->addChild(enabled);

    auto enabledLabel = CCLabelBMFont::create("On", "bigFont.fnt");
    enabledLabel->setScale(0.4f);
    enabledLabel->setAnchorPoint({ 0.f, 0.5f });
    enabledLabel->setPosition({ 46.f, 24.f });
    m_mainLayer->addChild(enabledLabel);

    this->buildPage();
    return true;
}

size_t IRPopup::pageCount() const {
    return std::max<size_t>(1, (m_kits.size() + PER_PAGE - 1) / PER_PAGE);
}

bool IRPopup::inPool(int player, std::string const& key) const {
    auto const& pool = m_pools[player];
    return std::find(pool.begin(), pool.end(), key) != pool.end();
}

void IRPopup::savePools() {
    ir::setPool(0, m_pools[0]);
    ir::setPool(1, m_pools[1]);
}

void IRPopup::buildPage() {
    if (m_page) m_page->removeFromParent();
    m_page = CCNode::create();
    m_mainLayer->addChild(m_page);

    auto menu = CCMenu::create();
    menu->setPosition({ 0.f, 0.f });
    m_page->addChild(menu);

    size_t start = m_pageIndex * PER_PAGE;
    for (size_t i = 0; i < PER_PAGE && start + i < m_kits.size(); i++) {
        size_t index = start + i;
        float y = 178.f - static_cast<float>(i) * 24.f;

        auto label = CCLabelBMFont::create(m_kits[index].name.c_str(), "chatFont.fnt");
        label->setAnchorPoint({ 0.f, 0.5f });
        label->setPosition({ 30.f, y });
        float width = std::max(label->getContentSize().width, 1.f);
        label->setScale(std::min(0.8f, 220.f / width));
        m_page->addChild(label);

        for (int p = 0; p < 2; p++) {
            auto toggler = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(IRPopup::onToggleKit), 0.6f);
            toggler->setPosition({ p == 0 ? 290.f : 338.f, y });
            toggler->setTag(static_cast<int>(index) * 2 + p);
            toggler->toggle(this->inPool(p, m_kits[index].key));
            menu->addChild(toggler);
        }
    }

    if (m_pageLabel) {
        m_pageLabel->setString(fmt::format("{}/{}", m_pageIndex + 1, this->pageCount()).c_str());
    }
}

void IRPopup::onToggleKit(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    int tag = toggler->getTag();
    size_t index = static_cast<size_t>(tag / 2);
    int player = tag % 2;
    if (index >= m_kits.size()) return;

    // The callback runs before the toggler flips, so the new state is the opposite
    bool nowOn = !toggler->isToggled();
    auto const& key = m_kits[index].key;
    auto& pool = m_pools[player];

    pool.erase(std::remove(pool.begin(), pool.end(), key), pool.end());
    if (nowOn) pool.push_back(key);

    this->savePools();
}

void IRPopup::onEnabled(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    Mod::get()->setSettingValue<bool>("enabled", !toggler->isToggled());
}

void IRPopup::onPrev(CCObject*) {
    if (m_pageIndex == 0) return;
    m_pageIndex--;
    this->buildPage();
}

void IRPopup::onNext(CCObject*) {
    if (m_pageIndex + 1 >= this->pageCount()) return;
    m_pageIndex++;
    this->buildPage();
}

void IRPopup::onAllP1(CCObject*) {
    m_pools[0].clear();
    for (auto const& kit : m_kits) m_pools[0].push_back(kit.key);
    this->savePools();
    this->buildPage();
}

void IRPopup::onAllP2(CCObject*) {
    m_pools[1].clear();
    for (auto const& kit : m_kits) m_pools[1].push_back(kit.key);
    this->savePools();
    this->buildPage();
}

void IRPopup::onClear(CCObject*) {
    m_pools[0].clear();
    m_pools[1].clear();
    this->savePools();
    this->buildPage();
}

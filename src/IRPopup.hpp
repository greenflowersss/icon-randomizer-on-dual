#pragma once

#include "Kit.hpp"
#include <Geode/ui/Popup.hpp>
#include <array>

class IRPopup : public geode::Popup {
protected:
    static constexpr size_t PER_PAGE = 6;

    std::vector<ir::Kit> m_kits;
    std::array<std::vector<std::string>, 2> m_pools;
    cocos2d::CCNode* m_page = nullptr;
    cocos2d::CCLabelBMFont* m_pageLabel = nullptr;
    size_t m_pageIndex = 0;

    bool init();
    size_t pageCount() const;
    bool inPool(int player, std::string const& key) const;
    void savePools();
    void buildPage();

    void onToggleKit(cocos2d::CCObject*);
    void onEnabled(cocos2d::CCObject*);
    void onPrev(cocos2d::CCObject*);
    void onNext(cocos2d::CCObject*);
    void onAllP1(cocos2d::CCObject*);
    void onAllP2(cocos2d::CCObject*);
    void onClear(cocos2d::CCObject*);

public:
    static IRPopup* create();
};

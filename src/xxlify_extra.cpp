#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <vector>
#include <string>

using namespace geode::prelude;

static int g_selectedExtremeX = 0;

static std::string getExtremeDurationText(int xCount) {
    if (xCount < 2) return "";
    if (xCount == 2) return "XXL (2X): > 4 mins";
    if (xCount == 3) return "XXXL (3X): > 8 mins";
    if (xCount == 4) return "XXXXL (4X): > 16 mins";
    if (xCount == 5) return "XXXXXL (5X): > 32 mins";
    if (xCount == 6) return "XXXXXXL (6X): > 1h 4m";
    if (xCount == 7) return "X7L (7X): > 2h 8m";
    if (xCount == 8) return "X8L (8X): > 4h 16m";
    if (xCount == 9) return "X9L (9X): > 8h 32m";
    if (xCount == 10) return "X10L (10X): > 17h 4m";
    if (xCount == 11) return "X11L (11X): > 1d 10h";
    if (xCount == 12) return "X12L (12X): > 2d 20h";
    if (xCount == 13) return "X13L (13X): > 5d 16h";
    if (xCount == 14) return "X14L (14X): > 11d 9h";
    if (xCount == 15) return "X15L (15X): > 22d 18h";
    if (xCount == 16) return "X16L (16X): > 45d 12h";
    if (xCount == 17) return "X17L (17X): > 91 days";
    if (xCount == 18) return "X18L (18X): > 182 days";
    if (xCount == 19) return "X19L (19X): > 364 days";
    if (xCount == 25) return "X25L (25X): > 64 yrs (Game Limit)";
    if (xCount == 100) return "X100L (100X): > 2.41 Septillion yrs";

    double years = std::pow(2.0, xCount - 19);
    if (years < 1e6) {
        return fmt::format("X{}L ({}X): > {:.0f} yrs", xCount, xCount, years);
    }
    return fmt::format("X{}L ({}X): > {:.2e} yrs", xCount, xCount, years);
}

class $modify(MoreThingsSearchLayer, LevelSearchLayer) {
    struct Fields {
        CCLabelBMFont* m_xLabel = nullptr;
        CCMenuItemSpriteExtra* m_nextXBtn = nullptr;
        CCMenuItemSpriteExtra* m_prevXBtn = nullptr;
        CCMenu* m_extraQuickMenu = nullptr;
    };

    bool init(int type) {
        if (!LevelSearchLayer::init(type)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        if (auto lengthFilterMenu = this->getChildByID("length-filter-menu")) {
            auto nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
            nextSpr->setColor({ 255, 215, 0 });
            nextSpr->setScale(0.55f);
            nextSpr->setFlipX(true);

            auto nextBtn = CCMenuItemSpriteExtra::create(
                nextSpr,
                this,
                menu_selector(MoreThingsSearchLayer::onNextExtremeX)
            );
            nextBtn->setPosition({ 215.f, 0.f });
            lengthFilterMenu->addChild(nextBtn);
            m_fields->m_nextXBtn = nextBtn;

            auto prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
            prevSpr->setColor({ 255, 215, 0 });
            prevSpr->setScale(0.55f);

            auto prevBtn = CCMenuItemSpriteExtra::create(
                prevSpr,
                this,
                menu_selector(MoreThingsSearchLayer::onPrevExtremeX)
            );
            prevBtn->setPosition({ -215.f, 0.f });
            prevBtn->setVisible(false);
            lengthFilterMenu->addChild(prevBtn);
            m_fields->m_prevXBtn = prevBtn;

            auto xLbl = CCLabelBMFont::create("", "goldFont.fnt");
            xLbl->setScale(0.48f);
            xLbl->setPosition({ winSize.width / 2, 16.f });
            this->addChild(xLbl);
            m_fields->m_xLabel = xLbl;
        }

        this->setupQuickSearchExtras();
        this->schedule(schedule_selector(MoreThingsSearchLayer::updateQuickSearchVisibility), 0.1f);
        return true;
    }

    void setupQuickSearchExtras() {
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({ winSize.width / 2, winSize.height / 2 + 28.f });
        menu->setVisible(false);
        this->addChild(menu, 10);
        m_fields->m_extraQuickMenu = menu;

        auto makeBtn = [&](const char* text, const char* bg, CCPoint pos, SEL_MenuHandler cb) {
            auto spr = ButtonSprite::create(text, "goldFont.fnt", bg, 0.55f);
            spr->setScale(0.85f);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, cb);
            btn->setPosition(pos);
            menu->addChild(btn);
        };

        makeBtn("CHALLENGES", "GJ_button_01.png", { -105.f, 26.f }, menu_selector(MoreThingsSearchLayer::onQuickChallenges));
        makeBtn("THUMBNAILS", "GJ_button_05.png", { 105.f, 26.f }, menu_selector(MoreThingsSearchLayer::onQuickThumbnails));
        makeBtn("MASHUPS", "GJ_button_02.png", { -105.f, -26.f }, menu_selector(MoreThingsSearchLayer::onQuickMashups));
        makeBtn("100X MARATHON", "GJ_button_06.png", { 105.f, -26.f }, menu_selector(MoreThingsSearchLayer::onQuickMarathon));
    }

    void updateQuickSearchVisibility(float) {
        if (!m_fields->m_extraQuickMenu) return;
        if (auto otherMenu = this->getChildByID("other-filter-menu")) {
            m_fields->m_extraQuickMenu->setVisible(otherMenu->isVisible());
        }
    }

    void updateExtremeXDisplay() {
        if (!m_fields->m_xLabel) return;
        if (g_selectedExtremeX < 2) {
            m_fields->m_xLabel->setString("");
            if (m_fields->m_prevXBtn) m_fields->m_prevXBtn->setVisible(false);
            if (m_fields->m_nextXBtn) m_fields->m_nextXBtn->setVisible(true);
        } else {
            m_fields->m_xLabel->setString(getExtremeDurationText(g_selectedExtremeX).c_str());
            if (m_fields->m_prevXBtn) m_fields->m_prevXBtn->setVisible(true);
            if (m_fields->m_nextXBtn) m_fields->m_nextXBtn->setVisible(g_selectedExtremeX < 100);
        }
    }

    void onNextExtremeX(CCObject*) {
        if (g_selectedExtremeX < 2) g_selectedExtremeX = 2;
        else if (g_selectedExtremeX < 100) g_selectedExtremeX++;
        this->updateExtremeXDisplay();
    }

    void onPrevExtremeX(CCObject*) {
        if (g_selectedExtremeX > 2) g_selectedExtremeX--;
        else g_selectedExtremeX = 0;
        this->updateExtremeXDisplay();
    }

    void runSearchQuery(const std::string& query) {
        auto searchObj = GJSearchObject::create(SearchType::Search, query);
        auto browser = LevelBrowserLayer::scene(searchObj);
        CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, browser));
    }

    void onQuickChallenges(CCObject*) {
        this->runSearchQuery("Challenge");
    }

    void onQuickThumbnails(CCObject*) {
        this->runSearchQuery("152933940,153352608,152940672");
    }

    void onQuickMashups(CCObject*) {
        this->runSearchQuery("Bloodbath");
    }

    void onQuickMarathon(CCObject*) {
        g_selectedExtremeX = 4;
        this->updateExtremeXDisplay();
        auto searchObj = GJSearchObject::create(SearchType::Search, "");
        searchObj->m_lenFilter = "4";
        auto browser = LevelBrowserLayer::scene(searchObj);
        CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, browser));
    }
};

class $modify(MoreThingsExtremeInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (level && level->m_levelLength == 4) {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            int xBadge = g_selectedExtremeX >= 2 ? g_selectedExtremeX : 2;
            auto lbl = CCLabelBMFont::create(getExtremeDurationText(xBadge).c_str(), "goldFont.fnt");
            lbl->setScale(0.38f);
            lbl->setPosition({ winSize.width / 2, winSize.height - 68.f });
            this->addChild(lbl, 10);
        }
        return true;
    }
};

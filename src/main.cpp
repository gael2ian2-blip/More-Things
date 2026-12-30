#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "mod_previews.hpp"
#include "more_icons_tp.hpp"
#include <vector>
#include <string>

using namespace geode::prelude;

struct MenuState {
    int layoutType = 0;
    int currentTheme = 0;
    ccColor3B panelColor = { 30, 20, 55 };
    ccColor3B accentColor = { 145, 70, 245 };

    bool expandModPreviews = true;
    bool autoJukeboxIndex = true;
    bool moreIconsImporter = true;

    std::vector<std::string> customTabs = { "Favoritos" };
    int selectedTab = 0;
} g_menu;

class MoreThingsMenuPopup : public geode::Popup<> {
protected:
    CCScale9Sprite* m_bgPanel = nullptr;
    CCLayer* m_contentArea = nullptr;
    TextInput* m_tabInput = nullptr;

    bool setup() override {
        this->setTitle(fmt::format("More Things {}", Mod::get()->getVersion().toString()));
        auto winSize = m_mainLayer->getContentSize();

        m_bgPanel = CCScale9Sprite::create("square02b_001.png");
        m_bgPanel->setColor(g_menu.panelColor);
        m_bgPanel->setOpacity(220);
        m_bgPanel->setContentSize({ 390.f, 210.f });
        m_bgPanel->setPosition({ winSize.width / 2, winSize.height / 2 - 5.f });
        m_mainLayer->addChild(m_bgPanel);

        m_contentArea = CCLayer::create();
        m_mainLayer->addChild(m_contentArea);

        this->rebuildLayout();
        return true;
    }

    void rebuildLayout() {
        m_contentArea->removeAllChildren();
        m_bgPanel->setColor(g_menu.panelColor);
        auto winSize = m_mainLayer->getContentSize();

        auto menu = CCMenu::create();
        menu->setPosition({ 0.f, 0.f });
        m_contentArea->addChild(menu);

        if (g_menu.layoutType == 0) {
            auto col1 = CCScale9Sprite::create("square02b_001.png");
            col1->setColor({ 15, 15, 25 });
            col1->setOpacity(170);
            col1->setContentSize({ 180.f, 185.f });
            col1->setPosition({ winSize.width / 2 - 98.f, winSize.height / 2 - 5.f });
            m_contentArea->addChild(col1);

            auto col2 = CCScale9Sprite::create("square02b_001.png");
            col2->setColor({ 15, 15, 25 });
            col2->setOpacity(170);
            col2->setContentSize({ 180.f, 185.f });
            col2->setPosition({ winSize.width / 2 + 98.f, winSize.height / 2 - 5.f });
            m_contentArea->addChild(col2);

            auto h1 = CCLabelBMFont::create("Modules", "goldFont.fnt");
            h1->setScale(0.55f);
            h1->setPosition({ winSize.width / 2 - 98.f, winSize.height / 2 + 75.f });
            m_contentArea->addChild(h1);

            auto h2 = CCLabelBMFont::create("Interface & Tabs", "goldFont.fnt");
            h2->setScale(0.55f);
            h2->setPosition({ winSize.width / 2 + 98.f, winSize.height / 2 + 75.f });
            m_contentArea->addChild(h2);

            this->buildModulesButtons(menu, winSize.width / 2 - 98.f, winSize.height / 2 + 45.f);
            this->buildInterfaceButtons(menu, winSize.width / 2 + 98.f, winSize.height / 2 + 45.f);
        } else {
            float startX = winSize.width / 2 - 140.f;
            float tabY = winSize.height / 2 + 82.f;

            std::vector<std::string> allTabs = { "Modules", "Interface" };
            for (const auto& t : g_menu.customTabs) allTabs.push_back(t);

            for (size_t i = 0; i < allTabs.size(); ++i) {
                auto spr = ButtonSprite::create(
                    allTabs[i].c_str(),
                    "goldFont.fnt",
                    g_menu.selectedTab == (int)i ? "GJ_button_02.png" : "GJ_button_04.png",
                    0.5f
                );
                auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(MoreThingsMenuPopup::onSelectTab));
                btn->setTag((int)i);
                btn->setPosition({ startX + (i * 75.f), tabY });
                menu->addChild(btn);
            }

            if (g_menu.selectedTab == 0) {
                this->buildModulesButtons(menu, winSize.width / 2, winSize.height / 2 + 35.f);
            } else if (g_menu.selectedTab == 1) {
                this->buildInterfaceButtons(menu, winSize.width / 2, winSize.height / 2 + 35.f);
            } else {
                int customIdx = g_menu.selectedTab - 2;
                if (customIdx >= 0 && customIdx < (int)g_menu.customTabs.size()) {
                    auto lbl = CCLabelBMFont::create(
                        fmt::format("Pestana personalizada: {}", g_menu.customTabs[customIdx]).c_str(),
                        "bigFont.fnt"
                    );
                    lbl->setScale(0.45f);
                    lbl->setPosition({ winSize.width / 2, winSize.height / 2 });
                    m_contentArea->addChild(lbl);
                }
            }
        }
    }

    void buildModulesButtons(CCMenu* menu, float x, float startY) {
        auto tpSpr = ButtonSprite::create("More Icons TPs (+)", "goldFont.fnt", "GJ_button_01.png", 0.55f);
        auto tpBtn = CCMenuItemSpriteExtra::create(tpSpr, this, menu_selector(MoreThingsMenuPopup::onOpenTPs));
        tpBtn->setPosition({ x, startY });
        menu->addChild(tpBtn);

        auto prevSpr = ButtonSprite::create("Mod Previews", "goldFont.fnt", "GJ_button_05.png", 0.55f);
        auto prevBtn = CCMenuItemSpriteExtra::create(prevSpr, this, menu_selector(MoreThingsMenuPopup::onOpenPreviews));
        prevBtn->setPosition({ x, startY - 38.f });
        menu->addChild(prevBtn);

        auto jbLbl = CCLabelBMFont::create("Jukebox: HOSTED MORE THINGS", "chatFont.fnt");
        jbLbl->setColor({ 100, 220, 255 });
        jbLbl->setScale(0.55f);
        jbLbl->setPosition({ x, startY - 75.f });
        m_contentArea->addChild(jbLbl);
    }

    void buildInterfaceButtons(CCMenu* menu, float x, float startY) {
        const char* themeNames[] = { "Tema: Morado", "Tema: Eclipse", "Tema: Verde", "Tema: Rojo" };
        auto themeSpr = ButtonSprite::create(themeNames[g_menu.currentTheme], "goldFont.fnt", "GJ_button_04.png", 0.55f);
        auto themeBtn = CCMenuItemSpriteExtra::create(themeSpr, this, menu_selector(MoreThingsMenuPopup::onCycleTheme));
        themeBtn->setPosition({ x, startY });
        menu->addChild(themeBtn);

        const char* shapeText = g_menu.layoutType == 0 ? "Forma: Columnas" : "Forma: Pestanas";
        auto shapeSpr = ButtonSprite::create(shapeText, "goldFont.fnt", "GJ_button_05.png", 0.55f);
        auto shapeBtn = CCMenuItemSpriteExtra::create(shapeSpr, this, menu_selector(MoreThingsMenuPopup::onToggleLayout));
        shapeBtn->setPosition({ x, startY - 35.f });
        menu->addChild(shapeBtn);

        m_tabInput = TextInput::create(115.f, "Nueva pestana...");
        m_tabInput->setPosition({ x - 20.f, startY - 72.f });
        m_tabInput->setScale(0.85f);
        m_contentArea->addChild(m_tabInput);

        auto addSpr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        addSpr->setScale(0.55f);
        auto addBtn = CCMenuItemSpriteExtra::create(addSpr, this, menu_selector(MoreThingsMenuPopup::onAddCustomTab));
        addBtn->setPosition({ x + 65.f, startY - 72.f });
        menu->addChild(addBtn);
    }

    void onCycleTheme(CCObject*) {
        g_menu.currentTheme = (g_menu.currentTheme + 1) % 4;
        if (g_menu.currentTheme == 0) g_menu.panelColor = { 30, 20, 55 };
        else if (g_menu.currentTheme == 1) g_menu.panelColor = { 18, 22, 32 };
        else if (g_menu.currentTheme == 2) g_menu.panelColor = { 18, 45, 28 };
        else g_menu.panelColor = { 50, 18, 25 };
        this->rebuildLayout();
    }

    void onToggleLayout(CCObject*) {
        g_menu.layoutType = g_menu.layoutType == 0 ? 1 : 0;
        this->rebuildLayout();
    }

    void onSelectTab(CCObject* sender) {
        g_menu.selectedTab = sender->getTag();
        this->rebuildLayout();
    }

    void onAddCustomTab(CCObject*) {
        if (!m_tabInput) return;
        std::string name = m_tabInput->getString();
        if (!name.empty()) {
            g_menu.customTabs.push_back(name);
            this->rebuildLayout();
        }
    }

    void onOpenTPs(CCObject*) {
        TPImporterPopup::create()->show();
    }

    void onOpenPreviews(CCObject*) {
        ExpandedPreviewsPopup::create("icevl.account_id_searcher")->show();
    }

public:
    static MoreThingsMenuPopup* create() {
        auto ret = new MoreThingsMenuPopup();
        if (ret && ret->initAnchored(420.f, 260.f)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(MoreThingsMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (auto bottomMenu = this->getChildByID("bottom-menu")) {
            auto spr = CircleButtonSprite::createWithSpriteFrameName(
                "GJ_plusBtn_001.png",
                1.f,
                CircleBaseColor::Blue,
                CircleBaseSize::MediumAlt
            );
            auto btn = CCMenuItemSpriteExtra::create(
                spr,
                this,
                menu_selector(MoreThingsMenuLayer::onOpenMoreThings)
            );
            btn->setID("more-things-menu-btn");
            bottomMenu->addChild(btn);
            bottomMenu->updateLayout();
        }
        return true;
    }

    void onOpenMoreThings(CCObject*) {
        MoreThingsMenuPopup::create()->show();
    }
};

$on_mod(Loaded) {
    if (auto jukebox = Loader::get()->getLoadedMod("fleym.nongd")) {
        std::string myIndexUrl = "https://raw.githubusercontent" ".com/gael2ian2-blip/More-Things/main/jukebox_index.json";
        auto indexes = jukebox->getSavedValue<matjson::Value>("indexes");
        if (indexes.isArray()) {
            bool exists = false;
            for (const auto& item : indexes.asArray().unwrap()) {
                if (item.asString().unwrapOr("") == myIndexUrl) {exists = true;
exists = true;
break;
}
}
if (!exists) {
indexes.push(myIndexUrl);
jukebox->setSavedValue("indexes", indexes);
}
}
}
}

#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/utils/web.hpp>
#include <vector>
#include <string>

using namespace geode::prelude;

struct TPPackEntry {
    std::string id;
    std::string name;
    std::string author;
    std::string zipUrl;
    std::vector<std::string> previewIcons;
};

class TPImporterPopup : public geode::Popup<> {
protected:
    ScrollLayer* m_scrollLayer = nullptr;
    CCMenuItemSpriteExtra* m_restartBtn = nullptr;
    CCLabelBMFont* m_statusLabel = nullptr;
    TaskHolder<web::WebResponse> m_downloadListener;

    bool setup() override;
    void populateList(const std::vector<TPPackEntry>& packs);
    void onPreviewPack(CCObject* sender);
    void onInstallPack(CCObject* sender);
    void onRestartGame(CCObject* sender);
    void handlePostInstall(const std::string& packName);

public:
    static TPImporterPopup* create();
};

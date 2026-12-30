#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/utils/web.hpp>
#include <string>

using namespace geode::prelude;

class ExpandedPreviewsPopup : public geode::Popup<std::string> {
protected:
    std::string m_modId;
    int m_currentIndex = 1;
    CCSprite* m_previewSprite = nullptr;
    CCLabelBMFont* m_counterLabel = nullptr;
    CCMenuItemSpriteExtra* m_prevBtn = nullptr;
    CCMenuItemSpriteExtra* m_nextBtn = nullptr;
    EventListener<web::WebTask> m_webListener;

    bool setup(std::string modId) override;
    void loadPreviewIndex(int index);
    void displayImageFromFile(const std::filesystem::path& path);
    void onPrevImage(CCObject* sender);
    void onNextImage(CCObject* sender);

public:
    static ExpandedPreviewsPopup* create(const std::string& modId);
};

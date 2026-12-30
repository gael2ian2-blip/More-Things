#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/utils/web.hpp>
#include <string>

using namespace geode::prelude;

class ExpandedPreviewsPopup : public geode::Popup {
protected:
    std::string m_modId;
    int m_currentIndex = 1;
    CCSprite* m_previewSprite = nullptr;
    CCLabelBMFont* m_counterLabel = nullptr;
    CCMenuItemSpriteExtra* m_prevBtn = nullptr;
    CCMenuItemSpriteExtra* m_nextBtn = nullptr;
    TaskHolder<web::WebResponse> m_webListener;

    bool init(std::string modId);
    void loadPreviewIndex(int index);
    void displayImageFromFile(const std::string& pathStr);
    void onPrevImage(CCObject* sender);
    void onNextImage(CCObject* sender);

public:
    static ExpandedPreviewsPopup* create(const std::string& modId);
};

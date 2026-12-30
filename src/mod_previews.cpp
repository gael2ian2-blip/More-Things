#include "mod_previews.hpp"

ExpandedPreviewsPopup* ExpandedPreviewsPopup::create(const std::string& modId) {
    auto ret = new ExpandedPreviewsPopup();
    if (ret && ret->initAnchored(380.f, 250.f, modId)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool ExpandedPreviewsPopup::setup(std::string modId) {
    m_modId = modId;
    this->setTitle(fmt::format("Previews: {}", m_modId));

    auto winSize = m_mainLayer->getContentSize();

    auto frameBg = CCScale9Sprite::create("square02b_001.png");
    frameBg->setColor({ 0, 0, 0 });
    frameBg->setOpacity(110);
    frameBg->setContentSize({ 310.f, 165.f });
    frameBg->setPosition({ winSize.width / 2, winSize.height / 2 + 8.f });
    m_mainLayer->addChild(frameBg);

    m_counterLabel = CCLabelBMFont::create("Cargando preview #1...", "goldFont.fnt");
    m_counterLabel->setScale(0.55f);
    m_counterLabel->setPosition({ winSize.width / 2, 24.f });
    m_mainLayer->addChild(m_counterLabel);

    auto prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
    prevSpr->setScale(0.75f);
    m_prevBtn = CCMenuItemSpriteExtra::create(prevSpr, this, menu_selector(ExpandedPreviewsPopup::onPrevImage));
    m_prevBtn->setPosition({ 22.f, winSize.height / 2 + 8.f });
    m_buttonMenu->addChild(m_prevBtn);

    auto nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
    nextSpr->setScale(0.75f);
    nextSpr->setFlipX(true);
    m_nextBtn = CCMenuItemSpriteExtra::create(nextSpr, this, menu_selector(ExpandedPreviewsPopup::onNextImage));
    m_nextBtn->setPosition({ winSize.width - 22.f, winSize.height / 2 + 8.f });
    m_buttonMenu->addChild(m_nextBtn);

    loadPreviewIndex(1);
    return true;
}

void ExpandedPreviewsPopup::loadPreviewIndex(int index) {
    if (index < 1) index = 1;
    m_currentIndex = index;
    m_prevBtn->setVisible(m_currentIndex > 1);
    m_counterLabel->setString(fmt::format("Cargando preview #{}...", m_currentIndex).c_str());

    std::string url = fmt::format(
        "https://raw.githubusercontent" ".com/gael2ian2-blip/More-Things/main/previews/{}/preview-{}.webp",
        m_modId,
        m_currentIndex
    );

    auto cacheDir = Mod::get()->getSaveDir() / "previews_cache" / m_modId;
    std::filesystem::create_directories(cacheDir);
    auto localFile = cacheDir / fmt::format("preview-{}.webp", m_currentIndex);

    if (std::filesystem::exists(localFile)) {
        this->displayImageFromFile(localFile);
        return;
    }

    auto req = web::WebRequest();
    m_webListener.bind([this, localFile, index](web::WebTask::Event* e) {
        if (web::WebResponse* res = e->getValue()) {
            if (res->ok()) {
                if (res->into(localFile)) {
                    this->displayImageFromFile(localFile);
                }
            } else {
                if (index > 1) {
                    m_counterLabel->setString(fmt::format("Fin de galeria ({} imagenes)", index - 1).c_str());
                    m_currentIndex = index - 1;
                    m_nextBtn->setVisible(false);
                } else {
                    m_counterLabel->setString("Este mod aun no tiene previews en More Things.");
                    m_nextBtn->setVisible(false);
                }
            }
        }
    });
    m_webListener.setFilter(req.get(url));
}

void ExpandedPreviewsPopup::displayImageFromFile(const std::filesystem::path& path) {
    if (m_previewSprite) {
        m_previewSprite->removeFromParent();
        m_previewSprite = nullptr;
    }

    m_previewSprite = CCSprite::create(path.string().c_str());
    if (m_previewSprite) {
        auto winSize = m_mainLayer->getContentSize();
        float maxW = 300.f;
        float maxH = 155.f;
        float scaleX = maxW / m_previewSprite->getContentWidth();
        float scaleY = maxH / m_previewSprite->getContentHeight();
        m_previewSprite->setScale(std::min(scaleX, scaleY));
        m_previewSprite->setPosition({ winSize.width / 2, winSize.height / 2 + 8.f });
        m_mainLayer->addChild(m_previewSprite);

        m_nextBtn->setVisible(true);
        m_counterLabel->setString(fmt::format("Preview #{} (More Things Gallery)", m_currentIndex).c_str());
    }
}

void ExpandedPreviewsPopup::onPrevImage(CCObject*) {
    if (m_currentIndex > 1) {
        loadPreviewIndex(m_currentIndex - 1);
    }
}

void ExpandedPreviewsPopup::onNextImage(CCObject*) {
    loadPreviewIndex(m_currentIndex + 1);
}

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/utils/web.hpp>
#include <asp/fs.hpp>

using namespace geode::prelude;

class $modify(MoreThingsThumbnailLayer, LevelInfoLayer) {
    struct Fields {
        TaskHolder<web::WebResponse> m_thumbListener;
        CCSprite* m_thumbSprite = nullptr;
    };

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (!level || level->m_levelID <= 0) return true;

        int levelId = level->m_levelID;
        auto cacheDir = Mod::get()->getSaveDir() / "thumbnails_cache";
        (void)asp::fs::createDirAll(cacheDir);
        auto localFile = cacheDir / fmt::format("{}.webp", levelId);

        if (localFile.exists()) {
            this->applyThumbnail(localFile.string());
            return true;
        }

        std::string url = fmt::format(
            "https://raw.githubusercontent" ".com/gael2ian2-blip/More-Things/main/thumbnails/{}.webp",
            levelId
        );

        auto req = web::WebRequest();
        m_fields->m_thumbListener.spawn(
            req.get(url),
            [this, localFile](web::WebResponse res) {
                if (res.ok() && res.into(localFile)) {
                    this->applyThumbnail(localFile.string());
                }
            }
        );

        return true;
    }

    void applyThumbnail(const std::string& pathStr) {
        if (m_fields->m_thumbSprite) {
            m_fields->m_thumbSprite->removeFromParent();
            m_fields->m_thumbSprite = nullptr;
        }

        auto spr = CCSprite::create(pathStr.c_str());
        if (!spr) return;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        float scaleX = winSize.width / spr->getContentWidth();
        float scaleY = winSize.height / spr->getContentHeight();
        spr->setScale(std::max(scaleX, scaleY));
        spr->setPosition(winSize / 2);
        spr->setOpacity(115);
        spr->setZOrder(-1);

        this->addChild(spr);
        m_fields->m_thumbSprite = spr;
    }
};

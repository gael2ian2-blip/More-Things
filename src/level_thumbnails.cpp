#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/utils/web.hpp>

using namespace geode::prelude;

class $modify(MoreThingsThumbnailLayer, LevelInfoLayer) {
    struct Fields {
        EventListener<web::WebTask> m_thumbListener;
        CCSprite* m_thumbSprite = nullptr;
    };

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (!level || level->m_levelID <= 0) return true;

        int levelId = level->m_levelID;
        auto cacheDir = Mod::get()->getSaveDir() / "thumbnails_cache";
        std::filesystem::create_directories(cacheDir);
        auto localFile = cacheDir / fmt::format("{}.webp", levelId);

        if (std::filesystem::exists(localFile)) {
            this->applyThumbnail(localFile);
            return true;
        }

        std::string url = fmt::format(
            "https://raw.githubusercontent" ".com/gael2ian2-blip/More-Things/main/thumbnails/{}.webp",
            levelId
        );

        auto req = web::WebRequest();
        m_fields->m_thumbListener.bind([this, localFile](web::WebTask::Event* e) {
            if (web::WebResponse* res = e->getValue()) {
                if (res->ok() && res->into(localFile)) {
                    this->applyThumbnail(localFile);
                }
            }
        });
        m_fields->m_thumbListener.setFilter(req.get(url));

        return true;
    }

    void applyThumbnail(const std::filesystem::path& path) {
        if (m_fields->m_thumbSprite) {
            m_fields->m_thumbSprite->removeFromParent();
            m_fields->m_thumbSprite = nullptr;
        }

        auto spr = CCSprite::create(path.string().c_str());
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

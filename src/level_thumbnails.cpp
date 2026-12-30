#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/utils/web.hpp>
#include <asp/fs.hpp>

using namespace geode::prelude;

static void downloadOrApplyThumb(CCNode* target, int levelId, bool isCell, TaskHolder<web::WebResponse>& holder) {
    if (!target || levelId <= 0) return;

    auto cacheDir = Mod::get()->getSaveDir() / "thumbnails_cache";
    (void)asp::fs::createDirAll(cacheDir);
    auto localFile = cacheDir / fmt::format("{}.webp", levelId);

    auto applyFn = [target, isCell](const std::string& pathStr) {
        if (target->getChildByID("more-things-thumb")) return;

        auto spr = CCSprite::create(pathStr.c_str());
        if (!spr) return;

        spr->setID("more-things-thumb");
        if (isCell) {
            auto size = target->getContentSize();
            float scaleX = size.width / spr->getContentWidth();
            float scaleY = size.height / spr->getContentHeight();
            spr->setScale(std::max(scaleX, scaleY));
            spr->setPosition(size / 2);
            spr->setOpacity(75);
            spr->setZOrder(-1);
        } else {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            float scaleX = winSize.width / spr->getContentWidth();
            float scaleY = winSize.height / spr->getContentHeight();
            spr->setScale(std::max(scaleX, scaleY));
            spr->setPosition(winSize / 2);
            spr->setOpacity(115);
            spr->setZOrder(-1);
        }
        target->addChild(spr);
    };

    if (localFile.exists()) {
        applyFn(localFile.string());
        return;
    }

    std::string url = fmt::format(
        "https://raw.githubusercontent" ".com/gael2ian2-blip/More-Things/main/thumbnails/{}.webp",
        levelId
    );

    auto req = web::WebRequest();
    holder.spawn(
        req.get(url),
        [localFile, applyFn](web::WebResponse res) {
            if (res.ok() && res.into(localFile)) {
                applyFn(localFile.string());
            }
        }
    );
}

class $modify(MoreThingsThumbnailInfoLayer, LevelInfoLayer) {
    struct Fields {
        TaskHolder<web::WebResponse> m_thumbListener;
    };

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;
        if (level) {
            downloadOrApplyThumb(this, level->m_levelID, false, m_fields->m_thumbListener);
        }
        return true;
    }
};

class $modify(MoreThingsThumbnailCell, LevelCell) {
    struct Fields {
        TaskHolder<web::WebResponse> m_cellThumbListener;
    };

    void loadCustomLevelCell() {
        LevelCell::loadCustomLevelCell();
        if (m_level) {
            downloadOrApplyThumb(this, m_level->m_levelID, true, m_fields->m_cellThumbListener);
        }
    }
};

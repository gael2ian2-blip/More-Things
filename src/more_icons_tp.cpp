#include "more_icons_tp.hpp"
#include <Geode/modify/CCLayer.hpp>
#include <Geode/utils/file.hpp>

TPImporterPopup* TPImporterPopup::create() {
    auto ret = new TPImporterPopup();
    if (ret && ret->initAnchored(380.f, 260.f)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool TPImporterPopup::setup() {
    // Título dinámico con la versión actual de More Things
    std::string title = fmt::format("More Things {}", Mod::get()->getVersion().toString());
    this->setTitle(title);

    auto winSize = m_mainLayer->getContentSize();

    // Fondo de lista deslizable
    auto listBg = CCScale9Sprite::create("square02b_001.png");
    listBg->setColor({ 0, 0, 0 });
    listBg->setOpacity(90);
    listBg->setContentSize({ 330.f, 165.f });
    listBg->setPosition({ winSize.width / 2, winSize.height / 2 + 10.f });
    m_mainLayer->addChild(listBg);

    m_scrollLayer = ScrollLayer::create({ 320.f, 155.f });
    m_scrollLayer->setPosition({ (winSize.width - 320.f) / 2, (winSize.height - 155.f) / 2 + 10.f });
    m_mainLayer->addChild(m_scrollLayer);

    // Texto de estado / instrucciones para Texture Loader
    m_statusLabel = CCLabelBMFont::create("Selecciona un Texture Pack para instalar sus iconos", "chatFont.fnt");
    m_statusLabel->setScale(0.55f);
    m_statusLabel->setPosition({ winSize.width / 2, 46.f });
    m_mainLayer->addChild(m_statusLabel);

    // Botón Restart Now (solo visible si NO tiene Texture Loader)
    auto restartSpr = ButtonSprite::create("Restart Now", "goldFont.fnt", "GJ_button_01.png", 0.75f);
    m_restartBtn = CCMenuItemSpriteExtra::create(restartSpr, this, menu_selector(TPImporterPopup::onRestartGame));
    m_restartBtn->setPosition({ winSize.width / 2, 22.f });
    m_restartBtn->setVisible(false);
    m_buttonMenu->addChild(m_restartBtn);

    std::string baseUrl = "https://raw.githubusercontent.com/gael2ian2-blip/More-Things/main/packs/";
    std::vector<TPPackEntry> defaultPacks = {
        { "desire_vit12", "Desire of Vit12", "FreadFries", baseUrl + "desire_vit12.zip", {"player_01", "ship_01"} },
        { "gael7soy_pack", "Gael7Soy Pack Mejorado", "Gael7Soy", baseUrl + "gael7soy_pack.zip", {"player_02", "wave_01"} }
    };

    populateList(defaultPacks);
    return true;
}

void TPImporterPopup::populateList(const std::vector<TPPackEntry>& packs) {
    auto content = m_scrollLayer->m_contentLayer;
    content->removeAllChildren();

    float rowHeight = 42.f;
    float totalHeight = std::max(155.f, packs.size() * rowHeight);
    content->setContentSize({ 320.f, totalHeight });

    for (size_t i = 0; i < packs.size(); ++i) {
        const auto& pack = packs[i];
        float yPos = totalHeight - (i * rowHeight) - (rowHeight / 2);

        auto rowBg = CCScale9Sprite::create("square02b_001.png");
        rowBg->setColor({ 40, 40, 55 });
        rowBg->setOpacity(150);
        rowBg->setContentSize({ 312.f, 36.f });
        rowBg->setPosition({ 160.f, yPos });
        content->addChild(rowBg);

        auto nameLbl = CCLabelBMFont::create(pack.name.c_str(), "bigFont.fnt");
        nameLbl->setScale(0.45f);
        nameLbl->setAnchorPoint({ 0.f, 0.5f });
        nameLbl->setPosition({ 14.f, yPos + 5.f });
        content->addChild(nameLbl);

        auto authorLbl = CCLabelBMFont::create(fmt::format("by {}", pack.author).c_str(), "goldFont.fnt");
        authorLbl->setScale(0.38f);
        authorLbl->setAnchorPoint({ 0.f, 0.5f });
        authorLbl->setPosition({ 14.f, yPos - 8.f });
        content->addChild(authorLbl);

        auto rowMenu = CCMenu::create();
        rowMenu->setPosition({ 0.f, 0.f });
        content->addChild(rowMenu);

        // Botón verde nativo de descarga (sin texto "Instalar")
        auto dlSpr = CCSprite::createWithSpriteFrameName("GJ_downloadBtn_001.png");
        dlSpr->setScale(0.65f);
        auto dlBtn = CCMenuItemSpriteExtra::create(dlSpr, this, menu_selector(TPImporterPopup::onInstallPack));
        dlBtn->setPosition({ 290.f, yPos });
        dlBtn->setUserObject("pack_url", CCString::create(pack.zipUrl));
        dlBtn->setUserObject("pack_name", CCString::create(pack.name));
        rowMenu->addChild(dlBtn);

        // Botón flecha/ojo para explorar íconos del pack
        auto viewSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        viewSpr->setScale(0.55f);
        viewSpr->setFlipX(true);
        auto viewBtn = CCMenuItemSpriteExtra::create(viewSpr, this, menu_selector(TPImporterPopup::onPreviewPack));
        viewBtn->setPosition({ 255.f, yPos });
        viewBtn->setUserObject("pack_name", CCString::create(pack.name));
        rowMenu->addChild(viewBtn);
    }

    m_scrollLayer->moveToTop();
}

void TPImporterPopup::onPreviewPack(CCObject* sender) {
    auto btn = static_cast<CCMenuItemSpriteExtra*>(sender);
    auto name = static_cast<CCString*>(btn->getUserObject("pack_name"))->getCString();
    FLAlertLayer::create(
        name,
        "Vista previa de iconos incluidos en este Texture Pack.\nPresiona el boton verde de descarga para instalarlos.",
        "OK"
    )->show();
}

void TPImporterPopup::onInstallPack(CCObject* sender) {
    auto btn = static_cast<CCMenuItemSpriteExtra*>(sender);
    std::string url = static_cast<CCString*>(btn->getUserObject("pack_url"))->getCString();
    std::string packName = static_cast<CCString*>(btn->getUserObject("pack_name"))->getCString();

    m_statusLabel->setString(fmt::format("Descargando {}...", packName).c_str());

    // Cambia el sprite del botón a palomita verde al completar
    auto checkSpr = CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png");
    checkSpr->setScale(0.75f);
    btn->setNormalImage(checkSpr);

    // Determinar carpeta destino según si Texture Loader está activo
    bool hasTextureLoader = Loader::get()->isModLoaded("geode.texture-loader");
    std::filesystem::path targetDir;

    if (hasTextureLoader) {
        auto tlMod = Loader::get()->getLoadedMod("geode.texture-loader");
        targetDir = tlMod->getConfigDir() / "packs" / "More Things Icons Installed" / "icons";
    } else {
        auto miMod = Loader::get()->getLoadedMod("hiimjustin000.more_icons");
        targetDir = miMod->getConfigDir() / "icon";
    }

    std::filesystem::create_directories(targetDir);

    // Descarga real del .zip en segundo plano
    auto req = web::WebRequest();
    m_downloadListener.bind([this, targetDir, packName](web::WebTask::Event* e) {
        if (web::WebResponse* res = e->getValue()) {
            if (res->ok()) {
                auto zipPath = targetDir.parent_path() / "temp_pack.zip";
                auto writeRes = res->into(zipPath);
                if (writeRes) {
                    (void)file::Unzip::intoDir(zipPath, targetDir, true);
                    std::filesystem::remove(zipPath);
                    this->handlePostInstall(packName);
                }
            } else {
                m_statusLabel->setString("Error al descargar el pack desde GitHub.");
            }
        }
    });
    m_downloadListener.setFilter(req.get(url));
}

void TPImporterPopup::handlePostInstall(const std::string& packName) {
    bool hasTextureLoader = Loader::get()->isModLoaded("geode.texture-loader");

    if (hasTextureLoader) {
        // Oculta Restart Now y muestra instrucción exacta de Texture Loader
        m_restartBtn->setVisible(false);
        m_statusLabel->setString("Revisa tus texturas: arrastra 'More Things Icons Installed' arriba en Applied!");
        FLAlertLayer::create(
            "More Things - Texturas Listas",
            "Abre tus <cg>Texture Packs</c>, busca <cy>More Things Icons Installed</c> en Available, arrastralo hasta <cg>Applied</c> (arriba para darle prioridad) y dale a <cj>Apply</c>.",
            "Entendido"
        )->show();
    } else {
        // Muestra botón Restart Now
        m_restartBtn->setVisible(true);
        m_statusLabel->setString("Iconos instalados en More Icons! Reinicia el juego para aplicarlos.");
    }
}

void TPImporterPopup::onRestartGame(CCObject*) {
    geode::utils::game::restart();
}

// Inyección del botón '+' en la esquina inferior izquierda del popup de More Icons
class $modify(MoreIconsHookLayer, CCLayer) {
    bool init() {
        if (!CCLayer::init()) return false;

        // Detecta cuando se abre el popup de More Icons
        this->scheduleOnce(schedule_selector(MoreIconsHookLayer::injectPlusButton), 0.05f);
        return true;
    }

    void injectPlusButton(float) {
        if (!Loader::get()->isModLoaded("hiimjustin000.more_icons")) return;

        // Busca el nodo principal del popup de More Icons por su ID o estructura
        if (auto mainLayer = this->getChildByID("main-layer")) {
            if (auto btnMenu = mainLayer->getChildByID("button-menu")) {
                if (btnMenu->getChildByID("more-things-plus-btn")) return;

                auto plusSpr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
                plusSpr->setScale(0.75f);

                auto plusBtn = CCMenuItemSpriteExtra::create(
                    plusSpr,
                    this,
                    menu_selector(MoreIconsHookLayer::onOpenTPImporter)
                );
                plusBtn->setID("more-things-plus-btn");
                // Esquina inferior izquierda como en tu boceto
                plusBtn->setPosition({ 28.f, 28.f });
                btnMenu->addChild(plusBtn);
            }
        }
    }

    void onOpenTPImporter(CCObject*) {
        TPImporterPopup::create()->show();
    }
};

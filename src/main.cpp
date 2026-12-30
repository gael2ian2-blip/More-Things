#include <Geode/Geode.hpp>
#include <imgui-cocos.hpp>
#include "mod_previews.hpp"
#include "more_icons_tp.hpp"
#include <vector>
#include <string>

using namespace geode::prelude;

struct MenuState {
    bool isOpen = false;
    int layoutType = 0;
    int currentTheme = 0;
    ImVec4 accentColor = ImVec4(0.55f, 0.25f, 0.95f, 1.00f);
    ImVec4 bgColor = ImVec4(0.08f, 0.08f, 0.11f, 0.94f);
    
    bool expandModPreviews = true;
    bool autoJukeboxIndex = true;
    bool moreIconsImporter = true;

    std::vector<std::string> customTabs = { "Favoritos" };
    char newTabName[64] = "";
} g_menu;

void applyTheme(int themeIdx) {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.FrameRounding = 5.0f;
    style.WindowBorderSize = 1.0f;

    if (themeIdx == 0) {
        g_menu.accentColor = ImVec4(0.55f, 0.25f, 0.95f, 1.00f);
        g_menu.bgColor = ImVec4(0.08f, 0.08f, 0.11f, 0.94f);
    } else if (themeIdx == 1) {
        g_menu.accentColor = ImVec4(0.20f, 0.60f, 1.00f, 1.00f);
        g_menu.bgColor = ImVec4(0.06f, 0.06f, 0.08f, 0.96f);
    } else if (themeIdx == 2) {
        g_menu.accentColor = ImVec4(0.78f, 0.63f, 0.96f, 1.00f);
        g_menu.bgColor = ImVec4(0.14f, 0.15f, 0.23f, 0.95f);
    } else if (themeIdx == 3) {
        g_menu.accentColor = ImVec4(0.18f, 0.80f, 0.44f, 1.00f);
        g_menu.bgColor = ImVec4(0.07f, 0.09f, 0.07f, 0.95f);
    }

    style.Colors[ImGuiCol_WindowBg] = g_menu.bgColor;
    style.Colors[ImGuiCol_TitleBgActive] = g_menu.accentColor;
    style.Colors[ImGuiCol_CheckMark] = g_menu.accentColor;
    style.Colors[ImGuiCol_Button] = ImVec4(g_menu.accentColor.x, g_menu.accentColor.y, g_menu.accentColor.z, 0.65f);
    style.Colors[ImGuiCol_ButtonHovered] = g_menu.accentColor;
    style.Colors[ImGuiCol_TabActive] = g_menu.accentColor;
}

void drawInterfaceSettings() {
    const char* themes[] = { "More Things", "Eclipse Dark", "Catppuccin Macchiato", "MegaHack Green", "Custom RGB" };
    if (ImGui::Combo("Theme", &g_menu.currentTheme, themes, IM_ARRAYSIZE(themes))) {
        if (g_menu.currentTheme < 4) applyTheme(g_menu.currentTheme);
    }

    if (ImGui::ColorEdit4("Accent Color", (float*)&g_menu.accentColor)) {
        g_menu.currentTheme = 4;
        ImGui::GetStyle().Colors[ImGuiCol_TitleBgActive] = g_menu.accentColor;
        ImGui::GetStyle().Colors[ImGuiCol_CheckMark] = g_menu.accentColor;
    }

    const char* layouts[] = { "Columnas (MegaHack)", "Tabbed (Pestañas)" };
    ImGui::Combo("Layout Type", &g_menu.layoutType, layouts, IM_ARRAYSIZE(layouts));

    ImGui::Separator();
    ImGui::Text("Añadir Pestaña Personalizada:");
    ImGui::InputText("##newtab", g_menu.newTabName, sizeof(g_menu.newTabName));
    ImGui::SameLine();
    if (ImGui::Button("+ Añadir") && strlen(g_menu.newTabName) > 0) {
        g_menu.customTabs.push_back(std::string(g_menu.newTabName));
        g_menu.newTabName[0] = '\0';
    }
}

void drawModulesContent() {
    ImGui::Checkbox("Mod Previews Expandidas (ImagePlus)", &g_menu.expandModPreviews);
    ImGui::Checkbox("Jukebox Extra (Hosted: More Things)", &g_menu.autoJukeboxIndex);
    ImGui::Checkbox("Botón '+' TPs en More Icons", &g_menu.moreIconsImporter);

    ImGui::Separator();
    if (ImGui::Button("Abrir Importador de TPs")) {
        TPImporterPopup::create()->show();
    }
    if (ImGui::Button("Abrir Previews: Account ID Searcher")) {
        ExpandedPreviewsPopup::create("icevl.account_id_searcher")->show();
    }
}

void renderMoreThingsMenu() {
    if (!g_menu.isOpen) return;

    if (g_menu.layoutType == 0) {
        ImGui::SetNextWindowSize(ImVec2(270, 260), ImGuiCond_FirstUseEver);
        ImGui::Begin("More Things - Modules");
        drawModulesContent();
        ImGui::End();

        ImGui::SetNextWindowSize(ImVec2(280, 260), ImGuiCond_FirstUseEver);
        ImGui::Begin("Interface");
        drawInterfaceSettings();
        ImGui::End();

        for (const auto& tabName : g_menu.customTabs) {
            ImGui::SetNextWindowSize(ImVec2(230, 180), ImGuiCond_FirstUseEver);
            ImGui::Begin(tabName.c_str());
            ImGui::TextDisabled("Pestaña personalizada");
            ImGui::End();
        }
    } else {
        ImGui::SetNextWindowSize(ImVec2(480, 340), ImGuiCond_FirstUseEver);
        if (ImGui::Begin("More Things v1.0.0 - Gael7Soy", &g_menu.isOpen)) {
            if (ImGui::BeginTabBar("MoreThingsTabs")) {
                if (ImGui::BeginTabItem("Modules")) {
                    drawModulesContent();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Interface")) {
                    drawInterfaceSettings();
                    ImGui::EndTabItem();
                }
                for (const auto& tabName : g_menu.customTabs) {
                    if (ImGui::BeginTabItem(tabName.c_str())) {
                        ImGui::Text("Contenido de: %s", tabName.c_str());
                        ImGui::EndTabItem();
                    }
                }
                ImGui::EndTabBar();
            }
        }
        ImGui::End();
    }
}

$on_mod(Loaded) {
    ImGuiCocos::get().setup([] {
        applyTheme(0);
    }).draw([] {
        if (ImGui::IsKeyPressed(ImGuiKey_Tab, false)) {
            g_menu.isOpen = !g_menu.isOpen;
        }
        renderMoreThingsMenu();
    });

    if (auto jukebox = Loader::get()->getLoadedMod("fleym.nongd")) {
        std::string myIndexUrl = "https://raw.githubusercontent" ".com/gael2ian2-blip/More-Things/main/jukebox_index.json";
        auto indexes = jukebox->getSavedValue<matjson::Value>("indexes");
        if (indexes.isArray()) {
            bool exists = false;
            for (const auto& item : indexes.asArray().unwrap()) {
                if (item.asString().unwrapOr("") == myIndexUrl) {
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

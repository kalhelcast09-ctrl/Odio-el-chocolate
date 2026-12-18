#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/GameLevelManager.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;
static int g_mode = 0;

std::string makeCourse(int seed, int diff, bool plat) {
    int r = plat ? 90 : (seed * 41) % 255, g = plat ? 40 : (seed * 83) % 160, b = plat ? 130 : 180 + (seed * 29) % 75;
    std::string d = fmt::format(
        "kS38,1_{}_2_{}_3_{}_11_255_12_255_13_255_4_-1_6_1000_7_1_15_1_18_0_8_1|"
        "1_0_2_102_3_255_11_255_12_255_13_255_4_-1_6_1001_7_1_15_1_18_0_8_1|,"
        "kA13,0,kA15,0,kA16,0,kA14,,kA6,{},kA7,{},kA17,1,kA18,0,kS39,0,kA2,0,kA3,0,kA8,0,kA4,0,kA9,0,kA10,0,kA22,{};",
        r, g, b, (seed % 10) + 1, (seed % 8) + 1, plat ? 1 : 0
    );
    int x = 360;
    for (int i = 0; i < 14 + diff * 4; ++i) {
        int p = (seed + i) % 4;
        if (plat) {
            d += fmt::format("1,1,2,{},3,15;1,1,2,{},3,45;", x, x + 60);
            if (p == 1 || diff >= 5) d += fmt::format("1,8,2,{},3,75;", x + 60);
            if (p == 2) d += fmt::format("1,1,2,{},3,105;", x + 150);
            x += 240;
        } else {
            if (p == 0) {
                d += fmt::format("1,8,2,{},3,15;", x);
                if (diff >= 5) d += fmt::format("1,8,2,{},3,15;", x + 30);
                if (diff == 6) d += fmt::format("1,8,2,{},3,15;", x + 60);
            } else if (p == 1) d += fmt::format("1,1,2,{},3,15;1,1,2,{},3,45;", x, x + 90);
            else if (p == 2) d += fmt::format("1,35,2,{},3,15;1,8,2,{},3,15;", x, x + 60);
            else d += fmt::format("1,36,2,{},3,75;1,8,2,{},3,15;", x, x + 30);
            x += (diff >= 5) ? 260 : 300;
        }
    }
    return d;
}

GJGameLevel* makeLevel(int idx) {
    bool isEn = Mod::get()->getSettingValue<std::string>("idioma") == "en";
    auto lvl = GJGameLevel::create();
    lvl->m_levelType = GJLevelType::Saved;
    lvl->m_levelID = 9000 + idx;
    bool plat = (idx >= 94);
    int local = (idx < 34) ? idx : (idx < 94 ? idx - 34 : idx - 94);
    std::string prefix = (idx < 34) ? (isEn ? "Classic" : "Clasico") : (idx < 94 ? "The Galaxy" : (isEn ? "Cacao Fortress" : "Fortaleza Cacao"));
    lvl->m_levelName = fmt::format("{} #{}", prefix, local + 1);
    if (idx == 11) lvl->m_levelName = isEn ? "Childish Ridiculous" : "Ridiculos Infantiles";
    if (idx == 33) lvl->m_levelName = isEn ? "I Hate Chocolate" : "Odio el Chocolate";
    if (idx == 93) lvl->m_levelName = isEn ? "The Strawberry Empress" : "La Emperatriz de Fresa";
    if (idx == 153) lvl->m_levelName = isEn ? "The Queen Hates Chocolate" : "La Reina Odia el Chocolate";

    bool demon = (idx < 34 && (local == 11 || local == 18 || local == 23 || local == 28 || local == 31 || local == 33))
              || (idx >= 34 && idx < 94 && (((local + 1) % 5 == 0) || local == 27 || local == 33 || local == 41 || local == 48 || local == 53 || local == 59))
              || (idx >= 94 && (local == 19 || local == 29 || local == 39 || local == 49 || local == 59));

    int diff = demon ? 6 : std::min(5, 1 + (local / 10));
    lvl->m_stars = demon ? 10 : std::min(9, 2 + (local / 6));
    lvl->m_audioTrack = idx % 22;
    g_mode = (idx % 9) + 1;
    if (demon) { lvl->m_demon = 1; lvl->m_demonDifficulty = (local >= 50 || local == 33) ? 6 : 3; }
    else lvl->m_difficulty = static_cast<GJDifficulty>(diff);
    lvl->m_levelString = makeCourse(idx + 1, diff, plat);
    return lvl;
}

class $modify(ModIcons, GameManager) {
    bool isIconUnlocked(int id, IconType t) {
        if ((t == IconType::Cube && id <= 40) || (t == IconType::Ship && id <= 20) || (t == IconType::Ball && id <= 10) ||
            (t == IconType::Ufo && id <= 19) || (t == IconType::Wave && id <= 30) || (t == IconType::Robot && id <= 24) ||
            (t == IconType::Spider && id <= 20)) return true;
        return GameManager::isIconUnlocked(id, t);
    }
    bool isColorUnlocked(int id, UnlockType t) { return true; }
};

class $modify(ModPlayer, PlayerObject) {
    bool pushButton(PlayerButton btn) {
        bool res = PlayerObject::pushButton(btn);
        if (btn == PlayerButton::Jump && g_mode > 0) {
            if (g_mode == 1) this->setYVelocity(11.5, 0);
            else if (g_mode == 2) this->setYVelocity(-12.0, 0);
            else if (g_mode == 3) this->flipGravity(!m_isUpsideDown, true);
            else if (g_mode == 4) this->m_position.x += 55.0f;
            else if (g_mode == 5) this->setYVelocity(13.5, 0);
            else if (g_mode == 6) this->setYVelocity(14.5, 0);
            else if (g_mode == 7) this->setYVelocity(7.5, 0);
            else if (g_mode == 8) { this->m_position.x += 85.0f; this->m_position.y += 30.0f; }
            else if (g_mode == 9) this->setYVelocity(6.5, 0);
        }
        return res;
    }
};

class $modify(ModMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        if (auto m = this->getChildByID("right-side-menu")) {
            auto btn = CCMenuItemSpriteExtra::create(
                CircleButtonSprite::createWithSpriteFrameName("GJ_starsIcon_001.png", 1.0f, CircleBaseColor::Pink, CircleBaseSize::Medium),
                this, menu_selector(ModMenu::onPlayAll)
            );
            btn->setID("odio-chocolate-btn"_spr);
            m->addChild(btn);
            m->updateLayout();
        }
        return true;
    }
    void onPlayAll(CCObject*) {
        int cur = Mod::get()->getSavedValue<int>("lvl_154", 0);
        auto lvl = makeLevel(cur);
        Mod::get()->setSavedValue<int>("lvl_154", (cur + 1) % 154);
        CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.3f, PlayLayer::scene(lvl, false, false)));
    }
};

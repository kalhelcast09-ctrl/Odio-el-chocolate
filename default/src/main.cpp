#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/GameLevelManager.hpp>

using namespace geode::prelude;

std::string tr(std::string const& key) {
    bool isEn = Mod::get()->getSettingValue<std::string>("idioma") == "en";
    if (key == "adv_title") return isEn ? "Adventure Mode" : "Modo Adventure";
    if (key == "npc_name") return isEn ? "Pink Cat NPC (Anti-Cacao)" : "NPC Gatita Rosa (Anti-Cacao)";
    if (key == "npc_rant") return isEn
        ? "I hate chocolate! And if any of my friends like it, they are childish ridiculous losers!"
        : "Odio el chocolate! Y si a uno de mis amigos le gusta, son unos ridiculos infantiles!";
    return key;
}

class $modify(OdioChocolateLevels, GameLevelManager) {
    GJGameLevel* getMainLevel(int levelID, bool dontGetLevelString) {
        auto level = GameLevelManager::getMainLevel(levelID, dontGetLevelString);
        if (!level) return nullptr;

        if (levelID == 1) {
            level->m_levelName = "Cacao Cero";
            level->m_stars = 2;
            level->m_difficulty = GJDifficulty::Easy;
            if (!dontGetLevelString) {
                level->m_levelString = "kS38,1_40_2_125_3_255_11_255_12_255_13_255_4_-1_6_1000_7_1_15_1_18_0_8_1|1_0_2_102_3_255_11_255_12_255_13_255_4_-1_6_1001_7_1_15_1_18_0_8_1|,kA13,0,kA15,0,kA16,0,kA14,,kA6,1,kA7,1,kA17,1,kA18,0,kS39,0,kA2,0,kA3,0,kA8,0,kA4,0,kA9,0,kA10,0,kA22,0,kA23,0,kA24,0,kA25,0,kA27,1,kA40,1,kA41,1,kA42,1,kA21,0,kA11,0;1,1,2,300,3,15;1,8,2,450,3,15;1,1,2,600,3,45;1,8,2,750,3,15;1,8,2,780,3,15;1,1,2,950,3,75;1,8,2,1100,3,15;1,13,2,1250,3,45;1,8,2,1400,3,15;";
            }
        } else if (levelID == 2) {
            level->m_levelName = "Fresa Suprema";
            level->m_stars = 3;
            level->m_difficulty = GJDifficulty::Normal;
            if (!dontGetLevelString) {
                level->m_levelString = "kS38,1_255_2_100_3_180_11_255_12_255_13_255_4_-1_6_1000_7_1_15_1_18_0_8_1|,kA13,0,kA15,0,kA16,0,kA14,,kA6,2,kA7,2,kA17,1,kA18,0,kS39,0,kA2,0,kA3,0,kA8,0,kA4,0,kA9,0,kA10,0,kA22,0,kA23,0,kA24,0,kA25,0,kA27,1,kA40,1,kA41,1,kA42,1,kA21,0,kA11,0;1,8,2,330,3,15;1,8,2,360,3,15;1,1,2,510,3,45;1,8,2,660,3,15;1,12,2,800,3,75;1,8,2,1000,3,15;1,8,2,1200,3,135;1,10,2,1450,3,45;";
            }
        } else if (levelID == 3) {
            level->m_levelName = "Ridiculos Infantiles";
            level->m_stars = 10;
            level->m_demon = 1;
            level->m_demonDifficulty = 3;
            if (!dontGetLevelString) {
                level->m_levelString = "kS38,1_255_2_20_3_80_11_255_12_255_13_255_4_-1_6_1000_7_1_15_1_18_0_8_1|,kA13,0,kA15,0,kA16,0,kA14,,kA6,3,kA7,3,kA17,1,kA18,0,kS39,0,kA2,0,kA3,0,kA8,0,kA4,0,kA9,0,kA10,0,kA22,0,kA23,0,kA24,0,kA25,0,kA27,1,kA40,1,kA41,1,kA42,1,kA21,0,kA11,0;1,8,2,300,3,15;1,8,2,330,3,15;1,8,2,360,3,15;1,13,2,520,3,75;1,8,2,680,3,15;1,8,2,710,3,15;1,8,2,740,3,15;1,47,2,900,3,75;1,8,2,1100,3,15;1,8,2,1130,3,15;";
            }
        }
        return level;
    }
};

class $modify(OdioChocolateMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (auto bottomMenu = this->getChildByID("bottom-menu")) {
            auto npcBtn = CCMenuItemSpriteExtra::create(
                CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png"),
                this,
                menu_selector(OdioChocolateMenu::onNpcButton)
            );
            npcBtn->setID("boton-npc"_spr);
            bottomMenu->addChild(npcBtn);
            bottomMenu->updateLayout();
        }

        if (auto rightMenu = this->getChildByID("right-side-menu")) {
            auto spr = CircleButtonSprite::createWithSpriteFrameName(
                "GJ_starsIcon_001.png", 1.0f, CircleBaseColor::Pink, CircleBaseSize::Medium
            );
            auto advBtn = CCMenuItemSpriteExtra::create(
                spr, this, menu_selector(OdioChocolateMenu::onAdventureBtn)
            );
            advBtn->setID("adventure-mode-btn"_spr);
            rightMenu->addChild(advBtn);
            rightMenu->updateLayout();
        }

        return true;
    }

    void onNpcButton(CCObject*) {
        FLAlertLayer::create(
            tr("npc_name").c_str(),
            tr("npc_rant"),
            "GG!"
        )->show();
    }

    void onAdventureBtn(CCObject*) {
        auto scene = LevelSelectLayer::scene(0);
        CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.3f, scene));
    }
};


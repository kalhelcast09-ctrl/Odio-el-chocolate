        isDemon = ((localIdx + 1) % 5 == 0) || localIdx == 27 || localIdx == 30 || localIdx == 33 || localIdx == 36 || localIdx == 38 || localIdx == 41 || localIdx == 43 || localIdx == 45 || localIdx == 48 || localIdx == 50 || localIdx == 53 || localIdx == 55 || localIdx == 59;
        demonDiff = (localIdx >= 53) ? 6 : (localIdx >= 43 ? 5 : 3);
    } else {
        isDemon = (localIdx == 19 || localIdx == 29 || localIdx == 39 || localIdx == 49 || localIdx == 59);
        demonDiff = (localIdx == 59) ? 6 : (localIdx == 49 ? 5 : 3);
    }

    int diff = isDemon ? 6 : std::min(5, 1 + (localIdx / 10));
    level->m_stars = isDemon ? 10 : std::min(9, 2 + (localIdx / 6));
    level->m_audioTrack = globalIdx % 22;
    g_activeCustomMode = (globalIdx % 9) + 1;

    if (isDemon) {
        level->m_demon = 1;
        level->m_demonDifficulty = demonDiff;
    } else {
        level->m_difficulty = static_cast<GJDifficulty>(diff);
    }
    level->m_levelString = generateCourse(globalIdx + 1, diff, platformer);
    return level;
}

class $modify(OdioChocolateIcons, GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        if (type == IconType::Cube && id >= 1 && id <= 40) return true;
        if (type == IconType::Ship && id >= 1 && id <= 20) return true;
        if (type == IconType::Ball && id >= 1 && id <= 10) return true;
        if (type == IconType::Ufo && id >= 1 && id <= 19) return true;
        if (type == IconType::Wave && id >= 1 && id <= 30) return true;
        if (type == IconType::Robot && id >= 1 && id <= 24) return true;
        if (type == IconType::Spider && id >= 1 && id <= 20) return true;
        return GameManager::isIconUnlocked(id, type);
    }
    bool isColorUnlocked(int id, UnlockType type) {
        return true;
    }
};

class $modify(OdioChocolateLevels, GameLevelManager) {
    GJGameLevel* getMainLevel(int levelID, bool dontGetLevelString) {
        auto level = GameLevelManager::getMainLevel(levelID, dontGetLevelString);
        if (!level) return nullptr;

        if (levelID >= 1 && levelID <= 34) {
            bool isEn = Mod::get()->getSettingValue<std::string>("idioma") == "en";
            int idx = levelID - 1;
            level->m_levelName = getLevelTitle(idx, isEn);
            bool isDemon = (idx == 11 || idx == 18 || idx == 23 || idx == 28 || idx == 31 || idx == 33);
            int diff = isDemon ? 6 : std::min(5, 1 + (idx / 6));
            level->m_stars = isDemon ? 10 : std::min(9, 2 + (idx / 4));
            level->m_audioTrack = idx % 22;
            g_activeCustomMode = (idx % 9) + 1;

            if (isDemon) {
                level->m_demon = 1;
                level->m_demonDifficulty = (idx == 33) ? 6 : (idx == 31 ? 5 : 3);
            } else {
                level->m_demon = 0;
                level->m_difficulty = static_cast<GJDifficulty>(diff);
            }

            if (!dontGetLevelString) {
                level->m_levelString = generateCourse(levelID, diff, false);
            }
        }
        return level;
    }
};

class $modify(OdioChocolatePlayer, PlayerObject) {
    bool pushButton(PlayerButton btn) {
        bool res = PlayerObject::pushButton(btn);
        if (btn == PlayerButton::Jump && g_activeCustomMode > 0) {
            switch (g_activeCustomMode) {
                case 1: this->setYVelocity(11.5, 0); break;
                case 2: this->setYVelocity(-12.0, 0); break;
                case 3: this->flipGravity(!m_isUpsideDown, true); break;
                case 4: this->m_position.x += 55.0f; break;
                case 5: this->setYVelocity(13.5, 0); break;
                case 6: this->setYVelocity(14.5, 0); break;
                case 7: this->setYVelocity(7.5, 0); break;
                case 8: this->m_position.x += 85.0f; this->m_position.y += 30.0f; break;
                case 9: this->setYVelocity(6.5, 0); break;
            }
        }
        return res;
    }
};

class $modify(OdioChocolateMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (auto rightMenu = this->getChildByID("right-side-menu")) {
            auto spr = CircleButtonSprite::createWithSpriteFrameName(
                "GJ_starsIcon_001.png", 1.0f, CircleBaseColor::Pink, CircleBaseSize::Medium
            );
            auto singleBtn = CCMenuItemSpriteExtra::create(
                spr, this, menu_selector(OdioChocolateMenu::onPlayAllLevels)
            );
            singleBtn->setID("odio-chocolate-all-btn"_spr);
            rightMenu->addChild(singleBtn);
            rightMenu->updateLayout();
        }
        return true;
    }

    void onPlayAllLevels(CCObject*) {
        int current = Mod::get()->getSavedValue<int>("current_level_154", 0);
        auto level = buildLevelByIndex(current);
        Mod::get()->setSavedValue<int>("current_level_154", (current + 1) % 154);
        CCDirector::sharedDirector()->replaceScene(
            CCTransitionFade::create(0.3f, PlayLayer::scene(level, false, false))
        );
    }
};

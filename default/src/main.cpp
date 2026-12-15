#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) {
			return false;
		}

		auto menu = this->getChildByID("bottom-menu");

		// 1. Boton del NPC Gatita Rosa
		auto npcBtn = CCMenuItemSpriteExtra::create(
			CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png"),
			this,
			menu_selector(MyMenuLayer::onNpcButton)
		);
		npcBtn->setID("npc-button"_spr);
		menu->addChild(npcBtn);

		// 2. Boton para cambiar idioma (Espanol / Ingles)
		auto langSprite = ButtonSprite::create("ES/EN", "goldFont.fnt", "GJ_button_04.png", 0.6f);
		auto langBtn = CCMenuItemSpriteExtra::create(
			langSprite,
			this,
			menu_selector(MyMenuLayer::onToggleLanguage)
		);
		langBtn->setID("lang-button"_spr);
		menu->addChild(langBtn);

		// 3. Boton de Bossfight / The Tower & The Galaxy
		auto bossSprite = ButtonSprite::create("BOSS", "goldFont.fnt", "GJ_button_06.png", 0.6f);
		auto bossBtn = CCMenuItemSpriteExtra::create(
			bossSprite,
			this,
			menu_selector(MyMenuLayer::onBossInfo)
		);
		bossBtn->setID("boss-button"_spr);
		menu->addChild(bossBtn);

		menu->updateLayout();
		return true;
	}

	void onToggleLanguage(CCObject*) {
		bool isEnglish = Mod::get()->getSavedValue<bool>("is_english", false);
		isEnglish = !isEnglish;
		Mod::get()->setSavedValue("is_english", isEnglish);

		if (isEnglish) {
			FLAlertLayer::create(
				"Language Changed",
				"Language set to <cy>English</c>!",
				"OK"
			)->show();
		} else {
			FLAlertLayer::create(
				"Idioma Cambiado",
				"Idioma cambiado a <cy>Espanol</c>!",
				"OK"
			)->show();
		}
	}

	void onNpcButton(CCObject*) {
		bool isEnglish = Mod::get()->getSavedValue<bool>("is_english", false);

		if (isEnglish) {
			FLAlertLayer::create(
				"Pink Cat NPC",
				"\"I hate chocolate and if one of my friends likes it they are childish ridiculous.\"\n\n<cy>Mod by kalhboy</c> | <cg>The Tower (20) & The Galaxy (50)</c>",
				"OK"
			)->show();
		} else {
			FLAlertLayer::create(
				"NPC Gatita Rosa",
				"\"Odio el chocolate y si uno de mis amigos les gusta son unos ridiculos infantiles.\"\n\n<cy>Mod creado por kalhboy</c> | <cg>The Tower (20) & The Galaxy (50)</c>",
				"OK"
			)->show();
		}
	}

	void onBossInfo(CCObject*) {
		bool isEnglish = Mod::get()->getSavedValue<bool>("is_english", false);

		if (isEnglish) {
			FLAlertLayer::create(
				"BOSSFIGHT: Pink Cat",
				"Prepare to fight the Pink Cat Boss!\n\n<cr>23 Main Levels (4 Demons)</c>\n<co>The Tower: 20 Platformer (5 Demons)</c>\n<cp>The Galaxy: 50 Adventure (8 Demons)</c>",
				"FIGHT!"
			)->show();
		} else {
			FLAlertLayer::create(
				"BOSSFIGHT: Gatita Rosa",
				"Preparate para pelear contra la Gatita Rosa!\n\n<cr>23 Niveles Principales (4 Demons)</c>\n<co>The Tower: 20 Plataforma (5 Demons)</c>\n<cp>The Galaxy: 50 Adventure (8 Demons)</c>",
				"A PELEAR!"
			)->show();
		}
	}
};

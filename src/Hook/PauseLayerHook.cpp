#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "../Data/State.hpp"
#include "../UI/FrameActionPopup.hpp"
#include "../UI/AutoAnalyzePopup.hpp"

using namespace geode::prelude;

class $modify(MyPauseLayer, PauseLayer) {
    static void onModify(auto& self) {
        (void)self.setHookPriorityAfterPost("PauseLayer::customSetup", "geode.node-ids");
    }

    void customSetup() {
        PauseLayer::customSetup();
        loadModData();

        auto spr = CCSprite::createWithSpriteFrameName("GJ_timeIcon_001.png");
        if (!spr) return;
        spr->setScale(0.8f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(MyPauseLayer::onOpenEditor)
        );
        btn->setID("frame-editor-btn"_spr);

        auto autoSpr = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
        if (!autoSpr) autoSpr = CCSprite::createWithSpriteFrameName("GJ_timeIcon_001.png");
        autoSpr->setScale(0.8f);

        auto autoBtn = CCMenuItemSpriteExtra::create(
            autoSpr,
            this,
            menu_selector(MyPauseLayer::onOpenAuto)
        );
        autoBtn->setID("frame-auto-btn"_spr);

        auto rightMenu = this->getChildByID("right-button-menu");
        if (!rightMenu) {
            rightMenu = this->getChildByIDRecursive("right-button-menu");
        }

        if (rightMenu) {
            rightMenu->addChild(btn);
            rightMenu->addChild(autoBtn);
            rightMenu->updateLayout();
        }
        else {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->setID("frame-editor-fallback-menu"_spr);
            fallbackMenu->setPosition({ winSize.width - 36.f, winSize.height / 2.f });
            fallbackMenu->addChild(btn);
            autoBtn->setPosition({ 0.f, -36.f });
            fallbackMenu->addChild(autoBtn);
            this->addChild(fallbackMenu, 10);
        }
    }

    void onOpenEditor(CCObject*) {
        if (auto popup = FrameActionPopup::create()) {
            popup->setID("FrameActionPopup"_spr);
            popup->showInstant();
        }
    }

    void onOpenAuto(CCObject*) {
        if (auto popup = AutoAnalyzePopup::create()) {
            popup->setID("AutoAnalyzePopup"_spr);
            popup->showInstant();
        }
    }
};
#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>

class AutoAnalyzePopup : public geode::Popup {
protected:
    geode::ScrollLayer* m_scrollLayer = nullptr;
    cocos2d::CCLabelBMFont* m_statusLabel = nullptr;
    CCMenuItemToggler* m_recordToggle = nullptr;

    bool init() override;

    void onToggleRecord(cocos2d::CCObject*);
    void onResetHistory(cocos2d::CCObject*);
    void onOpenEditor(cocos2d::CCObject*);

    void refreshList();
    void refreshStatus();

public:
    static AutoAnalyzePopup* create();
    void showInstant();
};

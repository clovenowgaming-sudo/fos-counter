#include "AutoAnalyzePopup.hpp"
#include "FrameActionPopup.hpp"
#include "../Auto/Recorder.hpp"
#include "../Auto/AutoAnalyzer.hpp"
#include "../Data/State.hpp"
#include <cmath>

using namespace geode::prelude;

bool AutoAnalyzePopup::init() {
    if (!Popup::init(380.f, 260.f)) return false;
    this->setTitle("Frame Window Counter (Auto)");

    auto size = m_mainLayer->getContentSize();

    m_statusLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_statusLabel->setScale(0.4f);
    m_statusLabel->setPosition({ size.width / 2.f, size.height - 28.f });
    m_mainLayer->addChild(m_statusLabel);

    auto topMenu = CCMenu::create();
    topMenu->setPosition({ 0, 0 });
    m_mainLayer->addChild(topMenu);

    auto recOffSpr = ButtonSprite::create("Rekam");
    recOffSpr->setScale(0.6f);
    auto recOnSpr = ButtonSprite::create("Stop");
    recOnSpr->setScale(0.6f);
    m_recordToggle = CCMenuItemToggler::create(recOffSpr, recOnSpr, this, menu_selector(AutoAnalyzePopup::onToggleRecord));
    m_recordToggle->toggle(Recorder::g_isRecording);
    m_recordToggle->setPosition({ 45.f, size.height - 55.f });
    topMenu->addChild(m_recordToggle);

    auto resetSpr = CCSprite::createWithSpriteFrameName("GJ_trashBtn_001.png");
    resetSpr->setScale(0.6f);
    auto resetBtn = CCMenuItemSpriteExtra::create(resetSpr, this, menu_selector(AutoAnalyzePopup::onResetHistory));
    resetBtn->setPosition({ size.width - 25.f, size.height - 55.f });
    topMenu->addChild(resetBtn);

    m_scrollLayer = ScrollLayer::create({ 340.f, 140.f });
    m_scrollLayer->ignoreAnchorPointForPosition(false);
    m_scrollLayer->setAnchorPoint({ 0.f, 0.f });
    m_scrollLayer->setPosition({ 20.f, 45.f });
    m_mainLayer->addChild(m_scrollLayer);

    auto bottomMenu = CCMenu::create();
    bottomMenu->setPosition({ 0, 0 });

    auto editorSpr = ButtonSprite::create("Buka di Editor");
    editorSpr->setScale(0.55f);
    auto editorBtn = CCMenuItemSpriteExtra::create(editorSpr, this, menu_selector(AutoAnalyzePopup::onOpenEditor));
    editorBtn->setPosition({ size.width / 2.f, 20.f });
    bottomMenu->addChild(editorBtn);

    m_mainLayer->addChild(bottomMenu);

    refreshStatus();
    refreshList();

    return true;
}

void AutoAnalyzePopup::refreshStatus() {
    if (!m_statusLabel) return;
    std::string txt = fmt::format(
        "Percobaan sukses terekam: {}  (butuh >=2 utk hitung window)",
        Recorder::g_successfulRuns
    );
    m_statusLabel->setString(txt.c_str());
}

void AutoAnalyzePopup::refreshList() {
    if (!m_scrollLayer) return;
    m_scrollLayer->m_contentLayer->removeAllChildren();

    auto& history = Recorder::getHistory();
    auto analyzed = AutoAnalyzer::analyze(history);

    const float rowH = 16.f;
    const float width = m_scrollLayer->getContentSize().width;
    const float totalHeight = std::max(m_scrollLayer->getContentSize().height, rowH * static_cast<float>(analyzed.size()) + 4.f);
    m_scrollLayer->m_contentLayer->setContentSize({ width, totalHeight });

    float y = totalHeight - rowH;
    int idx = 1;
    for (auto& aa : analyzed) {
        std::string playerTag = aa.action.isPlayer2 ? "2P" : "1P";
        std::string typeTag = aa.action.isHold ? "tekan" : "lepas";
        std::string windowTxt = aa.action.isWindowEmpty
            ? "- (perlu lebih banyak run)"
            : fmt::format("{} frame", static_cast<int>(std::round(aa.action.frameWindow)));

        std::string line = fmt::format("#{} frame {} [{}] {} | window: {} (n={})",
            idx, aa.action.frame, playerTag, typeTag, windowTxt, aa.sampleCount);

        auto label = CCLabelBMFont::create(line.c_str(), "chatFont.fnt");
        label->setScale(0.42f);
        label->setAnchorPoint({ 0.f, 0.5f });
        label->setPosition({ 6.f, y + rowH / 2.f });
        label->setColor(aa.action.isWindowEmpty ? ccc3(170, 170, 170) : ccc3(120, 255, 150));
        m_scrollLayer->m_contentLayer->addChild(label);

        y -= rowH;
        idx++;
    }

    if (analyzed.empty()) {
        auto empty = CCLabelBMFont::create("Belum ada macro terekam. Tekan Rekam lalu selesaikan level.", "chatFont.fnt");
        empty->setScale(0.42f);
        empty->setPosition({ width / 2.f, m_scrollLayer->getContentSize().height / 2.f });
        m_scrollLayer->m_contentLayer->addChild(empty);
    }

    m_scrollLayer->moveToTop();
}

void AutoAnalyzePopup::onToggleRecord(CCObject*) {
    Recorder::toggle();
    refreshStatus();
}

void AutoAnalyzePopup::onResetHistory(CCObject*) {
    Recorder::clearHistory();
    refreshStatus();
    refreshList();
}

void AutoAnalyzePopup::onOpenEditor(CCObject*) {
    this->removeFromParentAndCleanup(true);
    if (auto popup = FrameActionPopup::create()) {
        popup->setID("FrameActionPopup"_spr);
        popup->showInstant();
    }
}

AutoAnalyzePopup* AutoAnalyzePopup::create() {
    auto ret = new AutoAnalyzePopup();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void AutoAnalyzePopup::showInstant() {
    this->show();
}

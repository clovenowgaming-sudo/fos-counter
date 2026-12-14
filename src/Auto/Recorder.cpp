#include <Geode/Geode.hpp>
#include "Recorder.hpp"
#include "AutoAnalyzer.hpp"
#include "../Data/State.hpp"
#include <algorithm>

using namespace geode::prelude;

// Didefinisikan di PlayLayerHook.cpp — mengembalikan nomor frame fisik
// PlayLayer yang sedang berjalan (tidak terpengaruh timewarp).
int getCurrentPhysicsFrame();

namespace Recorder {
    bool g_isRecording = false;
    int g_successfulRuns = 0;

    // Batasi jumlah percobaan sukses yang disimpan supaya memori tidak terus
    // bertambah pada sesi latihan yang panjang.
    static constexpr size_t kMaxHistory = 20;

    static std::vector<FrameAction> s_currentRun;
    static std::vector<std::vector<FrameAction>> s_history;

    void start() {
        g_isRecording = true;
        s_currentRun.clear();
        log::info("FOS Counter: mulai merekam macro");
    }

    void stop() {
        g_isRecording = false;
        log::info("FOS Counter: berhenti merekam macro");
    }

    void toggle() {
        if (g_isRecording) stop();
        else start();
    }

    void onButtonEvent(bool isPlayer2, bool isHold) {
        if (!g_isRecording) return;

        FrameAction act;
        act.frame = getCurrentPhysicsFrame();
        act.shouldDraw = true;
        act.frameWindow = 1.0;
        act.isPlayer2 = isPlayer2;
        act.ifCount = 1;
        act.isHold = isHold;
        act.isWindowEmpty = true; // belum dianalisis sampai ada >=2 percobaan sukses
        s_currentRun.push_back(act);
    }

    void onAttemptReset() {
        if (!g_isRecording) return;
        // Percobaan ini gagal (mati / restart) -> buang, jangan ikut dianalisis.
        s_currentRun.clear();
    }

    void onLevelComplete() {
        if (!g_isRecording) return;
        if (s_currentRun.empty()) return;

        std::stable_sort(s_currentRun.begin(), s_currentRun.end(),
            [](const FrameAction& a, const FrameAction& b) { return a.frame < b.frame; });

        s_history.push_back(s_currentRun);
        if (s_history.size() > kMaxHistory) {
            s_history.erase(s_history.begin());
        }
        g_successfulRuns = static_cast<int>(s_history.size());
        s_currentRun.clear();

        log::info("FOS Counter: percobaan sukses ke-{} direkam, menjalankan analisis otomatis", g_successfulRuns);
        AutoAnalyzer::analyzeAndApply(s_history);
    }

    std::vector<std::vector<FrameAction>>& getHistory() {
        return s_history;
    }

    void clearHistory() {
        s_history.clear();
        s_currentRun.clear();
        g_successfulRuns = 0;
    }
}

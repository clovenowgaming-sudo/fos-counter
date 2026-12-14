#include "AutoAnalyzer.hpp"
#include "../Data/State.hpp"
#include <algorithm>
#include <map>
#include <string>

namespace AutoAnalyzer {

    // Kunci pengelompokan klik: pemain (1P/2P) + jenis aksi (tekan/lepas).
    // Dipakai untuk mencocokkan klik ke-N yang "sama" antar percobaan yang
    // jumlah inputnya bisa sedikit berbeda.
    static std::string groupKey(const FrameAction& a) {
        return (a.isPlayer2 ? std::string("2_") : std::string("1_")) + (a.isHold ? "down" : "up");
    }

    std::vector<AnalyzedAction> analyze(const std::vector<std::vector<FrameAction>>& history) {
        std::vector<AnalyzedAction> result;
        if (history.empty()) return result;

        // Percobaan sukses TERAKHIR dipakai sebagai acuan urutan & jumlah klik,
        // karena itu representasi terbaru dari macro yang sedang dikerjakan.
        const auto& latest = history.back();

        std::map<std::string, int> ordinalCounter;

        for (const auto& act : latest) {
            const std::string key = groupKey(act);
            const int ordinal = ordinalCounter[key]++;

            std::vector<int> frames;
            frames.reserve(history.size());
            for (const auto& run : history) {
                int counter = -1;
                for (const auto& runAct : run) {
                    if (groupKey(runAct) != key) continue;
                    counter++;
                    if (counter == ordinal) {
                        frames.push_back(runAct.frame);
                        break;
                    }
                }
            }

            AnalyzedAction aa;
            aa.action = act;
            aa.sampleCount = static_cast<int>(frames.size());

            if (frames.size() >= 2) {
                const int minF = *std::min_element(frames.begin(), frames.end());
                const int maxF = *std::max_element(frames.begin(), frames.end());
                aa.action.frameWindow = static_cast<double>(maxF - minF + 1);
                aa.action.isWindowEmpty = false;
            }
            else {
                // Baru 1 percobaan -> belum ada rentang untuk dibandingkan.
                aa.action.frameWindow = 1.0;
                aa.action.isWindowEmpty = true;
            }

            result.push_back(aa);
        }

        return result;
    }

    void analyzeAndApply(const std::vector<std::vector<FrameAction>>& history) {
        auto analyzed = analyze(history);
        if (analyzed.empty()) return;

        g_frameActions.clear();
        for (auto& aa : analyzed) {
            std::string baseStr = std::to_string(aa.action.frame) + (aa.action.isPlayer2 ? "_1" : "_0");
            int idx = 0;
            std::string finalKey = baseStr + "_" + std::to_string(idx);
            while (g_frameActions.contains(finalKey)) {
                idx++;
                finalKey = baseStr + "_" + std::to_string(idx);
            }
            g_frameActions[finalKey] = aa.action;
        }

        saveFrames();
        updateTickCache();
        triggerHUDRefresh();
        triggerVisualRefresh();
    }
}

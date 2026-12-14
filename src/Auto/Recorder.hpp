#pragma once
#include <vector>
#include "../Data/Types.hpp"

// Recorder: merekam input (klik) pemain secara langsung selama gameplay,
// lalu menyerahkan hasil percobaan yang BERHASIL (sampai akhir level) ke
// AutoAnalyzer untuk dihitung perkiraan frame window-nya.
namespace Recorder {
    extern bool g_isRecording;
    extern int g_successfulRuns;

    // Mulai / hentikan / toggle perekaman. Dipanggil dari UI (AutoAnalyzePopup)
    // atau hotkey.
    void start();
    void stop();
    void toggle();

    // Dipanggil dari hook PlayerObject::pushButton / releaseButton.
    // isHold = true saat tombol ditekan, false saat dilepas.
    void onButtonEvent(bool isPlayer2, bool isHold);

    // Dipanggil saat attempt gagal / restart (mati, reset ke checkpoint, dsb).
    // Rekaman percobaan yang sedang berjalan akan dibuang karena tidak valid.
    void onAttemptReset();

    // Dipanggil saat pemain menyentuh portal akhir (level selesai / menang).
    // Rekaman percobaan ini disimpan ke riwayat lalu otomatis dianalisis.
    void onLevelComplete();

    // Riwayat seluruh percobaan sukses yang sudah terekam pada sesi ini.
    std::vector<std::vector<FrameAction>>& getHistory();
    void clearHistory();
}

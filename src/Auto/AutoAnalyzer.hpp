#pragma once
#include <vector>
#include "../Data/Types.hpp"

// AutoAnalyzer: membandingkan beberapa percobaan sukses (hasil Recorder)
// lalu memperkirakan frame window tiap klik secara otomatis.
//
// Caranya: untuk klik ke-N pada pemain tertentu, lihat semua percobaan sukses
// yang mencatat klik ke-N itu juga, lalu ambil frame paling awal & paling
// akhir yang terbukti berhasil. Selisihnya itulah perkiraan frame window-nya
// -- tanpa perlu simulasi fisika, murni dari data percobaan nyata pemain.
// Window baru valid kalau sudah ada minimal 2 percobaan sukses yang punya
// klik tersebut (sample lebih banyak = perkiraan lebih akurat).
namespace AutoAnalyzer {
    struct AnalyzedAction {
        FrameAction action;
        int sampleCount = 0; // berapa percobaan sukses yang memuat klik ini
    };

    // Menganalisis riwayat percobaan sukses, mengembalikan daftar terurut
    // berdasarkan percobaan TERAKHIR (dipakai sebagai acuan urutan & frame).
    std::vector<AnalyzedAction> analyze(const std::vector<std::vector<FrameAction>>& history);

    // Menganalisis lalu langsung menulis hasilnya ke g_frameActions supaya
    // tampil di HUD / marker / Frame Window Editor yang sudah ada.
    void analyzeAndApply(const std::vector<std::vector<FrameAction>>& history);
}

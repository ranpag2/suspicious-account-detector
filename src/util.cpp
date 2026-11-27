#include "util.h"

#include <cctype>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <string>

namespace {

// Mengubah teks menjadi long long. '+' di depan diterima.
StatusBaca parseLL(const std::string& teks, long long& hasil) {
    const std::string t = pangkas(teks);
    if (t.empty()) return StatusBaca::BUKAN_ANGKA;
    const char* awal = t.data();
    const char* akhir = t.data() + t.size();
    if (*awal == '+') ++awal;
    if (awal == akhir) return StatusBaca::BUKAN_ANGKA;
    long long nilai = 0;
    const std::from_chars_result r = std::from_chars(awal, akhir, nilai);
    if (r.ec == std::errc::result_out_of_range) {
        // Pastikan seluruh teks memang angka sebelum menyebutnya "terlalu besar".
        const char* p = awal;
        if (*p == '-') ++p;
        if (p == akhir) return StatusBaca::BUKAN_ANGKA;
        for (; p != akhir; ++p) {
            if (!std::isdigit(static_cast<unsigned char>(*p))) return StatusBaca::BUKAN_ANGKA;
        }
        return StatusBaca::DI_LUAR_RENTANG;
    }
    if (r.ec != std::errc() || r.ptr != akhir) return StatusBaca::BUKAN_ANGKA;
    hasil = nilai;
    return StatusBaca::OK;
}

}  // namespace

std::string pangkas(const std::string& s) {
    std::size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}


// ---- Input -----------------------------------------------------------------

StatusBaca bacaBaris(std::istream& in, std::string& baris) {
    if (!std::getline(in, baris)) return StatusBaca::SELESAI;
    if (!baris.empty() && baris.back() == '\r') baris.pop_back();
    return StatusBaca::OK;
}

StatusBaca bacaBaris(std::string& baris) { return bacaBaris(std::cin, baris); }

StatusBaca parseInt(const std::string& teks, int& hasil, int min, int max) {
    long long nilai = 0;
    const StatusBaca s = parseLL(teks, nilai);
    if (s != StatusBaca::OK) return s;
    if (nilai < min || nilai > max) return StatusBaca::DI_LUAR_RENTANG;
    hasil = static_cast<int>(nilai);
    return StatusBaca::OK;
}

StatusBaca parseUnsigned(const std::string& teks, unsigned& hasil, unsigned min, unsigned max) {
    long long nilai = 0;
    const StatusBaca s = parseLL(teks, nilai);
    if (s != StatusBaca::OK) return s;
    if (nilai < 0 || nilai < static_cast<long long>(min) || nilai > static_cast<long long>(max))
        return StatusBaca::DI_LUAR_RENTANG;
    hasil = static_cast<unsigned>(nilai);
    return StatusBaca::OK;
}

StatusBaca parseDouble(const std::string& teks, double& hasil, double min, double max) {
    std::string t = pangkas(teks);
    if (t.empty()) return StatusBaca::BUKAN_ANGKA;
    for (char& c : t) {
        if (c == ',') c = '.';
        const bool boleh = std::isdigit(static_cast<unsigned char>(c)) || c == '+' || c == '-' ||
                           c == '.' || c == 'e' || c == 'E';
        if (!boleh) return StatusBaca::BUKAN_ANGKA;
    }
    char* ujung = nullptr;
    const double nilai = std::strtod(t.c_str(), &ujung);
    if (ujung != t.c_str() + t.size()) return StatusBaca::BUKAN_ANGKA;
    if (!std::isfinite(nilai)) return StatusBaca::DI_LUAR_RENTANG;
    if (nilai < min || nilai > max) return StatusBaca::DI_LUAR_RENTANG;
    hasil = nilai;
    return StatusBaca::OK;
}

// ---- Persentase ------------------------------------------------------------

double persen(long long bagian, long long total) {
    if (total <= 0) return 0.0;
    return static_cast<double>(bagian) * 100.0 / static_cast<double>(total);
}

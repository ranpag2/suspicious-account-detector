#include "searching.h"

#include <cctype>

namespace {

char kecil(char c) { return static_cast<char>(std::tolower(static_cast<unsigned char>(c))); }

// Membandingkan dua teks tanpa membedakan huruf besar/kecil: <0, 0, >0.
int bandingTeks(const std::string& a, const std::string& b) {
    const std::size_t n = a.size() < b.size() ? a.size() : b.size();
    for (std::size_t i = 0; i < n; ++i) {
        const char x = kecil(a[i]), y = kecil(b[i]);
        if (x != y) return x < y ? -1 : 1;
    }
    if (a.size() == b.size()) return 0;
    return a.size() < b.size() ? -1 : 1;
}

}  // namespace

int cariRekening(const std::vector<Rek>& rek, const std::string& no) {
    return cariBiner(rek, [&](const Rek& r) { return bandingTeks(r.no, no); });
}

bool nomorTerurut(const std::vector<Rek>& rek) {
    for (std::size_t i = 1; i < rek.size(); ++i) {
        if (bandingTeks(rek[i - 1].no, rek[i].no) >= 0) return false;
    }
    return true;
}
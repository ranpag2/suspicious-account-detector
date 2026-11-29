#pragma once
// Lapisan 1 - utilitas: input angka aman, persentase, number, teks.
// Boleh bergantung pada lapisan 0 saja. Tidak mencetak apa pun: pesan kesalahan
// dan prompt dicetak oleh pemanggil (menu/tampilan), lihat structure.md 3.3.

#include <limits>
#include <string>

// ---- Input angka aman (menu.md 8.8) ----------------------------------------
// Semua pembacaan memakai satu baris penuh (getline), jadi tidak ada sisa newline
// yang mengganggu pembacaan berikutnya.
enum class StatusBaca {
    OK,               // hasil terisi
    BUKAN_ANGKA,      // kosong atau bukan angka utuh ("12abc", "")
    DI_LUAR_RENTANG,  // angka valid tetapi di luar [min, max] atau terlalu besar
    SELESAI           // input habis (EOF); pemanggil harus keluar dengan bersih
};

std::string pangkas(const std::string& s);

// Membaca satu baris. Karakter '\r' di ujung dibuang. SELESAI jika EOF.
StatusBaca bacaBaris(std::istream& in, std::string& baris);
StatusBaca bacaBaris(std::string& baris);                       // dari std::cin

// Pengubah teks ke angka (tanpa I/O). Spasi di ujung diabaikan; seluruh teks
// harus berupa angka. Tidak pernah mengembalikan SELESAI. `hasil` hanya berubah
// jika OK.
StatusBaca parseInt(const std::string& teks, int& hasil,
                    int min = std::numeric_limits<int>::min(),
                    int max = std::numeric_limits<int>::max());
StatusBaca parseUnsigned(const std::string& teks, unsigned& hasil,
                         unsigned min = 0,
                         unsigned max = std::numeric_limits<unsigned>::max());
// Desimal boleh memakai '.' atau ',' ("0,7" sama dengan "0.7"). Notasi ilmiah
// ("1e-2") diterima; "nan", "inf", dan heksadesimal ditolak.
StatusBaca parseDouble(const std::string& teks, double& hasil, double min, double max);

// ---- Number ------------------------------------------------------------
// bagian / total * 100. Mengembalikan 0 jika total <= 0. Tidak dibulatkan.
double persen(long long bagian, long long total);

// ---- Teks ------------------------------------------------------------------
char        kecil(char c);                   // 'A' -> 'a'
std::string kecil(const std::string& s);     // "R0145" -> "r0145"
std::string rentangJam(int jam);             // "12" -> "12-13"
std::string titik(long long n);                         // 1555 -> "1.555"
std::string desimal(double v, int digit = 2);           // 0.7 -> "0.70"
std::string persenTeks(double persen, int digit = 2);   // 62.5 -> "62.50%"

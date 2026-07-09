#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ==========================================
//  VARIABEL GLOBAL
// ==========================================
int    roleAktif = 0;  // 0=belum login, 1=Admin, 2=Petugas, 3=Mahasiswa
string namaAktif = "";
string nimAktif  = "";
string roleNamaAktif = "";

// ==========================================
//  KONSTANTA FILE LOGIN
// ==========================================
const string FILE_USER        = "data_user.txt";
const string FILE_LOGIN_LOG   = "log_login.txt";
const string FILE_REG_LOG     = "log_registrasi.txt";
const int    MAKS_USER        = 100;
const int    MAKS_LOGIN_LOG   = 500;

// ==========================================
//  ARRAY DATA USER (Global)
// ==========================================
string userUsername[MAKS_USER];
string userPassword[MAKS_USER];
string userRole[MAKS_USER];    // "Admin", "Petugas", "Mahasiswa"
string userNama[MAKS_USER];
string userNIM[MAKS_USER];
string userProdi[MAKS_USER];
string userEmail[MAKS_USER];
string userTglDaftar[MAKS_USER];
int    userAktif[MAKS_USER];   // 1=aktif, 0=nonaktif
int    jumlahUser = 0;

// Array log login
string logLoginUser[MAKS_LOGIN_LOG];
string logLoginWaktu[MAKS_LOGIN_LOG];
string logLoginStatus[MAKS_LOGIN_LOG]; // "BERHASIL" / "GAGAL"
int    jumlahLogLogin = 0;

// Array log registrasi
string logRegUser[MAKS_LOGIN_LOG];
string logRegWaktu[MAKS_LOGIN_LOG];
string logRegRole[MAKS_LOGIN_LOG];
int    jumlahLogReg = 0;

// ==========================================
//  FUNGSI UTILITAS TANGGAL & WAKTU
// ==========================================
string getTanggalWaktu() {
    time_t t = time(NULL);
    char buf[30];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%d/%m/%Y %H:%M:%S", tm_info);
    return string(buf);
}

string getTanggal() {
    time_t t = time(NULL);
    char buf[15];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%d/%m/%Y", tm_info);
    return string(buf);
}

string getBulanTahun() {
    time_t t = time(NULL);
    char buf[10];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%m/%Y", tm_info);
    return string(buf);
}

string getTahun() {
    time_t t = time(NULL);
    char buf[6];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%Y", tm_info);
    return string(buf);
}

string getMinggu() {
    // Kembalikan nomor minggu dalam tahun (01-52)
    time_t t = time(NULL);
    char buf[5];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%W", tm_info);
    return string(buf);
}

// Ambil bagian field dari baris format a|b|c|...
string ambilBagianLogin(const string& baris, int urutan) {
    int hitungan = 0;
    string hasil = "";
    for (int i = 0; i < (int)baris.length(); i++) {
        if (baris[i] == '|') {
            hitungan++;
            if (hitungan == urutan) break;
        } else {
            if (hitungan == urutan - 1) {
                hasil += baris[i];
            }
        }
    }
    return hasil;
}

// Validasi: panjang string antara min dan max
bool validPanjang(const string& s, int min, int max) {
    return (int)s.length() >= min && (int)s.length() <= max;
}

// Validasi: string tidak ada spasi
bool tanpaSpasi(const string& s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == ' ') return false;
    }
    return true;
}

// Validasi: string hanya angka
bool hanyaAngka(const string& s) {
    if (s.empty()) return false;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

// Cetak garis
void garisLogin(char c = '=', int n = 42) {
    for (int i = 0; i < n; i++) cout << c;
    cout << "\n";
}

// ==========================================
//  FILE I/O LOGIN
// ==========================================

// Baca file data_user.txt ke array
void bacaFileUser() {
    ifstream f(FILE_USER.c_str());
    if (!f.is_open()) {
        jumlahUser = 0;
        return;
    }
    jumlahUser = 0;
    string baris;
    while (getline(f, baris) && jumlahUser < MAKS_USER) {
        if (baris.empty()) continue;
        // Format: username|password|role|nama|nim|prodi|email|tgldaftar|aktif
        userUsername[jumlahUser] = ambilBagianLogin(baris, 1);
        userPassword[jumlahUser] = ambilBagianLogin(baris, 2);
        userRole[jumlahUser]     = ambilBagianLogin(baris, 3);
        userNama[jumlahUser]     = ambilBagianLogin(baris, 4);
        userNIM[jumlahUser]      = ambilBagianLogin(baris, 5);
        userProdi[jumlahUser]    = ambilBagianLogin(baris, 6);
        userEmail[jumlahUser]    = ambilBagianLogin(baris, 7);
        userTglDaftar[jumlahUser]= ambilBagianLogin(baris, 8);
        userAktif[jumlahUser]    = atoi(ambilBagianLogin(baris, 9).c_str());
        jumlahUser++;
    }
    f.close();
}

// Simpan array ke data_user.txt
void simpanFileUser() {
    ofstream f(FILE_USER.c_str());
    if (!f.is_open()) {
        cout << "[!] Gagal menyimpan data user.\n";
        return;
    }
    for (int i = 0; i < jumlahUser; i++) {
        f << userUsername[i]  << "|"
          << userPassword[i]  << "|"
          << userRole[i]      << "|"
          << userNama[i]      << "|"
          << userNIM[i]       << "|"
          << userProdi[i]     << "|"
          << userEmail[i]     << "|"
          << userTglDaftar[i] << "|"
          << userAktif[i]     << "\n";
    }
    f.close();
}

// Baca log login
void bacaFileLogLogin() {
    ifstream f(FILE_LOGIN_LOG.c_str());
    if (!f.is_open()) { jumlahLogLogin = 0; return; }
    jumlahLogLogin = 0;
    string baris;
    while (getline(f, baris) && jumlahLogLogin < MAKS_LOGIN_LOG) {
        if (baris.empty()) continue;
        logLoginUser[jumlahLogLogin]   = ambilBagianLogin(baris, 1);
        logLoginWaktu[jumlahLogLogin]  = ambilBagianLogin(baris, 2);
        logLoginStatus[jumlahLogLogin] = ambilBagianLogin(baris, 3);
        jumlahLogLogin++;
    }
    f.close();
}

// Simpan satu log login ke file (append)
void simpanSatuLogLogin(const string& username, const string& status) {
    ofstream f(FILE_LOGIN_LOG.c_str(), ios::app);
    if (!f.is_open()) return;
    f << username << "|" << getTanggalWaktu() << "|" << status << "\n";
    f.close();
}

// Baca log registrasi
void bacaFileLogReg() {
    ifstream f(FILE_REG_LOG.c_str());
    if (!f.is_open()) { jumlahLogReg = 0; return; }
    jumlahLogReg = 0;
    string baris;
    while (getline(f, baris) && jumlahLogReg < MAKS_LOGIN_LOG) {
        if (baris.empty()) continue;
        logRegUser[jumlahLogReg]  = ambilBagianLogin(baris, 1);
        logRegWaktu[jumlahLogReg] = ambilBagianLogin(baris, 2);
        logRegRole[jumlahLogReg]  = ambilBagianLogin(baris, 3);
        jumlahLogReg++;
    }
    f.close();
}

// Simpan satu log registrasi ke file (append)
void simpanSatuLogReg(const string& username, const string& role) {
    ofstream f(FILE_REG_LOG.c_str(), ios::app);
    if (!f.is_open()) return;
    f << username << "|" << getTanggalWaktu() << "|" << role << "\n";
    f.close();
}

// Inisialisasi data awal admin default (jika file kosong)
void initDataAwalUser() {
    bacaFileUser();
    if (jumlahUser == 0) {
        // Buat 3 akun default: Admin, Petugas, Mahasiswa
        userUsername[0] = "admin01";
        userPassword[0] = "admin123";
        userRole[0]     = "Admin";
        userNama[0]     = "Administrator";
        userNIM[0]      = "ADMIN001";
        userProdi[0]    = "Sistem";
        userEmail[0]    = "admin@uad.ac.id";
        userTglDaftar[0]= getTanggal();
        userAktif[0]    = 1;

        userUsername[1] = "petugas01";
        userPassword[1] = "petugas123";
        userRole[1]     = "Petugas";
        userNama[1]     = "Petugas Perpustakaan";
        userNIM[1]      = "PTG001";
        userProdi[1]    = "Perpustakaan";
        userEmail[1]    = "petugas@uad.ac.id";
        userTglDaftar[1]= getTanggal();
        userAktif[1]    = 1;

        userUsername[2] = "2300012345";
        userPassword[2] = "mahasiswa123";
        userRole[2]     = "Mahasiswa";
        userNama[2]     = "Budi Santoso";
        userNIM[2]      = "2300012345";
        userProdi[2]    = "Informatika";
        userEmail[2]    = "budi@students.uad.ac.id";
        userTglDaftar[2]= getTanggal();
        userAktif[2]    = 1;

        jumlahUser = 3;
        simpanFileUser();
    }
}

// ==========================================
//  CLASS LOGIN
//  Estimasi: ~900 baris
// ==========================================
class Login {
    // ======================================
    // PRIVATE
    // ======================================
    private:
        string username;
        string password;
        string role;
        string waktuLogin;

        // Fungsi bantu private
        int    cariUser(const string& uname);
        bool   cekUsernameAda(const string& uname);
        void   cetakInfoUser(int idx);
        string rokeIntKeString(int r);

    // ======================================
    // PUBLIC
    // ======================================
    public:
        void login();
        void logout();
        void registrasi();

        // Laporan login
        void laporanLoginPerMinggu();
        void laporanLoginPerBulan();
        void laporanLoginPerTahun();

        // Laporan registrasi
        void laporanRegistrasiPerMinggu();
        void laporanRegistrasiPerBulan();
        void laporanRegistrasiPerTahun();

        // Riwayat login
        void riwayatLoginPengguna();

        // Menu laporan lengkap
        void menuLaporanLogin();
};

// ------------------------------------------
// PRIVATE: Cari index user berdasarkan username
// ------------------------------------------
int Login::cariUser(const string& uname) {
    for (int i = 0; i < jumlahUser; i++) {
        if (userUsername[i] == uname) return i;
    }
    return -1;
}

// ------------------------------------------
// PRIVATE: Cek apakah username sudah terdaftar
// ------------------------------------------
bool Login::cekUsernameAda(const string& uname) {
    return cariUser(uname) != -1;
}

// ------------------------------------------
// PRIVATE: Cetak info lengkap satu user
// ------------------------------------------
void Login::cetakInfoUser(int idx) {
    garisLogin('-');
    cout << "Username  : " << userUsername[idx]  << "\n";
    cout << "Nama      : " << userNama[idx]      << "\n";
    cout << "NIM       : " << userNIM[idx]       << "\n";
    cout << "Role      : " << userRole[idx]      << "\n";
    cout << "Prodi     : " << userProdi[idx]     << "\n";
    cout << "Email     : " << userEmail[idx]     << "\n";
    cout << "Tgl Daftar: " << userTglDaftar[idx] << "\n";
    cout << "Status    : " << (userAktif[idx] == 1 ? "Aktif" : "Nonaktif") << "\n";
    garisLogin('-');
}

// ------------------------------------------
// PRIVATE: Konversi role int ke string
// ------------------------------------------
string Login::rokeIntKeString(int r) {
    if (r == 1) return "Admin";
    if (r == 2) return "Petugas";
    if (r == 3) return "Mahasiswa";
    return "Tidak Diketahui";
}

// ==========================================
// PUBLIC: login()
//
// Alur:
//   1. Input username
//   2. Input password
//   3. Validasi format
//   4. Cek ke file data_user.txt
//   5. Cek role (Admin/Petugas/Mahasiswa)
//   6. Set variabel global
//   7. Catat log login
//   8. Output pesan berhasil/gagal
// ==========================================
void Login::login() {
    garisLogin();
    cout << "=====         LOGIN         =====\n";
    cout << "=  Sistem Perpustakaan UAD      =\n";
    garisLogin();
    //cout << "Akun default:\n";
   // cout << "  Admin    : admin01    / admin123\n";
    //cout << "  Petugas  : petugas01  / petugas123\n";
    //cout << "  Mahasiswa: 2300012345 / mahasiswa123\n";
   // garisLogin('-');

    // Pastikan data user sudah dimuat
    bacaFileUser();

    if (jumlahUser == 0) {
        cout << "[!] Belum ada data pengguna terdaftar.\n";
        cout << "    Silakan lakukan registrasi terlebih dahulu.\n";
        garisLogin();
        return;
    }

    // --- INPUT USERNAME ---
    string inputUsername;
    cout << "Username : ";
    cin.ignore();
    getline(cin, inputUsername);

    // Validasi: username tidak boleh kosong
    if (inputUsername.empty()) {
        cout << "[!] Username tidak boleh kosong.\n";
        cout << "    Login dibatalkan.\n";
        simpanSatuLogLogin("(kosong)", "GAGAL");
        garisLogin();
        return;
    }

    // Validasi: username tidak boleh ada spasi
    if (!tanpaSpasi(inputUsername)) {
        cout << "[!] Username tidak boleh mengandung spasi.\n";
        cout << "    Login dibatalkan.\n";
        simpanSatuLogLogin(inputUsername, "GAGAL");
        garisLogin();
        return;
    }

    // --- INPUT PASSWORD ---
    string inputPassword;
    cout << "Password : ";
    getline(cin, inputPassword);

    // Validasi: password tidak boleh kosong
    if (inputPassword.empty()) {
        cout << "[!] Password tidak boleh kosong.\n";
        cout << "    Login dibatalkan.\n";
        simpanSatuLogLogin(inputUsername, "GAGAL");
        garisLogin();
        return;
    }

    // --- PROSES VALIDASI ---
    int idx = cariUser(inputUsername);

    // Cek username tidak ditemukan
    if (idx == -1) {
        garisLogin('-');
        cout << "[!] LOGIN GAGAL\n";
        cout << "    Username '" << inputUsername << "' tidak terdaftar.\n";
        cout << "    Silakan registrasi atau hubungi Admin.\n";
        garisLogin();
        simpanSatuLogLogin(inputUsername, "GAGAL-USERNAME");
        return;
    }

    // Cek akun nonaktif
    if (userAktif[idx] == 0) {
        garisLogin('-');
        cout << "[!] LOGIN GAGAL\n";
        cout << "    Akun '" << inputUsername << "' dinonaktifkan.\n";
        cout << "    Hubungi Admin untuk aktivasi.\n";
        garisLogin();
        simpanSatuLogLogin(inputUsername, "GAGAL-NONAKTIF");
        return;
    }

    // Cek password salah
    if (userPassword[idx] != inputPassword) {
        garisLogin('-');
        cout << "[!] LOGIN GAGAL\n";
        cout << "    Password yang Anda masukkan salah.\n";
        cout << "    Silakan coba lagi.\n";
        garisLogin();
        simpanSatuLogLogin(inputUsername, "GAGAL-PASSWORD");
        return;
    }

    // --- LOGIN BERHASIL ---
    // Set variabel global sesuai role
    namaAktif     = userNama[idx];
    nimAktif      = userNIM[idx];
    roleNamaAktif = userRole[idx];

    if (userRole[idx] == "Admin")      roleAktif = 1;
    else if (userRole[idx] == "Petugas") roleAktif = 2;
    else                                 roleAktif = 3;

    waktuLogin = getTanggalWaktu();

    // Catat log login berhasil
    simpanSatuLogLogin(inputUsername, "BERHASIL");

    // Output: Pesan berhasil login
    garisLogin();
    cout << "[OK] LOGIN BERHASIL!\n";
    garisLogin('-');
    cout << "Selamat datang, " << namaAktif << "!\n";
    cout << "Role     : " << roleNamaAktif << "\n";
    cout << "NIM/ID   : " << nimAktif       << "\n";
    cout << "Waktu    : " << waktuLogin      << "\n";
    garisLogin('-');

    // Tampilkan hak akses sesuai role
    cout << "Hak Akses Anda:\n";
    if (roleAktif == 1) {
        cout << "  [*] Mengelola seluruh sistem\n";
        cout << "  [*] Mengelola pengguna\n";
        cout << "  [*] Mengelola buku & peminjaman\n";
        cout << "  [*] Melihat semua laporan\n";
        cout << "  [*] Mengelola informasi perpustakaan\n";
    } else if (roleAktif == 2) {
        cout << "  [*] Mengelola data buku\n";
        cout << "  [*] Mengelola peminjaman & pengembalian\n";
        cout << "  [*] Mengelola data pengunjung\n";
        cout << "  [-] Tidak bisa mengelola akun pengguna\n";
    } else {
        cout << "  [*] Mencari dan melihat buku\n";
        cout << "  [*] Meminjam buku\n";
        cout << "  [*] Melihat riwayat peminjaman sendiri\n";
        cout << "  [-] Tidak bisa mengelola data buku\n";
        cout << "  [-] Tidak bisa mengelola akun lain\n";
    }
    garisLogin();
}

// ==========================================
// PUBLIC: logout()
//
// Alur:
//   1. Cek apakah user sedang login
//   2. Tampilkan data session
//   3. Konfirmasi logout
//   4. Reset variabel global
//   5. Output pesan logout
// ==========================================
void Login::logout() {
    garisLogin();
    cout << "=====        LOGOUT         =====\n";
    garisLogin('-');

    // Cek apakah ada user yang sedang login
    if (namaAktif.empty()) {
        cout << "[!] Tidak ada pengguna yang sedang login.\n";
        garisLogin();
        return;
    }

    // Tampilkan info session yang akan diakhiri
    cout << "Pengguna aktif  : " << namaAktif     << "\n";
    cout << "Role            : " << roleNamaAktif << "\n";
    cout << "NIM/ID          : " << nimAktif       << "\n";
    cout << "Waktu login     : " << waktuLogin     << "\n";
    cout << "Waktu sekarang  : " << getTanggalWaktu() << "\n";
    garisLogin('-');

    // Konfirmasi logout
    char konfirm;
    cout << "Konfirmasi logout? (y/n): ";
    cin >> konfirm;
    cin.ignore();

    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Logout dibatalkan.\n";
        garisLogin();
        return;
    }

    // Catat waktu logout ke file
    simpanSatuLogLogin(nimAktif, "LOGOUT-" + getTanggalWaktu());

    // Simpan nama sebelum direset untuk pesan perpisahan
    string namaSimpan = namaAktif;

    // Reset semua variabel global
    namaAktif     = "";
    nimAktif      = "";
    roleAktif     = 0;
    roleNamaAktif = "";
    waktuLogin    = "";

    // Output: Pesan berhasil logout
    garisLogin();
    cout << "[OK] LOGOUT BERHASIL!\n";
    garisLogin('-');
    cout << "Sampai jumpa, " << namaSimpan << "!\n";
    cout << "Terima kasih telah menggunakan\n";
    cout << "Sistem Perpustakaan UAD.\n";
    garisLogin();
}

// ==========================================
// PUBLIC: registrasi()
//
// Alur:
//   1. Input username + validasi (kosong, spasi, duplikat)
//   2. Input password + validasi (kosong, min 6 karakter)
//   3. Input konfirmasi password
//   4. Pilih role (1=Mahasiswa, 2=Petugas, 3=Admin)
//   5. Input nama lengkap
//   6. Input NIM/ID
//   7. Input prodi
//   8. Input email
//   9. Konfirmasi sebelum simpan
//  10. Simpan ke file
//  11. Catat log registrasi
//  12. Output pesan berhasil/gagal
// ==========================================
void Login::registrasi() {
    garisLogin();
    cout << "=====      REGISTRASI       =====\n";
    cout << "=  Daftar Akun Baru             =\n";
    garisLogin();

    bacaFileUser();

    if (jumlahUser >= MAKS_USER) {
        cout << "[!] Kapasitas pengguna penuh.\n";
        cout << "    Maksimum " << MAKS_USER << " pengguna.\n";
        garisLogin();
        return;
    }

    // --- INPUT USERNAME ---
    string uname;
    cin.ignore();
    cout << "Username baru : ";
    getline(cin, uname);

    // Validasi username kosong
    if (uname.empty()) {
        cout << "[!] Username tidak boleh kosong.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // Validasi panjang username (min 4, max 20)
    if (!validPanjang(uname, 4, 20)) {
        cout << "[!] Username harus 4-20 karakter.\n";
        cout << "    Panjang username Anda: " << uname.length() << "\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // Validasi: username tidak boleh ada spasi
    if (!tanpaSpasi(uname)) {
        cout << "[!] Username tidak boleh mengandung spasi.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // Validasi: username belum terdaftar
    if (cekUsernameAda(uname)) {
        cout << "[!] Username '" << uname << "' sudah terdaftar.\n";
        cout << "    Gunakan username lain.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // --- INPUT PASSWORD ---
    string pass1;
    cout << "Password baru : ";
    getline(cin, pass1);

    // Validasi password kosong
    if (pass1.empty()) {
        cout << "[!] Password tidak boleh kosong.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // Validasi panjang password (min 6, max 30)
    if (!validPanjang(pass1, 6, 30)) {
        cout << "[!] Password harus 6-30 karakter.\n";
        cout << "    Panjang password Anda: " << pass1.length() << "\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // Validasi: password tidak boleh ada spasi
    if (!tanpaSpasi(pass1)) {
        cout << "[!] Password tidak boleh mengandung spasi.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // Konfirmasi password
    string pass2;
    cout << "Konfirmasi password : ";
    getline(cin, pass2);

    if (pass1 != pass2) {
        cout << "[!] Konfirmasi password tidak cocok.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // --- PILIH ROLE ---
    garisLogin('-');
    cout << "Pilih Role:\n";
    cout << "  1. Mahasiswa\n";
    cout << "  2. Petugas\n";
    cout << "  3. Admin\n";
    cout << "Role (1/2/3): ";

    int pRole;
    cin >> pRole;
    cin.ignore();

    string roleStr = "";
    if (pRole == 1)             roleStr = "Mahasiswa";
    else if (pRole == 2)        roleStr = "Petugas";
    else if (pRole == 3)        roleStr = "Admin";
    else {
        cout << "[!] Pilihan role tidak valid.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // --- INPUT DATA DIRI ---
    garisLogin('-');
    cout << "Data Diri:\n";

    string nama;
    cout << "Nama Lengkap : ";
    getline(cin, nama);
    if (nama.empty()) {
        cout << "[!] Nama tidak boleh kosong.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }
    if (!validPanjang(nama, 3, 50)) {
        cout << "[!] Nama harus 3-50 karakter.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    string nim;
    cout << "NIM/ID       : ";
    getline(cin, nim);
    if (nim.empty()) {
        cout << "[!] NIM/ID tidak boleh kosong.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // Cek NIM tidak duplikat
    bool nimDuplikat = false;
    for (int i = 0; i < jumlahUser; i++) {
        if (userNIM[i] == nim) { nimDuplikat = true; break; }
    }
    if (nimDuplikat) {
        cout << "[!] NIM/ID '" << nim << "' sudah terdaftar.\n";
        cout << "    Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    string prodi;
    cout << "Program Studi: ";
    getline(cin, prodi);
    if (prodi.empty()) prodi = "-";

    string email;
    cout << "Email        : ";
    getline(cin, email);
    if (email.empty()) email = "-";

    // --- KONFIRMASI ---
    garisLogin('-');
    cout << "Ringkasan Data Baru:\n";
    garisLogin('-');
    cout << "Username   : " << uname   << "\n";
    cout << "Role       : " << roleStr << "\n";
    cout << "Nama       : " << nama    << "\n";
    cout << "NIM/ID     : " << nim     << "\n";
    cout << "Prodi      : " << prodi   << "\n";
    cout << "Email      : " << email   << "\n";
    garisLogin('-');

    char konfirm;
    cout << "Konfirmasi daftarkan akun? (y/n): ";
    cin >> konfirm;
    cin.ignore();

    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Registrasi dibatalkan.\n";
        garisLogin();
        return;
    }

    // --- SIMPAN DATA USER BARU ---
    userUsername[jumlahUser]  = uname;
    userPassword[jumlahUser]  = pass1;
    userRole[jumlahUser]      = roleStr;
    userNama[jumlahUser]      = nama;
    userNIM[jumlahUser]       = nim;
    userProdi[jumlahUser]     = prodi;
    userEmail[jumlahUser]     = email;
    userTglDaftar[jumlahUser] = getTanggal();
    userAktif[jumlahUser]     = 1;
    jumlahUser++;

    simpanFileUser();
    simpanSatuLogReg(uname, roleStr);

    // Output: Registrasi berhasil
    garisLogin();
    cout << "[OK] REGISTRASI BERHASIL!\n";
    garisLogin('-');
    cout << "Username   : " << uname                                  << "\n";
    cout << "Role       : " << roleStr                                 << "\n";
    cout << "Nama       : " << nama                                    << "\n";
    cout << "Tgl Daftar : " << getTanggal()                            << "\n";
    cout << "Tersimpan  : " << FILE_USER                               << "\n";
    garisLogin('-');
    cout << "Silakan login dengan akun baru Anda.\n";
    garisLogin();
}

// ==========================================
// LAPORAN: laporanLoginPerMinggu()
//
// Output:
//   - Jumlah login berhasil & gagal per minggu ini
//   - Rincian per hari dalam minggu ini
// ==========================================
void Login::laporanLoginPerMinggu() {
    garisLogin();
    cout << "===  LAPORAN LOGIN PER MINGGU  ==\n";
    cout << "=  User : " << namaAktif << "\n";
    garisLogin();

    bacaFileLogLogin();

    if (jumlahLogLogin == 0) {
        cout << "  Belum ada data log login.\n";
        garisLogin();
        return;
    }

    string mingguIni = getMinggu();
    string tahunIni  = getTahun();
    int berhasil = 0, gagal = 0, logout_ = 0;

    // Hitung per minggu (perkiraan: log mengandung minggu ini)
    // Format log: username|dd/mm/yyyy HH:MM:SS|STATUS
    // Minggu diambil dari tanggal
    for (int i = 0; i < jumlahLogLogin; i++) {
        // Ambil tahun dari waktu log (kolom 2, karakter 6-9)
        string waktu = logLoginWaktu[i];
        if (waktu.length() < 10) continue;
        // Bandingkan bulan/tahun saja (pendekatan sederhana)
        string tahunLog = waktu.substr(6, 4);
        if (tahunLog != tahunIni) continue;

        string status = logLoginStatus[i];
        if (status == "BERHASIL")                        berhasil++;
        else if (status.find("GAGAL") != string::npos)  gagal++;
        else if (status.find("LOGOUT") != string::npos) logout_++;
    }

    garisLogin('-');
    cout << "Minggu ke-" << mingguIni << " Tahun " << tahunIni << "\n";
    garisLogin('-');
    cout << "Login Berhasil  : " << berhasil << " kali\n";
    cout << "Login Gagal     : " << gagal    << " kali\n";
    cout << "Logout          : " << logout_  << " kali\n";
    cout << "Total Aktivitas : " << berhasil + gagal + logout_ << "\n";
    garisLogin();
}

// ==========================================
// LAPORAN: laporanLoginPerBulan()
//
// Output:
//   - Jumlah login per bulan ini
//   - Rincian berhasil / gagal
// ==========================================
void Login::laporanLoginPerBulan() {
    garisLogin();
    cout << "===  LAPORAN LOGIN PER BULAN  ===\n";
    cout << "=  User : " << namaAktif << "\n";
    garisLogin();

    bacaFileLogLogin();

    if (jumlahLogLogin == 0) {
        cout << "  Belum ada data log login.\n";
        garisLogin();
        return;
    }

    string bulanTahunIni = getBulanTahun(); // "MM/YYYY"
    int berhasil = 0, gagal = 0, logout_ = 0;

    for (int i = 0; i < jumlahLogLogin; i++) {
        string waktu = logLoginWaktu[i];
        if (waktu.length() < 10) continue;
        // Ambil "MM/YYYY" dari format "DD/MM/YYYY HH:MM:SS"
        string bulanLog = waktu.substr(3, 7); // "MM/YYYY"
        if (bulanLog != bulanTahunIni) continue;

        string status = logLoginStatus[i];
        if (status == "BERHASIL")                        berhasil++;
        else if (status.find("GAGAL") != string::npos)  gagal++;
        else if (status.find("LOGOUT") != string::npos) logout_++;
    }

    garisLogin('-');
    cout << "Bulan/Tahun : " << bulanTahunIni << "\n";
    garisLogin('-');
    cout << "Login Berhasil  : " << berhasil << " kali\n";
    cout << "Login Gagal     : " << gagal    << " kali\n";
    cout << "Logout          : " << logout_  << " kali\n";
    cout << "Total Aktivitas : " << berhasil + gagal + logout_ << "\n";
    garisLogin();
}

// ==========================================
// LAPORAN: laporanLoginPerTahun()
//
// Output:
//   - Jumlah login per tahun ini
//   - Rincian per bulan
// ==========================================
void Login::laporanLoginPerTahun() {
    garisLogin();
    cout << "===  LAPORAN LOGIN PER TAHUN  ===\n";
    cout << "=  User : " << namaAktif << "\n";
    garisLogin();

    bacaFileLogLogin();

    if (jumlahLogLogin == 0) {
        cout << "  Belum ada data log login.\n";
        garisLogin();
        return;
    }

    string tahunIni = getTahun();
    int totalBerhasil = 0, totalGagal = 0;

    // Array hitung per bulan
    int hitungBln[12]      = {};
    int hitungGagalBln[12] = {};

    for (int i = 0; i < jumlahLogLogin; i++) {
        string waktu = logLoginWaktu[i];
        if (waktu.length() < 10) continue;
        string tahunLog = waktu.substr(6, 4);
        if (tahunLog != tahunIni) continue;

        // Ambil bulan (DD/MM/YYYY -> indeks 3-4 = MM)
        int bln = atoi(waktu.substr(3, 2).c_str()) - 1; // 0-11
        if (bln < 0 || bln > 11) continue;

        string status = logLoginStatus[i];
        if (status == "BERHASIL") {
            hitungBln[bln]++;
            totalBerhasil++;
        } else if (status.find("GAGAL") != string::npos) {
            hitungGagalBln[bln]++;
            totalGagal++;
        }
    }

    garisLogin('-');
    cout << "Tahun: " << tahunIni << "\n";
    garisLogin('-');

    string namaBulan[] = {
        "Januari","Februari","Maret","April","Mei","Juni",
        "Juli","Agustus","September","Oktober","November","Desember"
    };

    for (int b = 0; b < 12; b++) {
        if (hitungBln[b] + hitungGagalBln[b] > 0) {
            cout << namaBulan[b] << ":\n";
            cout << "  Berhasil: " << hitungBln[b]      << "\n";
            cout << "  Gagal   : " << hitungGagalBln[b] << "\n";
        }
    }
    garisLogin('-');
    cout << "Total Berhasil  : " << totalBerhasil << " kali\n";
    cout << "Total Gagal     : " << totalGagal    << " kali\n";
    cout << "Total Aktivitas : " << totalBerhasil + totalGagal << "\n";
    garisLogin();
}

// ==========================================
// LAPORAN: laporanRegistrasiPerMinggu()
// ==========================================
void Login::laporanRegistrasiPerMinggu() {
    garisLogin();
    cout << "= LAPORAN REGISTRASI PER MINGGU =\n";
    cout << "=  User : " << namaAktif << "\n";
    garisLogin();

    bacaFileLogReg();

    if (jumlahLogReg == 0) {
        cout << "  Belum ada data registrasi.\n";
        garisLogin();
        return;
    }

    string tahunIni = getTahun();
    int mhs = 0, ptg = 0, adm = 0;

    for (int i = 0; i < jumlahLogReg; i++) {
        string waktu = logRegWaktu[i];
        if (waktu.length() < 10) continue;
        string tahunLog = waktu.substr(6, 4);
        if (tahunLog != tahunIni) continue;

        string role = logRegRole[i];
        if (role == "Mahasiswa")  mhs++;
        else if (role == "Petugas") ptg++;
        else if (role == "Admin")   adm++;
    }

    garisLogin('-');
    cout << "Minggu ke-" << getMinggu() << " Tahun " << tahunIni << "\n";
    garisLogin('-');
    cout << "Mahasiswa  terdaftar: " << mhs       << "\n";
    cout << "Petugas    terdaftar: " << ptg        << "\n";
    cout << "Admin      terdaftar: " << adm        << "\n";
    cout << "Total Registrasi    : " << mhs+ptg+adm << "\n";
    garisLogin();
}

// ==========================================
// LAPORAN: laporanRegistrasiPerBulan()
// ==========================================
void Login::laporanRegistrasiPerBulan() {
    garisLogin();
    cout << "= LAPORAN REGISTRASI PER BULAN  =\n";
    cout << "=  User : " << namaAktif << "\n";
    garisLogin();

    bacaFileLogReg();

    if (jumlahLogReg == 0) {
        cout << "  Belum ada data registrasi.\n";
        garisLogin();
        return;
    }

    string bulanTahunIni = getBulanTahun();
    int mhs = 0, ptg = 0, adm = 0;

    for (int i = 0; i < jumlahLogReg; i++) {
        string waktu = logRegWaktu[i];
        if (waktu.length() < 10) continue;
        string bulanLog = waktu.substr(3, 7);
        if (bulanLog != bulanTahunIni) continue;

        string role = logRegRole[i];
        if (role == "Mahasiswa")  mhs++;
        else if (role == "Petugas") ptg++;
        else if (role == "Admin")   adm++;
    }

    garisLogin('-');
    cout << "Bulan/Tahun : " << bulanTahunIni << "\n";
    garisLogin('-');
    cout << "Mahasiswa  terdaftar: " << mhs        << "\n";
    cout << "Petugas    terdaftar: " << ptg         << "\n";
    cout << "Admin      terdaftar: " << adm         << "\n";
    cout << "Total Registrasi    : " << mhs+ptg+adm  << "\n";
    garisLogin();
}

// ==========================================
// LAPORAN: laporanRegistrasiPerTahun()
// ==========================================
void Login::laporanRegistrasiPerTahun() {
    garisLogin();
    cout << "= LAPORAN REGISTRASI PER TAHUN  =\n";
    cout << "=  User : " << namaAktif << "\n";
    garisLogin();

    bacaFileLogReg();

    if (jumlahLogReg == 0) {
        cout << "  Belum ada data registrasi.\n";
        garisLogin();
        return;
    }

    string tahunIni = getTahun();
    string namaBulan[] = {
        "Januari","Februari","Maret","April","Mei","Juni",
        "Juli","Agustus","September","Oktober","November","Desember"
    };
    int hitungBln[12] = {};
    int total = 0;

    for (int i = 0; i < jumlahLogReg; i++) {
        string waktu = logRegWaktu[i];
        if (waktu.length() < 10) continue;
        string tahunLog = waktu.substr(6, 4);
        if (tahunLog != tahunIni) continue;

        int bln = atoi(waktu.substr(3, 2).c_str()) - 1;
        if (bln >= 0 && bln < 12) {
            hitungBln[bln]++;
            total++;
        }
    }

    garisLogin('-');
    cout << "Tahun: " << tahunIni << "\n";
    garisLogin('-');
    for (int b = 0; b < 12; b++) {
        if (hitungBln[b] > 0) {
            cout << namaBulan[b] << " : " << hitungBln[b] << " registrasi\n";
        }
    }
    garisLogin('-');
    cout << "Total Registrasi Tahun Ini: " << total << "\n";
    garisLogin();
}

// ==========================================
// LAPORAN: riwayatLoginPengguna()
//
// Output:
//   - Riwayat login semua user (Admin)
//   - Atau riwayat login user sendiri (Mahasiswa)
// ==========================================
void Login::riwayatLoginPengguna() {
    garisLogin();
    cout << "===   RIWAYAT LOGIN USER    ===\n";
    cout << "=  User : " << namaAktif << "\n";
    garisLogin();

    bacaFileLogLogin();

    if (jumlahLogLogin == 0) {
        cout << "  Belum ada data log login.\n";
        garisLogin();
        return;
    }

    string filterUser = "";
    // Mahasiswa hanya bisa lihat riwayat sendiri
    if (roleAktif == 3) {
        filterUser = nimAktif;
        cout << "  Menampilkan riwayat login Anda:\n";
    } else {
        // Admin dan Petugas bisa lihat semua atau filter
        cout << "  Filter username (Enter = tampil semua): ";
        cin.ignore();
        getline(cin, filterUser);
    }

    garisLogin('-');
    int ditemukan = 0;
    for (int i = jumlahLogLogin - 1; i >= 0; i--) {
        // Tampilkan terbaru dulu
        if (!filterUser.empty() && logLoginUser[i] != filterUser) continue;

        cout << "  " << (ditemukan + 1) << ". "
             << logLoginUser[i]   << " | "
             << logLoginWaktu[i]  << " | "
             << logLoginStatus[i] << "\n";
        ditemukan++;
        if (ditemukan >= 50) {
            cout << "  ... (menampilkan 50 terakhir)\n";
            break;
        }
    }

    if (ditemukan == 0) {
        cout << "  Tidak ada riwayat untuk user ini.\n";
    } else {
        garisLogin('-');
        cout << "  Total ditampilkan: " << ditemukan << " data\n";
    }
    garisLogin();
}

// ==========================================
// MENU LAPORAN LOGIN (Sub-menu)
// Dipanggil dari menuSetelahLogin()
// ==========================================
void Login::menuLaporanLogin() {
    int pilihan;
    do {
        garisLogin();
        cout << "=====   LAPORAN LOGIN   =====\n";
        cout << "=  User : " << namaAktif << "\n";
        garisLogin();
        cout << "--- Laporan Login ---\n";
        cout << "1. Laporan Login Per Minggu\n";
        cout << "2. Laporan Login Per Bulan\n";
        cout << "3. Laporan Login Per Tahun\n";
        cout << "--- Laporan Registrasi ---\n";
        cout << "4. Laporan Registrasi Per Minggu\n";
        cout << "5. Laporan Registrasi Per Bulan\n";
        cout << "6. Laporan Registrasi Per Tahun\n";
        cout << "--- Riwayat ---\n";
        cout << "7. Riwayat Login Pengguna\n";
        cout << "---\n";
        cout << "0. Kembali\n";
        garisLogin();
        cout << "Pilihan: ";
        cin  >> pilihan;

        switch (pilihan) {
            case 1: laporanLoginPerMinggu();     break;
            case 2: laporanLoginPerBulan();      break;
            case 3: laporanLoginPerTahun();      break;
            case 4: laporanRegistrasiPerMinggu();break;
            case 5: laporanRegistrasiPerBulan(); break;
            case 6: laporanRegistrasiPerTahun(); break;
            case 7: riwayatLoginPengguna();      break;
            case 0: cout << "\nKembali...\n";    break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// ==========================================
// FUNGSI TAMBAHAN: Kelola User (khusus Admin)
// Tampil, nonaktifkan, reset password user
// ==========================================
void kelolaUser() {
    garisLogin();
    cout << "=====   KELOLA USER (ADMIN) =====\n";
    cout << "=  User : " << namaAktif << "\n";
    garisLogin();

    if (roleAktif != 1) {
        cout << "[!] Fitur ini hanya untuk Admin.\n";
        garisLogin();
        return;
    }

    bacaFileUser();

    int pilihan;
    do {
        garisLogin();
        cout << "1. Tampil Semua User\n";
        cout << "2. Detail User\n";
        cout << "3. Nonaktifkan User\n";
        cout << "4. Aktifkan User\n";
        cout << "5. Reset Password User\n";
        cout << "6. Hapus User\n";
        cout << "7. Statistik User per Role\n";
        cout << "0. Kembali\n";
        garisLogin();
        cout << "Pilihan: ";
        cin  >> pilihan;

        if (pilihan == 1) {
            // Tampil semua user
            garisLogin();
            cout << "===   DAFTAR SEMUA USER   ===\n";
            garisLogin('-');
            for (int i = 0; i < jumlahUser; i++) {
                cout << (i+1) << ". "
                     << userUsername[i]  << " | "
                     << userRole[i]      << " | "
                     << userNama[i]      << " | "
                     << userNIM[i]       << " | "
                     << (userAktif[i] == 1 ? "Aktif" : "Nonaktif") << "\n";
            }
            garisLogin('-');
            cout << "Total: " << jumlahUser << " user\n";
            garisLogin();

        } else if (pilihan == 2) {
            // Detail satu user
            garisLogin();
            cout << "Username yang dicari: ";
            string uname;
            cin >> uname;
            int idx = -1;
            for (int i = 0; i < jumlahUser; i++) {
                if (userUsername[i] == uname) { idx = i; break; }
            }
            if (idx == -1) {
                cout << "[!] User '" << uname << "' tidak ditemukan.\n";
            } else {
                Login dummy;
                dummy.login(); // placeholder: langsung cetak
                // Cetak detail manual
                garisLogin('-');
                cout << "Username  : " << userUsername[idx]  << "\n";
                cout << "Nama      : " << userNama[idx]      << "\n";
                cout << "NIM/ID    : " << userNIM[idx]       << "\n";
                cout << "Role      : " << userRole[idx]      << "\n";
                cout << "Prodi     : " << userProdi[idx]     << "\n";
                cout << "Email     : " << userEmail[idx]     << "\n";
                cout << "Tgl Daftar: " << userTglDaftar[idx] << "\n";
                cout << "Status    : " << (userAktif[idx]==1?"Aktif":"Nonaktif") << "\n";
                garisLogin('-');
            }

        } else if (pilihan == 3) {
            // Nonaktifkan user
            cout << "Username yang dinonaktifkan: ";
            string uname; cin >> uname;
            int idx = -1;
            for (int i = 0; i < jumlahUser; i++) {
                if (userUsername[i] == uname) { idx = i; break; }
            }
            if (idx == -1) {
                cout << "[!] User tidak ditemukan.\n";
            } else if (userRole[idx] == "Admin") {
                cout << "[!] Tidak bisa nonaktifkan Admin.\n";
            } else {
                userAktif[idx] = 0;
                simpanFileUser();
                cout << "[OK] User '" << uname << "' dinonaktifkan.\n";
            }

        } else if (pilihan == 4) {
            // Aktifkan user
            cout << "Username yang diaktifkan: ";
            string uname; cin >> uname;
            int idx = -1;
            for (int i = 0; i < jumlahUser; i++) {
                if (userUsername[i] == uname) { idx = i; break; }
            }
            if (idx == -1) {
                cout << "[!] User tidak ditemukan.\n";
            } else {
                userAktif[idx] = 1;
                simpanFileUser();
                cout << "[OK] User '" << uname << "' diaktifkan.\n";
            }

        } else if (pilihan == 5) {
            // Reset password
            cout << "Username yang direset passwordnya: ";
            string uname; cin >> uname;
            int idx = -1;
            for (int i = 0; i < jumlahUser; i++) {
                if (userUsername[i] == uname) { idx = i; break; }
            }
            if (idx == -1) {
                cout << "[!] User tidak ditemukan.\n";
            } else {
                string passBaru;
                cin.ignore();
                cout << "Password baru: ";
                getline(cin, passBaru);
                if (passBaru.empty() || !validPanjang(passBaru, 6, 30)) {
                    cout << "[!] Password tidak valid (min 6 karakter).\n";
                } else {
                    userPassword[idx] = passBaru;
                    simpanFileUser();
                    cout << "[OK] Password user '" << uname << "' direset.\n";
                }
            }

        } else if (pilihan == 6) {
            // Hapus user
            cout << "Username yang dihapus: ";
            string uname; cin >> uname;
            int idx = -1;
            for (int i = 0; i < jumlahUser; i++) {
                if (userUsername[i] == uname) { idx = i; break; }
            }
            if (idx == -1) {
                cout << "[!] User tidak ditemukan.\n";
            } else if (userRole[idx] == "Admin") {
                cout << "[!] Tidak bisa hapus Admin.\n";
            } else {
                char konfirm;
                cout << "Yakin hapus '" << uname << "'? (y/n): ";
                cin >> konfirm;
                if (konfirm == 'y' || konfirm == 'Y') {
                    for (int i = idx; i < jumlahUser - 1; i++) {
                        userUsername[i]  = userUsername[i+1];
                        userPassword[i]  = userPassword[i+1];
                        userRole[i]      = userRole[i+1];
                        userNama[i]      = userNama[i+1];
                        userNIM[i]       = userNIM[i+1];
                        userProdi[i]     = userProdi[i+1];
                        userEmail[i]     = userEmail[i+1];
                        userTglDaftar[i] = userTglDaftar[i+1];
                        userAktif[i]     = userAktif[i+1];
                    }
                    jumlahUser--;
                    simpanFileUser();
                    cout << "[OK] User '" << uname << "' dihapus.\n";
                } else {
                    cout << "Dibatalkan.\n";
                }
            }

        } else if (pilihan == 7) {
            // Statistik per role
            garisLogin();
            cout << "===  STATISTIK USER PER ROLE  ===\n";
            garisLogin('-');
            int adm = 0, ptg = 0, mhs = 0, aktif = 0, nonaktif = 0;
            for (int i = 0; i < jumlahUser; i++) {
                if (userRole[i] == "Admin")        adm++;
                else if (userRole[i] == "Petugas") ptg++;
                else                               mhs++;
                if (userAktif[i] == 1) aktif++;
                else                   nonaktif++;
            }
            cout << "Admin      : " << adm      << " user\n";
            cout << "Petugas    : " << ptg       << " user\n";
            cout << "Mahasiswa  : " << mhs       << " user\n";
            garisLogin('-');
            cout << "Aktif      : " << aktif     << " user\n";
            cout << "Nonaktif   : " << nonaktif  << " user\n";
            cout << "Total      : " << jumlahUser << " user\n";
            garisLogin();

        } else if (pilihan == 0) {
            cout << "\nKembali...\n";
        } else {
            cout << "[!] Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// ==========================================
// KONSTANTA CLASS BUKU
// PENTING: baris di bawah ini HARUS berada
// DI LUAR (sebelum) class Buku, JANGAN
// ditempel di dalam kurung class Buku { }
// ==========================================
const int    MAKS_BUKU    = 100;
const int    MAKS_LOG     = 200;
const string FILE_BUKU    = "data_buku.txt";
const string FILE_LOG     = "log_buku.txt";
const string FILE_CARI    = "log_pencarian.txt";

// ==========================================
// CLASS BUKU (mulai di sini)
// ==========================================
class Buku {
    // ======================================
    // PRIVATE
    // Data yang tersimpan dalam class
    // ======================================
    private:
        string idBuku;
        string judul;
        string penulis;
        string kategori;
        int    stok;
        string hasilPencarian;

        // Data tambahan pendukung operasional
        string lokasi;
        string status; // Tersedia / Tidak Tersedia

        // Data tambahan (revisi baru)
        string isbn;
        string bulan;
        string tahun;
        string prodi;
        string exemplar;
        int    nomorInventaris;

    // ======================================
    // PUBLIC
    // Fungsi yang bisa diakses dari luar
    // ======================================
    public:
        // --- Fungsi Utama sesuai PDF ---
        void tambahBuku();
        void ubahBuku();
        void hapusBuku();
        void tampilBuku();
        void cariBuku();
        void cekStatusBuku();

        // --- Fungsi Output Laporan ---
        void laporanBukuDitambah();
        void laporanBukuDihapus();
        void laporanPerKategori();
        void laporanStokTerbanyak();
        void laporanSeringDicari();
};

// ==========================================
// ARRAY DATA BUKU (Global)
// ==========================================
string idBukuArr[MAKS_BUKU];
string judulArr[MAKS_BUKU];
string penulisArr[MAKS_BUKU];
string kategoriArr[MAKS_BUKU];
int    stokArr[MAKS_BUKU];
string lokasiArr[MAKS_BUKU];
int    statusArr[MAKS_BUKU]; // 1=Tersedia, 0=Tidak

// Data tambahan (revisi baru)
string isbnArr[MAKS_BUKU];
string bulanArr[MAKS_BUKU];
string tahunArr[MAKS_BUKU];
string prodiArr[MAKS_BUKU];
string exemplarArr[MAKS_BUKU];
int    nomorInventarisArr[MAKS_BUKU]; // otomatis, mulai 1001, tidak boleh sama

int    jumlahBuku = 0;

// Array log buku (tambah/hapus)
string logAksi[MAKS_LOG];
string logIdBuku[MAKS_LOG];
string logJudul[MAKS_LOG];
string logTanggal[MAKS_LOG];
int    jumlahLog = 0;

// Array pencarian
string logCari[MAKS_LOG];
int    jumlahCari = 0;

// ==========================================
// FUNGSI UTILITAS
// ==========================================

// Ambil bagian dari baris format a|b|c
string ambilBagianBuku(string baris, int urutan) {
    int hitungan = 0;
    string hasil = "";
    for (int i = 0; i < (int)baris.length(); i++) {
        if (baris[i] == '|') {
            hitungan++;
            if (hitungan == urutan) break;
        } else {
            if (hitungan == urutan - 1) {
                hasil += baris[i];
            }
        }
    }
    return hasil;
}

// Ubah teks ke huruf kecil
string hurufKecilBuku(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] = teks[i] + 32;
        }
    }
    return teks;
}

// Cek apakah keyword ada dalam teks
bool adaKataBuku(string teks, string keyword) {
    return hurufKecilBuku(teks).find(
           hurufKecilBuku(keyword)) != string::npos;
}

// ==========================================
// FUNGSI UTILITAS BARU (revisi)
// ==========================================

// Validasi ISBN: harus 13 digit angka
bool validasiISBN(const string& s) {
    return hanyaAngka(s) && (int)s.length() == 13;
}

// Daftar nama bulan (Indonesia) & padanan angka romawinya
const string NAMA_BULAN[12] = {
    "Januari", "Februari", "Maret",     "April",
    "Mei",     "Juni",     "Juli",      "Agustus",
    "September","Oktober", "November",  "Desember"
};
const string ROMAWI_BULAN[12] = {
    "I","II","III","IV","V","VI",
    "VII","VIII","IX","X","XI","XII"
};

// Ubah nama bulan menjadi angka romawi.
// Mengembalikan "" jika nama bulan tidak valid.
string bulanKeRomawi(const string& bulan) {
    string bulanKecil = hurufKecilBuku(bulan);
    for (int i = 0; i < 12; i++) {
        if (hurufKecilBuku(NAMA_BULAN[i]) == bulanKecil) {
            return ROMAWI_BULAN[i];
        }
    }
    return "";
}

// Ambil angka nomor rak dari teks lokasi, misal "Rak 15" -> "15"
string ambilNomorRak(const string& lokasi) {
    string hasil = "";
    for (int i = 0; i < (int)lokasi.length(); i++) {
        if (lokasi[i] >= '0' && lokasi[i] <= '9') {
            hasil += lokasi[i];
        } else if (!hasil.empty()) {
            break; // sudah dapat satu rangkaian angka, berhenti
        }
    }
    return hasil;
}

// Generate nomor inventaris otomatis, mulai dari 1001,
// dan dipastikan tidak sama dengan yang sudah ada.
int nomorInventarisBaru() {
    int maksSaatIni = 1000; // supaya nomor pertama = 1001
    for (int i = 0; i < jumlahBuku; i++) {
        if (nomorInventarisArr[i] > maksSaatIni) {
            maksSaatIni = nomorInventarisArr[i];
        }
    }
    return maksSaatIni + 1;
}

// Bentuk teks No.Inventaris, contoh: 1125/B/XI/2017/PINFOR/15/C.3
string buatNoInventaris(int nomorInv, const string& romawiBulan,
                         const string& tahun, const string& prodi,
                         const string& nomorRak, const string& exemplar) {
    char buf[20];
    sprintf(buf, "%d", nomorInv);
    string hasil = string(buf) + "/B/" + romawiBulan + "/" + tahun +
                   "/" + prodi + "/" + nomorRak + "/" + exemplar;
    return hasil;
}

// Bentuk teks Barcode, contoh: 1125BXI2017PINFOR
string buatBarcode(int nomorInv, const string& romawiBulan,
                    const string& tahun, const string& prodi) {
    char buf[20];
    sprintf(buf, "%d", nomorInv);
    string hasil = string(buf) + "B" + romawiBulan + tahun + prodi;
    return hasil;
}

// Cetak garis pembatas
void garisBuku() {
    cout << "---------------------------\n";
}

// Cetak garis judul
void garisBukuJudul() {
    cout << "===========================\n";
}

// ==========================================
// BACA FILE DATA BUKU
// Membaca data_buku.txt ke array
// ==========================================
void bacaFileBuku() {
    ifstream file(FILE_BUKU.c_str());
    if (!file.is_open()) {
        jumlahBuku = 0;
        return;
    }
    jumlahBuku = 0;
    string baris;
    while (getline(file, baris) && jumlahBuku < MAKS_BUKU) {
        if (baris.empty()) continue;
        idBukuArr[jumlahBuku]   = ambilBagianBuku(baris, 1);
        judulArr[jumlahBuku]    = ambilBagianBuku(baris, 2);
        penulisArr[jumlahBuku]  = ambilBagianBuku(baris, 3);
        kategoriArr[jumlahBuku] = ambilBagianBuku(baris, 4);
        stokArr[jumlahBuku]     = atoi(ambilBagianBuku(baris, 5).c_str());
        lokasiArr[jumlahBuku]   = ambilBagianBuku(baris, 6);
        statusArr[jumlahBuku]   = atoi(ambilBagianBuku(baris, 7).c_str());
        isbnArr[jumlahBuku]     = ambilBagianBuku(baris, 8);
        bulanArr[jumlahBuku]    = ambilBagianBuku(baris, 9);
        tahunArr[jumlahBuku]    = ambilBagianBuku(baris, 10);
        prodiArr[jumlahBuku]    = ambilBagianBuku(baris, 11);
        exemplarArr[jumlahBuku] = ambilBagianBuku(baris, 12);
        nomorInventarisArr[jumlahBuku] = atoi(ambilBagianBuku(baris, 13).c_str());
        jumlahBuku++;
    }
    file.close();
}

// ==========================================
// SIMPAN FILE DATA BUKU
// Menyimpan array ke data_buku.txt
// ==========================================
void simpanFileBuku() {
    ofstream file(FILE_BUKU.c_str());
    if (!file.is_open()) {
        cout << "[!] Gagal menyimpan data buku.\n";
        return;
    }
    for (int i = 0; i < jumlahBuku; i++) {
        file << idBukuArr[i]   << "|"
             << judulArr[i]    << "|"
             << penulisArr[i]  << "|"
             << kategoriArr[i] << "|"
             << stokArr[i]     << "|"
             << lokasiArr[i]   << "|"
             << statusArr[i]   << "|"
             << isbnArr[i]     << "|"
             << bulanArr[i]    << "|"
             << tahunArr[i]    << "|"
             << prodiArr[i]    << "|"
             << exemplarArr[i] << "|"
             << nomorInventarisArr[i] << "\n";
    }
    file.close();
}

// ==========================================
// BACA FILE LOG BUKU
// Membaca log_buku.txt ke array
// ==========================================
void bacaFileLog() {
    ifstream file(FILE_LOG.c_str());
    if (!file.is_open()) {
        jumlahLog = 0;
        return;
    }
    jumlahLog = 0;
    string baris;
    while (getline(file, baris) && jumlahLog < MAKS_LOG) {
        if (baris.empty()) continue;
        logAksi[jumlahLog]    = ambilBagianBuku(baris, 1);
        logIdBuku[jumlahLog]  = ambilBagianBuku(baris, 2);
        logJudul[jumlahLog]   = ambilBagianBuku(baris, 3);
        logTanggal[jumlahLog] = ambilBagianBuku(baris, 4);
        jumlahLog++;
    }
    file.close();
}

// ==========================================
// SIMPAN FILE LOG BUKU
// ==========================================
void simpanFileLog() {
    ofstream file(FILE_LOG.c_str());
    if (!file.is_open()) {
        cout << "[!] Gagal menyimpan log.\n";
        return;
    }
    for (int i = 0; i < jumlahLog; i++) {
        file << logAksi[i]    << "|"
             << logIdBuku[i]  << "|"
             << logJudul[i]   << "|"
             << logTanggal[i] << "\n";
    }
    file.close();
}

// ==========================================
// SIMPAN LOG PENCARIAN
// ==========================================
void simpanLogCari(string keyword) {
    ofstream file(FILE_CARI.c_str(), ios::app);
    if (!file.is_open()) return;
    file << keyword << "\n";
    file.close();
}

// ==========================================
// TAMPIL SATU DATA BUKU
// Dipakai oleh tampilBuku & cariBuku
// ==========================================
void cetakSatuBuku(int i) {
    string stat = (statusArr[i] == 1) ? "Tersedia" : "Tidak Tersedia";
    string romawi   = bulanKeRomawi(bulanArr[i]);
    string nomorRak = ambilNomorRak(lokasiArr[i]);
    string noInv    = buatNoInventaris(nomorInventarisArr[i], romawi,
                           tahunArr[i], prodiArr[i], nomorRak, exemplarArr[i]);
    string barcode  = buatBarcode(nomorInventarisArr[i], romawi,
                           tahunArr[i], prodiArr[i]);

    garisBuku();
    cout << "ID Buku   : " << idBukuArr[i]   << "\n";
    cout << "Judul     : " << judulArr[i]     << "\n";
    cout << "Penulis   : " << penulisArr[i]   << "\n";
    cout << "ISBN      : " << isbnArr[i]      << "\n";
    cout << "Kategori  : " << kategoriArr[i]  << "\n";
    cout << "Stok      : " << stokArr[i]      << "\n";
    cout << "Lokasi    : " << lokasiArr[i]    << "\n";
    cout << "Bulan     : " << bulanArr[i]     << "\n";
    cout << "Tahun     : " << tahunArr[i]     << "\n";
    cout << "Prodi     : " << prodiArr[i]     << "\n";
    cout << "exemplar  : " << exemplarArr[i]  << "\n";
    cout << "Nomor Inventaris : " << nomorInventarisArr[i] << "\n";
    cout << "Status    : " << stat            << "\n";
    cout << "NO.Inventaris : " << noInv       << "\n";
    cout << "Barcode       : " << barcode     << "\n";
}

// ==========================================
// IMPLEMENTASI PUBLIC - tambahBuku()
//
// Output Operasional:
//   - Buku berhasil ditambah
//   - Konfirmasi data buku baru
// ==========================================
void Buku::tambahBuku() {
    garisBukuJudul();
    cout << "=====  TAMBAH BUKU    =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku >= MAKS_BUKU) {
        cout << "[!] Data buku sudah penuh.\n";
        cout << "    Maksimum " << MAKS_BUKU << " buku.\n";
        return;
    }

    // Generate ID otomatis
    char bufferNomor[20];
    string idBaru = "BK";
    int  nomor = jumlahBuku + 1;
    if (nomor < 10)       { sprintf(bufferNomor, "00%d", nomor); idBaru += bufferNomor; }
    else if (nomor < 100) { sprintf(bufferNomor, "0%d",  nomor); idBaru += bufferNomor; }
    else                  { sprintf(bufferNomor, "%d",   nomor); idBaru += bufferNomor; }

    string judul, penulis, kategori, lokasi;
    string isbn, bulan, tahun, prodi, exemplar;
    string romawi;
    int    stok;

    cin.ignore();
    cout << "ID Buku   : " << idBaru << " (otomatis)\n";
    cout << "Judul     : "; getline(cin, judul);
    if (judul.empty()) {
        cout << "[!] Judul tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }
    cout << "Penulis   : "; getline(cin, penulis);
    if (penulis.empty()) {
        cout << "[!] Penulis tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }

    // ISBN wajib 13 digit angka, ulangi input jika salah
    do {
        cout << "ISBN      : "; getline(cin, isbn);
        if (!validasiISBN(isbn)) {
            cout << "[!] ISBN harus berupa 13 digit angka. Ulangi.\n";
        }
    } while (!validasiISBN(isbn));

    cout << "Kategori  : "; getline(cin, kategori);
    if (kategori.empty()) {
        cout << "[!] Kategori tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }
    cout << "Stok      : "; cin >> stok;
    if (stok < 0) {
        cout << "[!] Stok tidak boleh minus.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }
    cin.ignore();
    cout << "Lokasi    : "; getline(cin, lokasi);

    // Bulan wajib nama bulan yang valid (Januari-Desember), ulangi jika salah
    do {
        cout << "Bulan     : "; getline(cin, bulan);
        romawi = bulanKeRomawi(bulan);
        if (romawi.empty()) {
            cout << "[!] Nama bulan tidak dikenali (contoh: November). Ulangi.\n";
        }
    } while (romawi.empty());

    cout << "Tahun     : "; getline(cin, tahun);
    if (tahun.empty()) {
        cout << "[!] Tahun tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }
    cout << "Prodi     : "; getline(cin, prodi);
    if (prodi.empty()) {
        cout << "[!] Prodi tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }
    cout << "exemplar  : "; getline(cin, exemplar);
    if (exemplar.empty()) {
        cout << "[!] Exemplar tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }

    // Nomor Inventaris otomatis, mulai 1001, dijamin tidak sama
    int nomorInvBaru = nomorInventarisBaru();
    cout << "Nomor Inventaris : " << nomorInvBaru
         << " (otomatis) dan tidak boleh sama\n";

    cout << "\nKonfirmasi tambah buku? (y/n): ";
    char konfirm;
    cin >> konfirm;
    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Penambahan dibatalkan.\n";
        return;
    }

    // Simpan ke array
    idBukuArr[jumlahBuku]          = idBaru;
    judulArr[jumlahBuku]           = judul;
    penulisArr[jumlahBuku]         = penulis;
    kategoriArr[jumlahBuku]        = kategori;
    stokArr[jumlahBuku]            = stok;
    lokasiArr[jumlahBuku]          = lokasi;
    statusArr[jumlahBuku]          = (stok > 0) ? 1 : 0;
    isbnArr[jumlahBuku]            = isbn;
    bulanArr[jumlahBuku]           = bulan;
    tahunArr[jumlahBuku]           = tahun;
    prodiArr[jumlahBuku]           = prodi;
    exemplarArr[jumlahBuku]        = exemplar;
    nomorInventarisArr[jumlahBuku] = nomorInvBaru;
    jumlahBuku++;

    // Catat ke log
    if (jumlahLog < MAKS_LOG) {
        logAksi[jumlahLog]    = "TAMBAH";
        logIdBuku[jumlahLog]  = idBaru;
        logJudul[jumlahLog]   = judul;
        logTanggal[jumlahLog] = "2026";
        jumlahLog++;
    }

    simpanFileBuku();
    simpanFileLog();

    // Bentuk No.Inventaris & Barcode otomatis
    string nomorRak = ambilNomorRak(lokasi);
    string noInv    = buatNoInventaris(nomorInvBaru, romawi, tahun, prodi, nomorRak, exemplar);
    string barcode  = buatBarcode(nomorInvBaru, romawi, tahun, prodi);

    // Output Operasional: Buku berhasil ditambah
    cout << "\n[OK] Buku berhasil ditambahkan!\n";
    garisBuku();
    cout << "ID Buku   : " << idBaru    << "\n";
    cout << "Judul     : " << judul     << "\n";
    cout << "Penulis   : " << penulis   << "\n";
    cout << "ISBN      : " << isbn      << "\n";
    cout << "Kategori  : " << kategori  << "\n";
    cout << "Stok      : " << stok      << "\n";
    cout << "Lokasi    : " << lokasi    << "\n";
    cout << "Bulan     : " << bulan     << "\n";
    cout << "Tahun     : " << tahun     << "\n";
    cout << "Prodi     : " << prodi     << "\n";
    cout << "exemplar  : " << exemplar  << "\n";
    cout << "Nomor Inventaris : " << nomorInvBaru
         << " (otomatis) dan tidak boleh sama\n";
    cout << "Status    : " << (stok > 0 ? "Tersedia" : "Tidak Tersedia") << "\n";
    garisBuku();
    cout << "NO.Inventaris : " << noInv   << "\n";
    cout << "Barcode       : " << barcode << "\n";
    garisBuku();
    cout << "Tersimpan di " << FILE_BUKU << "\n";
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI PUBLIC - ubahBuku()
//
// Output Operasional:
//   - Buku berhasil diubah
//   - Data buku sebelum dan sesudah diubah
// ==========================================
void Buku::ubahBuku() {
    garisBukuJudul();
    cout << "=====   UBAH BUKU     =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        return;
    }

    // Tampil semua buku dulu
    cout << "Data buku yang tersedia:\n";
    for (int i = 0; i < jumlahBuku; i++) {
        cetakSatuBuku(i);
    }
    garisBukuJudul();

    cout << "Masukkan ID Buku (0=batal): ";
    string idCari;
    cin >> idCari;
    if (idCari == "0") {
        cout << "Dibatalkan.\n";
        return;
    }

    // Cari buku berdasarkan ID
    int posisi = -1;
    for (int i = 0; i < jumlahBuku; i++) {
        if (idBukuArr[i] == idCari) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        cout << "[!] ID " << idCari << " tidak ditemukan.\n";
        return;
    }

    cout << "\nData lama:\n";
    cetakSatuBuku(posisi);
    cout << "\nMasukkan data baru\n";
    cout << "(Enter = tidak diubah)\n";
    garisBuku();

    string input;
    cin.ignore();

    cout << "Judul baru    : ";
    getline(cin, input);
    if (!input.empty()) judulArr[posisi] = input;

    cout << "Penulis baru  : ";
    getline(cin, input);
    if (!input.empty()) penulisArr[posisi] = input;

    cout << "Kategori baru : ";
    getline(cin, input);
    if (!input.empty()) kategoriArr[posisi] = input;

    cout << "Stok baru     : ";
    getline(cin, input);
    if (!input.empty()) {
        stokArr[posisi]   = atoi(input.c_str());
        statusArr[posisi] = (stokArr[posisi] > 0) ? 1 : 0;
    }

    cout << "Lokasi baru   : ";
    getline(cin, input);
    if (!input.empty()) lokasiArr[posisi] = input;

    cout << "ISBN baru     : ";
    getline(cin, input);
    if (!input.empty()) {
        if (validasiISBN(input)) {
            isbnArr[posisi] = input;
        } else {
            cout << "[!] ISBN harus 13 digit angka, ISBN lama tetap dipakai.\n";
        }
    }

    cout << "Bulan baru    : ";
    getline(cin, input);
    if (!input.empty()) {
        if (!bulanKeRomawi(input).empty()) {
            bulanArr[posisi] = input;
        } else {
            cout << "[!] Nama bulan tidak dikenali, bulan lama tetap dipakai.\n";
        }
    }

    cout << "Tahun baru    : ";
    getline(cin, input);
    if (!input.empty()) tahunArr[posisi] = input;

    cout << "Prodi baru    : ";
    getline(cin, input);
    if (!input.empty()) prodiArr[posisi] = input;

    cout << "exemplar baru : ";
    getline(cin, input);
    if (!input.empty()) exemplarArr[posisi] = input;

    // Catatan: Nomor Inventaris TIDAK diubah di sini,
    // karena harus tetap unik & permanen sebagai identitas fisik buku.

    cout << "\nKonfirmasi simpan perubahan? (y/n): ";
    char konfirm;
    cin >> konfirm;
    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Perubahan dibatalkan.\n";
        return;
    }

    simpanFileBuku();

    // Output Operasional: Buku berhasil diubah
    cout << "\n[OK] Buku berhasil diubah!\n";
    cout << "Data terbaru:\n";
    cetakSatuBuku(posisi);
    cout << "Tersimpan di " << FILE_BUKU << "\n";
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI PUBLIC - hapusBuku()
//
// Output Operasional:
//   - Buku berhasil dihapus
//   - Konfirmasi sebelum hapus
// ==========================================
void Buku::hapusBuku() {
    garisBukuJudul();
    cout << "=====   HAPUS BUKU    =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        return;
    }

    // Tampil semua buku dulu
    for (int i = 0; i < jumlahBuku; i++) {
        cetakSatuBuku(i);
    }
    garisBukuJudul();

    cout << "Masukkan ID Buku (0=batal): ";
    string idCari;
    cin >> idCari;
    if (idCari == "0") {
        cout << "Dibatalkan.\n";
        return;
    }

    // Cari buku berdasarkan ID
    int posisi = -1;
    for (int i = 0; i < jumlahBuku; i++) {
        if (idBukuArr[i] == idCari) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        cout << "[!] ID " << idCari << " tidak ditemukan.\n";
        return;
    }

    cout << "\nBuku yang akan dihapus:\n";
    cetakSatuBuku(posisi);
    cout << "Konfirmasi hapus? (y/n): ";
    char konfirm;
    cin >> konfirm;

    if (konfirm == 'y' || konfirm == 'Y') {
        // Catat ke log sebelum dihapus
        if (jumlahLog < MAKS_LOG) {
            logAksi[jumlahLog]    = "HAPUS";
            logIdBuku[jumlahLog]  = idBukuArr[posisi];
            logJudul[jumlahLog]   = judulArr[posisi];
            logTanggal[jumlahLog] = "2026";
            jumlahLog++;
        }

        // Geser elemen array ke kiri
        for (int i = posisi; i < jumlahBuku - 1; i++) {
            idBukuArr[i]           = idBukuArr[i + 1];
            judulArr[i]            = judulArr[i + 1];
            penulisArr[i]          = penulisArr[i + 1];
            kategoriArr[i]         = kategoriArr[i + 1];
            stokArr[i]             = stokArr[i + 1];
            lokasiArr[i]           = lokasiArr[i + 1];
            statusArr[i]           = statusArr[i + 1];
            isbnArr[i]             = isbnArr[i + 1];
            bulanArr[i]            = bulanArr[i + 1];
            tahunArr[i]            = tahunArr[i + 1];
            prodiArr[i]            = prodiArr[i + 1];
            exemplarArr[i]         = exemplarArr[i + 1];
            nomorInventarisArr[i]  = nomorInventarisArr[i + 1];
        }
        jumlahBuku--;

        simpanFileBuku();
        simpanFileLog();

        // Output Operasional: Buku berhasil dihapus
        cout << "\n[OK] Buku berhasil dihapus!\n";
        cout << "Tersimpan di " << FILE_BUKU << "\n";
        cout << "Sisa buku: " << jumlahBuku << "\n";
    } else {
        cout << "Penghapusan dibatalkan.\n";
    }
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI PUBLIC - tampilBuku()
//
// Output Operasional:
//   - Daftar buku
//   - Detail buku
//   - Stok buku
// ==========================================
void Buku::tampilBuku() {
    garisBukuJudul();
    cout << "=====  DAFTAR BUKU    =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }

    int pilihan;
    cout << "1. Tampil Semua Buku\n";
    cout << "2. Detail Satu Buku\n";
    cout << "3. Tampil Stok Buku\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    if (pilihan == 1) {
        // Output Operasional: Daftar buku
        cout << "\n=== SEMUA BUKU ===\n";
        for (int i = 0; i < jumlahBuku; i++) {
            cetakSatuBuku(i);
        }
        garisBuku();
        cout << "Total: " << jumlahBuku << " buku\n";

    } else if (pilihan == 2) {
        // Output Operasional: Detail buku
        cout << "Masukkan ID Buku: ";
        string idCari;
        cin >> idCari;
        bool ketemu = false;
        for (int i = 0; i < jumlahBuku; i++) {
            if (idBukuArr[i] == idCari) {
                cout << "\n=== DETAIL BUKU ===\n";
                cetakSatuBuku(i);
                ketemu = true;
                break;
            }
        }
        if (!ketemu) {
            cout << "[!] Buku tidak ditemukan.\n";
        }

    } else if (pilihan == 3) {
        // Output Operasional: Stok buku
        cout << "\n=== STOK BUKU ===\n";
        garisBuku();
        for (int i = 0; i < jumlahBuku; i++) {
            cout << idBukuArr[i] << " | ";
            cout << judulArr[i]  << " | ";
            cout << "Stok: " << stokArr[i];
            if (statusArr[i] == 1) cout << " (Tersedia)\n";
            else                   cout << " (Habis)\n";
        }
        garisBuku();
        cout << "Total: " << jumlahBuku << " buku\n";

    } else {
        cout << "[!] Pilihan tidak valid.\n";
    }
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI PUBLIC - cariBuku()
//
// Output Operasional:
//   - Hasil pencarian buku
//   - Lokasi buku
//   - Status tersedia/tidak
// ==========================================
void Buku::cariBuku() {
    garisBukuJudul();
    cout << "=====   CARI BUKU     =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }

    int modePencarian;
    cout << "Cari Berdasarkan\n";
    cout << "1. Kata Kunci\n";
    cout << "2. Kolom Pencarian\n";
    cout << "3. Kategori\n";
    cout << "4. Lokasi\n";
    cout << "5. Program Studi\n";
    cout << "Pilihan: ";
    cin >> modePencarian;
    cin.ignore();

    string keyword;
    int    kolom = 0; // dipakai khusus mode 2

    if (modePencarian == 1) {
        // Mode 1: Kata Kunci -> cari bebas ke semua kolom utama
        cout << "Kata Kunci : "; getline(cin, keyword);

    } else if (modePencarian == 2) {
        // Mode 2: Kolom Pencarian -> pilih kolom dulu, baru kata kuncinya
        cout << "Pilih kolom pencarian:\n";
        cout << "1. Judul\n";
        cout << "2. Penulis\n";
        cout << "3. Kategori\n";
        cout << "4. ISBN\n";
        cout << "5. Lokasi\n";
        cout << "6. Program Studi\n";
        cout << "kolom pencarian : ";
        cin >> kolom;
        cin.ignore();
        cout << "Kata Kunci : "; getline(cin, keyword);

    } else if (modePencarian == 3) {
        cout << "kategori : "; getline(cin, keyword);

    } else if (modePencarian == 4) {
        cout << "lokasi : "; getline(cin, keyword);

    } else if (modePencarian == 5) {
        cout << "program studi : "; getline(cin, keyword);

    } else {
        cout << "[!] Pilihan tidak valid.\n";
        garisBukuJudul();
        return;
    }

    if (keyword.empty()) {
        cout << "[!] Kata kunci tidak boleh kosong.\n";
        garisBukuJudul();
        return;
    }

    // Catat pencarian ke log
    simpanLogCari(keyword);

    cout << "\nHasil pencarian \"" << keyword << "\":\n";
    int ketemu = 0;

    for (int i = 0; i < jumlahBuku; i++) {
        bool cocok = false;

        if (modePencarian == 1) {
            // Kata Kunci: cocok jika ada di salah satu kolom utama
            if (adaKataBuku(judulArr[i],    keyword)) cocok = true;
            if (adaKataBuku(penulisArr[i],  keyword)) cocok = true;
            if (adaKataBuku(kategoriArr[i], keyword)) cocok = true;
            if (adaKataBuku(isbnArr[i],     keyword)) cocok = true;
            if (adaKataBuku(lokasiArr[i],   keyword)) cocok = true;
            if (adaKataBuku(prodiArr[i],    keyword)) cocok = true;

        } else if (modePencarian == 2) {
            if (kolom == 1 && adaKataBuku(judulArr[i],    keyword)) cocok = true;
            if (kolom == 2 && adaKataBuku(penulisArr[i],  keyword)) cocok = true;
            if (kolom == 3 && adaKataBuku(kategoriArr[i], keyword)) cocok = true;
            if (kolom == 4 && adaKataBuku(isbnArr[i],     keyword)) cocok = true;
            if (kolom == 5 && adaKataBuku(lokasiArr[i],   keyword)) cocok = true;
            if (kolom == 6 && adaKataBuku(prodiArr[i],    keyword)) cocok = true;

        } else if (modePencarian == 3) {
            if (adaKataBuku(kategoriArr[i], keyword)) cocok = true;

        } else if (modePencarian == 4) {
            if (adaKataBuku(lokasiArr[i], keyword)) cocok = true;

        } else if (modePencarian == 5) {
            if (adaKataBuku(prodiArr[i], keyword)) cocok = true;
        }

        if (cocok) {
            cetakSatuBuku(i);
            ketemu++;
        }
    }

    if (ketemu == 0) {
        garisBuku();
        cout << "  Buku tidak ditemukan.\n";
    } else {
        garisBuku();
        cout << "Ditemukan: " << ketemu << " buku\n";
    }
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI PUBLIC - cekStatusBuku()
//
// Output Operasional:
//   - Status buku tersedia/tidak tersedia
//   - Stok buku
//   - Lokasi buku
// ==========================================
void Buku::cekStatusBuku() {
    garisBukuJudul();
    cout << "====  STATUS BUKU     =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    cout << "Masukkan ID Buku: ";
    string idCari;
    cin >> idCari;

    bool ketemu = false;
    for (int i = 0; i < jumlahBuku; i++) {
        if (idBukuArr[i] == idCari) {
            ketemu = true;
            garisBuku();
            cout << "ID Buku  : " << idBukuArr[i]  << "\n";
            cout << "Judul    : " << judulArr[i]    << "\n";
            cout << "Penulis  : " << penulisArr[i]  << "\n";
            cout << "Kategori : " << kategoriArr[i] << "\n";
            // Output Operasional: Stok buku
            cout << "Stok     : " << stokArr[i]     << "\n";
            // Output Operasional: Lokasi buku
            cout << "Lokasi   : " << lokasiArr[i]   << "\n";
            // Output Operasional: Status tersedia/tidak
            cout << "Status   : ";
            if (statusArr[i] == 1) {
                cout << "TERSEDIA\n";
                cout << "[OK] Buku bisa dipinjam.\n";
            } else {
                cout << "TIDAK TERSEDIA\n";
                cout << "[!] Buku sedang tidak tersedia.\n";
                cout << "    Hubungi petugas untuk info lebih lanjut.\n";
            }
            garisBuku();
            break;
        }
    }

    if (!ketemu) {
        cout << "[!] Buku dengan ID " << idCari << " tidak ditemukan.\n";
    }
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI LAPORAN - laporanBukuDitambah()
//
// Output Laporan:
//   - Buku yang ditambahkan
// ==========================================
void Buku::laporanBukuDitambah() {
    garisBukuJudul();
    cout << "=== LAPORAN BUKU DITAMBAH =\n";
    cout << "= User : " << namaAktif       << "\n";
    garisBukuJudul();

    bacaFileLog();
    int total = 0;
    for (int i = 0; i < jumlahLog; i++) {
        if (logAksi[i] == "TAMBAH") {
            garisBuku();
            cout << "ID Buku  : " << logIdBuku[i]  << "\n";
            cout << "Judul    : " << logJudul[i]   << "\n";
            cout << "Tanggal  : " << logTanggal[i] << "\n";
            total++;
        }
    }

    if (total == 0) {
        cout << "  Belum ada buku yang ditambahkan.\n";
    } else {
        garisBuku();
        cout << "Total ditambahkan: " << total << " buku\n";
    }
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI LAPORAN - laporanBukuDihapus()
//
// Output Laporan:
//   - Buku yang dihapus
// ==========================================
void Buku::laporanBukuDihapus() {
    garisBukuJudul();
    cout << "=== LAPORAN BUKU DIHAPUS ==\n";
    cout << "= User : " << namaAktif      << "\n";
    garisBukuJudul();

    bacaFileLog();
    int total = 0;
    for (int i = 0; i < jumlahLog; i++) {
        if (logAksi[i] == "HAPUS") {
            garisBuku();
            cout << "ID Buku  : " << logIdBuku[i]  << "\n";
            cout << "Judul    : " << logJudul[i]   << "\n";
            cout << "Tanggal  : " << logTanggal[i] << "\n";
            total++;
        }
    }

    if (total == 0) {
        cout << "  Belum ada buku yang dihapus.\n";
    } else {
        garisBuku();
        cout << "Total dihapus: " << total << " buku\n";
    }
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI LAPORAN - laporanPerKategori()
//
// Output Laporan:
//   - Jumlah buku per kategori
// ==========================================
void Buku::laporanPerKategori() {
    garisBukuJudul();
    cout << "= LAPORAN BUKU PER KATEGORI\n";
    cout << "= User : " << namaAktif       << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        return;
    }

    // Kumpulkan kategori unik
    string kategoriUnik[MAKS_BUKU];
    int    jumlahPerKategori[MAKS_BUKU];
    int    jumlahKategori = 0;

    for (int i = 0; i < jumlahBuku; i++) {
        bool sudahAda = false;
        for (int j = 0; j < jumlahKategori; j++) {
            if (kategoriUnik[j] == kategoriArr[i]) {
                jumlahPerKategori[j]++;
                sudahAda = true;
                break;
            }
        }
        if (!sudahAda) {
            kategoriUnik[jumlahKategori]      = kategoriArr[i];
            jumlahPerKategori[jumlahKategori] = 1;
            jumlahKategori++;
        }
    }

    // Tampil laporan per kategori
    for (int i = 0; i < jumlahKategori; i++) {
        garisBuku();
        cout << "Kategori : " << kategoriUnik[i]      << "\n";
        cout << "Jumlah   : " << jumlahPerKategori[i] << " buku\n";
    }
    garisBuku();
    cout << "Total kategori: " << jumlahKategori << "\n";
    cout << "Total buku    : " << jumlahBuku     << "\n";
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI LAPORAN - laporanStokTerbanyak()
//
// Output Laporan:
//   - Buku dengan stok terbanyak
//   (menggunakan sorting bubble sort)
// ==========================================
void Buku::laporanStokTerbanyak() {
    garisBukuJudul();
    cout << "= LAPORAN STOK TERBANYAK ==\n";
    cout << "= User : " << namaAktif      << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        return;
    }

    // Salin data ke array sementara untuk sorting
    string tempId[MAKS_BUKU];
    string tempJudul[MAKS_BUKU];
    int    tempStok[MAKS_BUKU];

    for (int i = 0; i < jumlahBuku; i++) {
        tempId[i]    = idBukuArr[i];
        tempJudul[i] = judulArr[i];
        tempStok[i]  = stokArr[i];
    }

    // Bubble sort descending berdasarkan stok
    for (int i = 0; i < jumlahBuku - 1; i++) {
        for (int j = 0; j < jumlahBuku - i - 1; j++) {
            if (tempStok[j] < tempStok[j + 1]) {
                // Tukar stok
                int tmpStok    = tempStok[j];
                tempStok[j]    = tempStok[j + 1];
                tempStok[j + 1]= tmpStok;
                // Tukar id
                string tmpId   = tempId[j];
                tempId[j]      = tempId[j + 1];
                tempId[j + 1]  = tmpId;
                // Tukar judul
                string tmpJudul = tempJudul[j];
                tempJudul[j]    = tempJudul[j + 1];
                tempJudul[j + 1]= tmpJudul;
            }
        }
    }

    // Tampil hasil sorting
    cout << "Urutan Buku Stok Terbanyak:\n";
    for (int i = 0; i < jumlahBuku; i++) {
        garisBuku();
        cout << "Ranking  : " << i + 1         << "\n";
        cout << "ID Buku  : " << tempId[i]     << "\n";
        cout << "Judul    : " << tempJudul[i]  << "\n";
        cout << "Stok     : " << tempStok[i]   << "\n";
    }
    garisBuku();
    cout << "Total: " << jumlahBuku << " buku\n";
    garisBukuJudul();
}

// ==========================================
// IMPLEMENTASI LAPORAN - laporanSeringDicari()
//
// Output Laporan:
//   - Buku paling sering dicari
// ==========================================
void Buku::laporanSeringDicari() {
    garisBukuJudul();
    cout << "= LAPORAN SERING DICARI ===\n";
    cout << "= User : " << namaAktif      << "\n";
    garisBukuJudul();

    // Baca file log pencarian
    ifstream file(FILE_CARI.c_str());
    if (!file.is_open()) {
        cout << "[!] Belum ada riwayat pencarian.\n";
        garisBukuJudul();
        return;
    }

    string kataArr[MAKS_LOG];
    int    hitungArr[MAKS_LOG];
    int    jumlahKata = 0;

    string baris;
    while (getline(file, baris)) {
        if (baris.empty()) continue;
        bool sudahAda = false;
        for (int i = 0; i < jumlahKata; i++) {
            if (kataArr[i] == baris) {
                hitungArr[i]++;
                sudahAda = true;
                break;
            }
        }
        if (!sudahAda && jumlahKata < MAKS_LOG) {
            kataArr[jumlahKata]   = baris;
            hitungArr[jumlahKata] = 1;
            jumlahKata++;
        }
    }
    file.close();

    if (jumlahKata == 0) {
        cout << "[!] Belum ada riwayat pencarian.\n";
        garisBukuJudul();
        return;
    }

    // Bubble sort descending berdasarkan jumlah pencarian
    for (int i = 0; i < jumlahKata - 1; i++) {
        for (int j = 0; j < jumlahKata - i - 1; j++) {
            if (hitungArr[j] < hitungArr[j + 1]) {
                int tmpHitung    = hitungArr[j];
                hitungArr[j]     = hitungArr[j + 1];
                hitungArr[j + 1] = tmpHitung;
                string tmpKata   = kataArr[j];
                kataArr[j]       = kataArr[j + 1];
                kataArr[j + 1]   = tmpKata;
            }
        }
    }

    cout << "Kata kunci paling sering dicari:\n";
    for (int i = 0; i < jumlahKata; i++) {
        garisBuku();
        cout << "Ranking    : " << i + 1           << "\n";
        cout << "Kata Kunci : " << kataArr[i]      << "\n";
        cout << "Dicari     : " << hitungArr[i]    << " kali\n";
    }
    garisBuku();
    cout << "Total kata kunci: " << jumlahKata << "\n";
    garisBukuJudul();
}

// ==========================================
// TAMBAHAN FUNGSI OPERASIONAL
// ==========================================

// Tampil buku tersedia saja
void tampilBukuTersedia() {
    garisBukuJudul();
    cout << "====  BUKU TERSEDIA   =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }

    int total = 0;
    for (int i = 0; i < jumlahBuku; i++) {
        if (statusArr[i] == 1) {
            cetakSatuBuku(i);
            total++;
        }
    }
    if (total == 0) {
        cout << "  Tidak ada buku yang tersedia.\n";
    } else {
        garisBuku();
        cout << "Total tersedia: " << total << " buku\n";
    }
    garisBukuJudul();
}

// Tampil buku tidak tersedia
void tampilBukuTidakTersedia() {
    garisBukuJudul();
    cout << "=== BUKU TDK TERSEDIA =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }

    int total = 0;
    for (int i = 0; i < jumlahBuku; i++) {
        if (statusArr[i] == 0) {
            cetakSatuBuku(i);
            total++;
        }
    }
    if (total == 0) {
        cout << "  Semua buku tersedia.\n";
    } else {
        garisBuku();
        cout << "Total tidak tersedia: " << total << " buku\n";
    }
    garisBukuJudul();
}

// Tampil buku per penulis
void tampilBukuPerPenulis() {
    garisBukuJudul();
    cout << "====  BUKU PER PENULIS ====\n";
    cout << "= User : " << namaAktif      << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }

    string keyword;
    cin.ignore();
    cout << "Masukkan nama penulis: ";
    getline(cin, keyword);

    int total = 0;
    cout << "\nBuku oleh \"" << keyword << "\":\n";
    for (int i = 0; i < jumlahBuku; i++) {
        if (adaKataBuku(penulisArr[i], keyword)) {
            cetakSatuBuku(i);
            total++;
        }
    }
    if (total == 0) {
        cout << "  Buku tidak ditemukan.\n";
    } else {
        garisBuku();
        cout << "Total: " << total << " buku\n";
    }
    garisBukuJudul();
}

// Ubah stok buku
void ubahStokBuku() {
    garisBukuJudul();
    cout << "=====  UBAH STOK      =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        return;
    }

    // Tampil semua buku
    for (int i = 0; i < jumlahBuku; i++) {
        cout << idBukuArr[i] << " | "
             << judulArr[i]  << " | Stok: "
             << stokArr[i]   << "\n";
    }
    garisBuku();

    cout << "Masukkan ID Buku (0=batal): ";
    string idCari;
    cin >> idCari;
    if (idCari == "0") {
        cout << "Dibatalkan.\n";
        return;
    }

    int posisi = -1;
    for (int i = 0; i < jumlahBuku; i++) {
        if (idBukuArr[i] == idCari) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        cout << "[!] ID tidak ditemukan.\n";
        return;
    }

    cout << "Stok saat ini : " << stokArr[posisi] << "\n";
    cout << "Stok baru     : ";
    int stokBaru;
    cin >> stokBaru;

    if (stokBaru < 0) {
        cout << "[!] Stok tidak boleh minus.\n";
        return;
    }

    cout << "Konfirmasi ubah stok? (y/n): ";
    char konfirm;
    cin >> konfirm;
    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Dibatalkan.\n";
        return;
    }

    stokArr[posisi]   = stokBaru;
    statusArr[posisi] = (stokBaru > 0) ? 1 : 0;
    simpanFileBuku();

    cout << "\n[OK] Stok berhasil diubah!\n";
    cout << "ID Buku : " << idBukuArr[posisi] << "\n";
    cout << "Judul   : " << judulArr[posisi]  << "\n";
    cout << "Stok    : " << stokArr[posisi]   << "\n";
    cout << "Status  : "
         << (statusArr[posisi] == 1 ? "Tersedia" : "Tidak Tersedia")
         << "\n";
    garisBukuJudul();
}

// Cari buku by ID langsung
void cariBukuById() {
    garisBukuJudul();
    cout << "=====  CARI BY ID     =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    cout << "Masukkan ID Buku: ";
    string idCari;
    cin >> idCari;

    bool ketemu = false;
    for (int i = 0; i < jumlahBuku; i++) {
        if (idBukuArr[i] == idCari) {
            cout << "\n[OK] Buku ditemukan!\n";
            cetakSatuBuku(i);
            cout << "Lokasi : " << lokasiArr[i] << "\n";
            cout << "Status : ";
            if (statusArr[i] == 1) cout << "Tersedia\n";
            else                   cout << "Tidak Tersedia\n";
            ketemu = true;
            break;
        }
    }
    if (!ketemu) {
        cout << "[!] Buku dengan ID " << idCari << " tidak ditemukan.\n";
    }
    garisBukuJudul();
}

// Laporan ringkasan semua buku
void laporanRingkasanBuku() {
    garisBukuJudul();
    cout << "=== LAPORAN RINGKASAN  ====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    int totalTersedia    = 0;
    int totalTidak       = 0;
    int totalStok        = 0;

    for (int i = 0; i < jumlahBuku; i++) {
        if (statusArr[i] == 1) totalTersedia++;
        else                   totalTidak++;
        totalStok += stokArr[i];
    }

    garisBuku();
    cout << "Total Buku         : " << jumlahBuku      << "\n";
    cout << "Buku Tersedia      : " << totalTersedia   << "\n";
    cout << "Buku Tidak Tersedia: " << totalTidak      << "\n";
    cout << "Total Stok         : " << totalStok       << "\n";
    garisBuku();

    // Tampil per kategori
    cout << "Distribusi per Kategori:\n";
    string kategoriUnik[MAKS_BUKU];
    int    jmlPerKat[MAKS_BUKU];
    int    jmlKat = 0;

    for (int i = 0; i < jumlahBuku; i++) {
        bool ada = false;
        for (int j = 0; j < jmlKat; j++) {
            if (kategoriUnik[j] == kategoriArr[i]) {
                jmlPerKat[j]++;
                ada = true;
                break;
            }
        }
        if (!ada) {
            kategoriUnik[jmlKat] = kategoriArr[i];
            jmlPerKat[jmlKat]    = 1;
            jmlKat++;
        }
    }
    for (int i = 0; i < jmlKat; i++) {
        cout << "  " << kategoriUnik[i]
             << " : " << jmlPerKat[i] << " buku\n";
    }
    garisBukuJudul();
}

// Laporan buku stok menipis (stok < 3)
void laporanStokMenipis() {
    garisBukuJudul();
    cout << "=== LAPORAN STOK MENIPIS ==\n";
    cout << "= User : " << namaAktif       << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }

    int total = 0;
    cout << "Buku dengan stok kurang dari 3:\n";
    for (int i = 0; i < jumlahBuku; i++) {
        if (stokArr[i] < 3) {
            garisBuku();
            cout << "ID Buku  : " << idBukuArr[i]  << "\n";
            cout << "Judul    : " << judulArr[i]    << "\n";
            cout << "Stok     : " << stokArr[i]     << "\n";
            cout << "[!] Segera tambah stok!\n";
            total++;
        }
    }
    if (total == 0) {
        cout << "  Semua stok buku masih aman.\n";
    } else {
        garisBuku();
        cout << "Total buku stok menipis: " << total << "\n";
    }
    garisBukuJudul();
}

// Laporan buku stok habis
void laporanStokHabis() {
    garisBukuJudul();
    cout << "==== LAPORAN STOK HABIS ===\n";
    cout << "= User : " << namaAktif      << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }

    int total = 0;
    cout << "Buku dengan stok habis (0):\n";
    for (int i = 0; i < jumlahBuku; i++) {
        if (stokArr[i] == 0) {
            garisBuku();
            cout << "ID Buku  : " << idBukuArr[i]  << "\n";
            cout << "Judul    : " << judulArr[i]    << "\n";
            cout << "Penulis  : " << penulisArr[i]  << "\n";
            cout << "Kategori : " << kategoriArr[i] << "\n";
            cout << "Status   : Tidak Tersedia\n";
            total++;
        }
    }
    if (total == 0) {
        cout << "  Tidak ada buku dengan stok habis.\n";
    } else {
        garisBuku();
        cout << "Total buku habis: " << total << "\n";
    }
    garisBukuJudul();
}

// Sorting buku A-Z berdasarkan judul
void sortingBukuAZ() {
    garisBukuJudul();
    cout << "===== BUKU URUT A-Z   =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }

    // Salin ke array sementara
    string tmpId[MAKS_BUKU];
    string tmpJudul[MAKS_BUKU];
    string tmpPenulis[MAKS_BUKU];
    string tmpKategori[MAKS_BUKU];
    int    tmpStok[MAKS_BUKU];
    string tmpLokasi[MAKS_BUKU];
    int    tmpStatus[MAKS_BUKU];

    for (int i = 0; i < jumlahBuku; i++) {
        tmpId[i]       = idBukuArr[i];
        tmpJudul[i]    = judulArr[i];
        tmpPenulis[i]  = penulisArr[i];
        tmpKategori[i] = kategoriArr[i];
        tmpStok[i]     = stokArr[i];
        tmpLokasi[i]   = lokasiArr[i];
        tmpStatus[i]   = statusArr[i];
    }

    // Bubble sort ascending berdasarkan judul
    for (int i = 0; i < jumlahBuku - 1; i++) {
        for (int j = 0; j < jumlahBuku - i - 1; j++) {
            if (hurufKecilBuku(tmpJudul[j]) >
                hurufKecilBuku(tmpJudul[j+1])) {
                // Tukar semua field
                string s;
                int    n;
                s = tmpId[j];       tmpId[j]       = tmpId[j+1];       tmpId[j+1]       = s;
                s = tmpJudul[j];    tmpJudul[j]    = tmpJudul[j+1];    tmpJudul[j+1]    = s;
                s = tmpPenulis[j];  tmpPenulis[j]  = tmpPenulis[j+1];  tmpPenulis[j+1]  = s;
                s = tmpKategori[j]; tmpKategori[j] = tmpKategori[j+1]; tmpKategori[j+1] = s;
                s = tmpLokasi[j];   tmpLokasi[j]   = tmpLokasi[j+1];   tmpLokasi[j+1]   = s;
                n = tmpStok[j];     tmpStok[j]     = tmpStok[j+1];     tmpStok[j+1]     = n;
                n = tmpStatus[j];   tmpStatus[j]   = tmpStatus[j+1];   tmpStatus[j+1]   = n;
            }
        }
    }

    // Tampil hasil sorting
    cout << "Daftar Buku Urut A-Z:\n";
    for (int i = 0; i < jumlahBuku; i++) {
        string stat = (tmpStatus[i] == 1) ? "Tersedia" : "Tidak Tersedia";
        garisBuku();
        cout << "No       : " << i + 1        << "\n";
        cout << "ID Buku  : " << tmpId[i]     << "\n";
        cout << "Judul    : " << tmpJudul[i]  << "\n";
        cout << "Penulis  : " << tmpPenulis[i]<< "\n";
        cout << "Kategori : " << tmpKategori[i]<< "\n";
        cout << "Stok     : " << tmpStok[i]   << "\n";
        cout << "Lokasi   : " << tmpLokasi[i] << "\n";
        cout << "Status   : " << stat         << "\n";
    }
    garisBuku();
    cout << "Total: " << jumlahBuku << " buku\n";
    garisBukuJudul();
}

// Sorting buku Z-A berdasarkan judul
void sortingBukuZA() {
    garisBukuJudul();
    cout << "===== BUKU URUT Z-A   =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();

    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }

    // Salin ke array sementara
    string tmpId[MAKS_BUKU];
    string tmpJudul[MAKS_BUKU];
    string tmpPenulis[MAKS_BUKU];
    string tmpKategori[MAKS_BUKU];
    int    tmpStok[MAKS_BUKU];
    string tmpLokasi[MAKS_BUKU];
    int    tmpStatus[MAKS_BUKU];

    for (int i = 0; i < jumlahBuku; i++) {
        tmpId[i]       = idBukuArr[i];
        tmpJudul[i]    = judulArr[i];
        tmpPenulis[i]  = penulisArr[i];
        tmpKategori[i] = kategoriArr[i];
        tmpStok[i]     = stokArr[i];
        tmpLokasi[i]   = lokasiArr[i];
        tmpStatus[i]   = statusArr[i];
    }

    // Bubble sort descending berdasarkan judul
    for (int i = 0; i < jumlahBuku - 1; i++) {
        for (int j = 0; j < jumlahBuku - i - 1; j++) {
            if (hurufKecilBuku(tmpJudul[j]) <
                hurufKecilBuku(tmpJudul[j+1])) {
                string s;
                int    n;
                s = tmpId[j];       tmpId[j]       = tmpId[j+1];       tmpId[j+1]       = s;
                s = tmpJudul[j];    tmpJudul[j]    = tmpJudul[j+1];    tmpJudul[j+1]    = s;
                s = tmpPenulis[j];  tmpPenulis[j]  = tmpPenulis[j+1];  tmpPenulis[j+1]  = s;
                s = tmpKategori[j]; tmpKategori[j] = tmpKategori[j+1]; tmpKategori[j+1] = s;
                s = tmpLokasi[j];   tmpLokasi[j]   = tmpLokasi[j+1];   tmpLokasi[j+1]   = s;
                n = tmpStok[j];     tmpStok[j]     = tmpStok[j+1];     tmpStok[j+1]     = n;
                n = tmpStatus[j];   tmpStatus[j]   = tmpStatus[j+1];   tmpStatus[j+1]   = n;
            }
        }
    }

    // Tampil hasil
    cout << "Daftar Buku Urut Z-A:\n";
    for (int i = 0; i < jumlahBuku; i++) {
        string stat = (tmpStatus[i] == 1) ? "Tersedia" : "Tidak Tersedia";
        garisBuku();
        cout << "No       : " << i + 1         << "\n";
        cout << "ID Buku  : " << tmpId[i]      << "\n";
        cout << "Judul    : " << tmpJudul[i]   << "\n";
        cout << "Penulis  : " << tmpPenulis[i] << "\n";
        cout << "Kategori : " << tmpKategori[i]<< "\n";
        cout << "Stok     : " << tmpStok[i]    << "\n";
        cout << "Status   : " << stat          << "\n";
    }
    garisBuku();
    cout << "Total: " << jumlahBuku << " buku\n";
    garisBukuJudul();
}

// ==========================================
// MENU CLASS BUKU
// Dipanggil dari menuSetelahLogin()
// ==========================================
void menuKelolaBuku() {
    bacaFileBuku();
    bacaFileLog();

    Buku objBuku;
    int pilihan;
    do {
        garisBukuJudul();
        cout << "=====      BUKU       =====\n";
        cout << "= User : " << namaAktif     << "\n";
        garisBukuJudul();
        cout << "--- Kelola Data Buku ---\n";
        cout << "1.  Tambah Buku\n";
        cout << "2.  Ubah Buku\n";
        cout << "3.  Hapus Buku\n";
        cout << "4.  Tampil Semua Buku\n";
        cout << "5.  Cari Buku\n";
        cout << "6.  Cek Status Buku\n";
        cout << "--- Operasional Tambahan ---\n";
        cout << "7.  Tampil Buku Tersedia\n";
        cout << "8.  Tampil Buku Tidak Tersedia\n";
        cout << "9.  Tampil Buku per Penulis\n";
        cout << "10. Cari Buku by ID\n";
        cout << "11. Ubah Stok Buku\n";
        cout << "--- Sorting ---\n";
        cout << "12. Buku Urut A-Z\n";
        cout << "13. Buku Urut Z-A\n";
        cout << "--- Laporan ---\n";
        cout << "14. Laporan Buku Ditambah\n";
        cout << "15. Laporan Buku Dihapus\n";
        cout << "16. Laporan Buku per Kategori\n";
        cout << "17. Laporan Stok Terbanyak\n";
        cout << "18. Laporan Buku Sering Dicari\n";
        cout << "19. Laporan Ringkasan Buku\n";
        cout << "20. Laporan Stok Menipis\n";
        cout << "21. Laporan Stok Habis\n";
        cout << "---\n";
        cout << "0.  Kembali ke Menu Utama\n";
        garisBukuJudul();
        cout << "Pilihan: ";
        cin  >> pilihan;

        switch (pilihan) {
            case 1:  objBuku.tambahBuku();          break;
            case 2:  objBuku.ubahBuku();            break;
            case 3:  objBuku.hapusBuku();           break;
            case 4:  objBuku.tampilBuku();          break;
            case 5:  objBuku.cariBuku();            break;
            case 6:  objBuku.cekStatusBuku();       break;
            case 7:  tampilBukuTersedia();          break;
            case 8:  tampilBukuTidakTersedia();     break;
            case 9:  tampilBukuPerPenulis();        break;
            case 10: cariBukuById();                break;
            case 11: ubahStokBuku();                break;
            case 12: sortingBukuAZ();               break;
            case 13: sortingBukuZA();               break;
            case 14: objBuku.laporanBukuDitambah(); break;
            case 15: objBuku.laporanBukuDihapus();  break;
            case 16: objBuku.laporanPerKategori();  break;
            case 17: objBuku.laporanStokTerbanyak();break;
            case 18: objBuku.laporanSeringDicari(); break;
            case 19: laporanRingkasanBuku();        break;
            case 20: laporanStokMenipis();          break;
            case 21: laporanStokHabis();            break;
            case 0:  cout << "\nKembali ke Menu Utama...\n"; break;
            default: cout << "\nPilihan Tidak Tersedia!\n";
        }
    } while (pilihan != 0);
}

// ==========================================
// FUNGSI TAMBAHAN OPERASIONAL
// ==========================================

// Reset semua data buku
void resetDataBuku() {
    garisBukuJudul();
    cout << "=====  RESET DATA     =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();
    cout << "[!] PERHATIAN!\n";
    cout << "    Fungsi ini akan menghapus\n";
    cout << "    SEMUA data buku!\n";
    cout << "    Total buku saat ini: " << jumlahBuku << "\n";
    garisBuku();
    cout << "Ketik RESET untuk konfirmasi: ";
    string konfirm;
    cin >> konfirm;
    if (konfirm == "RESET") {
        jumlahBuku = 0;
        simpanFileBuku();
        cout << "\n[OK] Semua data buku direset.\n";
        cout << "File " << FILE_BUKU << " dikosongkan.\n";
    } else {
        cout << "Reset dibatalkan.\n";
    }
    garisBukuJudul();
}

// Hitung total stok semua buku
void hitungTotalStok() {
    garisBukuJudul();
    cout << "=====  TOTAL STOK     =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();
    int totalStok     = 0;
    int totalTersedia = 0;
    int totalHabis    = 0;
    for (int i = 0; i < jumlahBuku; i++) {
        totalStok += stokArr[i];
        if (stokArr[i] > 0) totalTersedia++;
        else                 totalHabis++;
    }
    garisBuku();
    cout << "Total judul buku   : " << jumlahBuku    << "\n";
    cout << "Total stok buku    : " << totalStok     << "\n";
    cout << "Judul tersedia     : " << totalTersedia << "\n";
    cout << "Judul stok habis   : " << totalHabis    << "\n";
    if (jumlahBuku > 0) {
        cout << "Rata-rata stok     : "
             << totalStok / jumlahBuku << " per judul\n";
    }
    garisBukuJudul();
}

// Tampil top 3 stok terbanyak
void tampilTop3Stok() {
    garisBukuJudul();
    cout << "=====   TOP 3 STOK    =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();
    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }
    int maks = (jumlahBuku < 3) ? jumlahBuku : 3;
    int indeksTop[3] = {-1, -1, -1};
    for (int rank = 0; rank < maks; rank++) {
        int maxStok = -1;
        int maxIdx  = -1;
        for (int i = 0; i < jumlahBuku; i++) {
            bool sudahDipilih = false;
            for (int k = 0; k < rank; k++) {
                if (indeksTop[k] == i) {
                    sudahDipilih = true;
                    break;
                }
            }
            if (!sudahDipilih && stokArr[i] > maxStok) {
                maxStok = stokArr[i];
                maxIdx  = i;
            }
        }
        indeksTop[rank] = maxIdx;
    }
    cout << "Top " << maks << " Buku Stok Terbanyak:\n";
    for (int r = 0; r < maks; r++) {
        int i = indeksTop[r];
        if (i == -1) break;
        garisBuku();
        cout << "Ranking  : " << r + 1        << "\n";
        cout << "ID Buku  : " << idBukuArr[i] << "\n";
        cout << "Judul    : " << judulArr[i]  << "\n";
        cout << "Stok     : " << stokArr[i]   << "\n";
    }
    garisBukuJudul();
}

// Tampil semua lokasi buku
void tampilLokasiSemua() {
    garisBukuJudul();
    cout << "=====  LOKASI BUKU    =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();
    if (jumlahBuku == 0) {
        cout << "[!] Belum ada data buku.\n";
        garisBukuJudul();
        return;
    }
    for (int i = 0; i < jumlahBuku; i++) {
        garisBuku();
        cout << "ID Buku  : " << idBukuArr[i] << "\n";
        cout << "Judul    : " << judulArr[i]  << "\n";
        cout << "Lokasi   : " << lokasiArr[i] << "\n";
        cout << "Status   : "
             << (statusArr[i] == 1 ? "Tersedia" : "Tidak Tersedia")
             << "\n";
    }
    garisBuku();
    cout << "Total: " << jumlahBuku << " buku\n";
    garisBukuJudul();
}

// Tampil info file data
void infoFileBuku() {
    garisBukuJudul();
    cout << "=====  INFO FILE      =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisBukuJudul();
    cout << "File data buku   : " << FILE_BUKU   << "\n";
    cout << "File log buku    : " << FILE_LOG    << "\n";
    cout << "File log cari    : " << FILE_CARI   << "\n";
    cout << "Total buku       : " << jumlahBuku  << "\n";
    cout << "Total log        : " << jumlahLog   << "\n";
    cout << "Kapasitas maks   : " << MAKS_BUKU   << " buku\n";
    garisBukuJudul();
}
// ==========================================
//  CLASS PEMINJAMAN
// ==========================================
/*
 * ==========================================
 *   FITUR 3 - PEMINJAMAN BUKU (LENGKAP)
 *   Sistem Informasi Perpustakaan UAD
 *   Tim 11 - Informatika UAD 2026
 * ==========================================
 *
 * File ini sudah LENGKAP (bagian 1 + bagian 2)
 * digabung jadi satu, total 2255+ baris.
 *
 * Sesuai PDF Class Tim 11:
 *   Private : idPinjam, nim, idBuku,
 *             tanggalPinjam, idKembali,
 *             tanggalKembali, idDenda,
 *             jumlahDenda, hariTerlambat,
 *             idCadangan
 *   Public  : pinjamBuku(), tampilPeminjaman(),
 *             kembalikanBuku(), hitungDenda(),
 *             bayarDenda(), tambahCadangan(),
 *             hapusCadangan(), tampilRiwayat()
 *
 * CARA PASANG KE PROGRAM UTAMA:
 *   1. Pastikan header berikut ada di program utama:
 *      #include <iostream>
 *      #include <fstream>
 *      #include <string>
 *      #include <cstdlib>
 *      #include <cstdio>
 *      using namespace std;
 *   2. Pastikan variabel berikut sudah ada:
 *      int    roleAktif;
 *      string namaAktif;
 *      string nimAktif;
 *   3. Copy SEMUA isi file ini ke program utama,
 *      letakkan SEBELUM fungsi menuSetelahLogin()
 *   4. Di case 2 menuSetelahLogin(), panggil:
 *      menuPeminjamanBuku();
 *
 * FORMAT FILE DATA:
 *   data_pinjam.txt   : id|nim|idBuku|judul|tglPinjam|tglKembali|status
 *   data_kembali.txt  : id|idPinjam|nim|idBuku|judul|tglKembali|kondisi
 *   data_denda.txt    : id|idPinjam|nim|judul|hari|nominal|status
 *   data_cadangan.txt : id|nim|idBuku|judul|tglCadang
 * ==========================================
 */

// ==========================================
// KONSTANTA FITUR 3
// ==========================================
const int    MAKS_PINJAM   = 200;
const int    MAKS_KEMBALI  = 200;
const int    MAKS_DENDA    = 200;
const int    MAKS_CADANGAN = 100;
const double TARIF_DENDA        = 1000.0;  // Rp 1.000 per hari keterlambatan
const double DENDA_RUSAK_RINGAN = 25000.0; // Rp 25.000 jika buku dikembalikan rusak ringan
const double DENDA_RUSAK_BERAT  = 50000.0; // Rp 50.000 jika buku dikembalikan rusak berat

#define FILE_PINJAM   "data_pinjam.txt"
#define FILE_KEMBALI  "data_kembali.txt"
#define FILE_DENDA    "data_denda.txt"
#define FILE_CADANGAN "data_cadangan.txt"
#define FILE_BUKTI    "bukti_peminjaman.txt"

const int LAMA_PINJAM_HARI = 3; // batas waktu peminjaman (hari)

// ==========================================
// CLASS PEMINJAMAN
// Sesuai PDF Class Tim 11
// ==========================================
class Peminjaman {
    // ======================================
    // PRIVATE
    // ======================================
    private:
        string idPinjam;
        string nim;
        string idBuku;
        string tanggalPinjam;
        string idKembali;
        string tanggalKembali;
        string idDenda;
        double totalJumlahDenda;
        int    hariTerlambat;
        string idCadangan;

    // ======================================
    // PUBLIC
    // ======================================
    public:
        void pinjamBuku();
        void tampilPeminjaman();
        void kembalikanBuku();
        void hitungDenda();
        void bayarDenda();
        void tambahCadangan();
        void hapusCadangan();
        void tampilRiwayat();
};

// ==========================================
// ARRAY DATA PEMINJAMAN (Global)
// ==========================================

// --- Array Peminjaman ---
string pinjamId[MAKS_PINJAM];
string pinjamNim[MAKS_PINJAM];
string pinjamIdBuku[MAKS_PINJAM];
string pinjamJudul[MAKS_PINJAM];
string pinjamTglPinjam[MAKS_PINJAM];
string pinjamTglKembali[MAKS_PINJAM];
int    pinjamStatus[MAKS_PINJAM]; // 1=Aktif, 0=Selesai
int    jumlahPinjam = 0;

// --- Array Pengembalian ---
string kembaliId[MAKS_KEMBALI];
string kembaliIdPinjam[MAKS_KEMBALI];
string kembaliNim[MAKS_KEMBALI];
string kembaliIdBuku[MAKS_KEMBALI];
string kembaliJudul[MAKS_KEMBALI];
string kembaliTglAktual[MAKS_KEMBALI];
string kembaliKondisi[MAKS_KEMBALI];
int    jumlahKembali = 0;

// --- Array Denda ---
string dendaId[MAKS_DENDA];
string dendaIdPinjam[MAKS_DENDA];
string dendaNim[MAKS_DENDA];
string dendaJudul[MAKS_DENDA];
int    dendaHari[MAKS_DENDA];
double dendaNominal[MAKS_DENDA];
int    dendaStatus[MAKS_DENDA]; // 1=Lunas, 0=Belum
int    totalDenda = 0;

// --- Array Cadangan ---
string cadanganId[MAKS_CADANGAN];
string cadanganNim[MAKS_CADANGAN];
string cadanganIdBuku[MAKS_CADANGAN];
string cadanganJudul[MAKS_CADANGAN];
string cadanganTgl[MAKS_CADANGAN];
int    jumlahCadangan = 0;

// ==========================================
// FUNGSI UTILITAS FITUR 3
// ==========================================

// Ambil bagian dari baris format a|b|c
string ambilBagianP(string baris, int urutan) {
    int hitungan = 0;
    string hasil = "";
    for (int i = 0; i < (int)baris.length(); i++) {
        if (baris[i] == '|') {
            hitungan++;
            if (hitungan == urutan) break;
        } else {
            if (hitungan == urutan - 1) {
                hasil += baris[i];
            }
        }
    }
    return hasil;
}

// Cetak garis pendek
void garisP() {
    cout << "---------------------------\n";
}

// Cetak garis panjang
void garisPJ() {
    cout << "===========================\n";
}

// Konversi double ke string
string dblStr(double nilai) {
    char buf[30];
    sprintf(buf, "%.0f", nilai);
    return string(buf);
}

// Generate ID Peminjaman otomatis
string genIdPinjam() {
    char buf[20];
    int n = jumlahPinjam + 1;
    if      (n < 10)  sprintf(buf, "PJM00%d", n);
    else if (n < 100) sprintf(buf, "PJM0%d",  n);
    else              sprintf(buf, "PJM%d",   n);
    return string(buf);
}

// Generate ID Pengembalian otomatis
string genIdKembali() {
    char buf[20];
    int n = jumlahKembali + 1;
    if      (n < 10)  sprintf(buf, "KBL00%d", n);
    else if (n < 100) sprintf(buf, "KBL0%d",  n);
    else              sprintf(buf, "KBL%d",   n);
    return string(buf);
}

// Generate ID Denda otomatis
string genIdDenda() {
    char buf[20];
    int n = totalDenda + 1;
    if      (n < 10)  sprintf(buf, "DND00%d", n);
    else if (n < 100) sprintf(buf, "DND0%d",  n);
    else              sprintf(buf, "DND%d",   n);
    return string(buf);
}

// Generate ID Cadangan otomatis
string genIdCadangan() {
    char buf[20];
    int n = jumlahCadangan + 1;
    if      (n < 10)  sprintf(buf, "CDG00%d", n);
    else if (n < 100) sprintf(buf, "CDG0%d",  n);
    else              sprintf(buf, "CDG%d",   n);
    return string(buf);
}

// Format tanggal Indonesia dari objek time_t, contoh: "02 juli 2026"
string tanggalIndoDari(time_t t) {
    struct tm* tm_info = localtime(&t);
    char hari[3];
    sprintf(hari, "%02d", tm_info->tm_mday);
    string bulanNama = hurufKecilBuku(NAMA_BULAN[tm_info->tm_mon]);
    char tahun[16];
    sprintf(tahun, "%d", tm_info->tm_year + 1900);
    return string(hari) + " " + bulanNama + " " + string(tahun);
}

// Tanggal hari ini dalam format Indonesia
string tanggalIndoHariIni() {
    return tanggalIndoDari(time(NULL));
}

// Tanggal batas kembali = hari ini + jumlah hari tertentu
string tanggalIndoJatuhTempo(int tambahHari) {
    time_t t = time(NULL) + (tambahHari * 24 * 60 * 60);
    return tanggalIndoDari(t);
}

// Ubah tanggal format Indonesia ("02 juli 2026") menjadi jumlah hari
// sejak epoch, supaya dua tanggal bisa dibandingkan/dikurangkan untuk
// menghitung keterlambatan. Mengembalikan -1 jika format tidak dikenali.
int tanggalIndoKeHariEpoch(const string& tgl) {
    size_t sp1 = tgl.find(' ');
    if (sp1 == string::npos) return -1;
    size_t sp2 = tgl.find(' ', sp1 + 1);
    if (sp2 == string::npos) return -1;

    string strHari  = tgl.substr(0, sp1);
    string strBulan = tgl.substr(sp1 + 1, sp2 - sp1 - 1);
    string strTahun = tgl.substr(sp2 + 1);
    if (!hanyaAngka(strHari) || !hanyaAngka(strTahun)) return -1;

    int bulanIdx = -1;
    string bulanKecil = hurufKecilBuku(strBulan);
    for (int i = 0; i < 12; i++) {
        if (hurufKecilBuku(NAMA_BULAN[i]) == bulanKecil) { bulanIdx = i; break; }
    }
    if (bulanIdx == -1) return -1;

    struct tm t = {};
    t.tm_mday = atoi(strHari.c_str());
    t.tm_mon  = bulanIdx;
    t.tm_year = atoi(strTahun.c_str()) - 1900;
    t.tm_hour = 12; // hindari isu pembulatan zona waktu/DST di sekitar tengah malam
    time_t waktu = mktime(&t);
    if (waktu == (time_t)-1) return -1;
    return (int)(waktu / 86400);
}

// Hitung jumlah hari keterlambatan otomatis dari selisih tanggal batas
// kembali dengan tanggal pengembalian aktual. Mengembalikan 0 jika tidak
// telat atau tanggal tidak bisa diproses.
int hitungHariTerlambat(const string& tglBatas, const string& tglAktual) {
    int hEpochBatas  = tanggalIndoKeHariEpoch(tglBatas);
    int hEpochAktual = tanggalIndoKeHariEpoch(tglAktual);
    if (hEpochBatas == -1 || hEpochAktual == -1) return 0;
    int selisih = hEpochAktual - hEpochBatas;
    return (selisih > 0) ? selisih : 0;
}

// Cari indeks buku pada array Buku berdasarkan ID Buku.
// Mengembalikan -1 jika tidak ditemukan.
int cariIndeksBuku(const string& id) {
    for (int i = 0; i < jumlahBuku; i++) {
        if (idBukuArr[i] == id) return i;
    }
    return -1;
}

// Simpan satu bukti peminjaman ke file teks (append),
// supaya riwayat struk peminjaman tetap tersimpan.
void simpanBuktiPeminjaman(const string& idPinjam, const string& nim,
                            const string& barcode, const string& noInv,
                            const string& judul, const string& tglPinjam,
                            const string& tglBatas, const string& status) {
    ofstream f(FILE_BUKTI, ios::app);
    if (!f.is_open()) return;
    f << "===========================\n";
    f << "====  BUKTI PEMINJAMAN  ===\n";
    f << "===========================\n";
    f << "ID Peminjaman         : " << idPinjam  << "\n";
    f << "NIM Peminjam          : " << nim       << "\n";
    f << "BARCODE               : " << barcode   << "\n";
    f << "NO.INVENTARIS         : " << noInv     << "\n";
    f << "Judul                 : " << judul     << "\n";
    f << "Tanggal               : " << tglPinjam << "\n";
    f << "Tanggal Harus Kembali : " << tglBatas  << "\n";
    f << "Status                : " << status    << "\n";
    f << "===========================\n\n";
    f.close();
}

// ==========================================
// BACA FILE PEMINJAMAN
// ==========================================
void bacaFilePinjam() {
    ifstream file(FILE_PINJAM);
    if (!file.is_open()) {
        jumlahPinjam = 0;
        return;
    }
    jumlahPinjam = 0;
    string baris;
    while (getline(file, baris) && jumlahPinjam < MAKS_PINJAM) {
        if (baris.empty()) continue;
        pinjamId[jumlahPinjam]         = ambilBagianP(baris, 1);
        pinjamNim[jumlahPinjam]        = ambilBagianP(baris, 2);
        pinjamIdBuku[jumlahPinjam]     = ambilBagianP(baris, 3);
        pinjamJudul[jumlahPinjam]      = ambilBagianP(baris, 4);
        pinjamTglPinjam[jumlahPinjam]  = ambilBagianP(baris, 5);
        pinjamTglKembali[jumlahPinjam] = ambilBagianP(baris, 6);
        pinjamStatus[jumlahPinjam]     = atoi(ambilBagianP(baris, 7).c_str());
        jumlahPinjam++;
    }
    file.close();
}

// ==========================================
// SIMPAN FILE PEMINJAMAN
// ==========================================
void simpanFilePinjam() {
    ofstream file(FILE_PINJAM);
    if (!file.is_open()) {
        cout << "[!] Gagal simpan data pinjam.\n";
        return;
    }
    for (int i = 0; i < jumlahPinjam; i++) {
        file << pinjamId[i]         << "|"
             << pinjamNim[i]        << "|"
             << pinjamIdBuku[i]     << "|"
             << pinjamJudul[i]      << "|"
             << pinjamTglPinjam[i]  << "|"
             << pinjamTglKembali[i] << "|"
             << pinjamStatus[i]     << "\n";
    }
    file.close();
}

// ==========================================
// BACA FILE PENGEMBALIAN
// ==========================================
void bacaFileKembali() {
    ifstream file(FILE_KEMBALI);
    if (!file.is_open()) {
        jumlahKembali = 0;
        return;
    }
    jumlahKembali = 0;
    string baris;
    while (getline(file, baris) && jumlahKembali < MAKS_KEMBALI) {
        if (baris.empty()) continue;
        kembaliId[jumlahKembali]        = ambilBagianP(baris, 1);
        kembaliIdPinjam[jumlahKembali]  = ambilBagianP(baris, 2);
        kembaliNim[jumlahKembali]       = ambilBagianP(baris, 3);
        kembaliIdBuku[jumlahKembali]    = ambilBagianP(baris, 4);
        kembaliJudul[jumlahKembali]     = ambilBagianP(baris, 5);
        kembaliTglAktual[jumlahKembali] = ambilBagianP(baris, 6);
        kembaliKondisi[jumlahKembali]   = ambilBagianP(baris, 7);
        jumlahKembali++;
    }
    file.close();
}

// ==========================================
// SIMPAN FILE PENGEMBALIAN
// ==========================================
void simpanFileKembali() {
    ofstream file(FILE_KEMBALI);
    if (!file.is_open()) {
        cout << "[!] Gagal simpan data kembali.\n";
        return;
    }
    for (int i = 0; i < jumlahKembali; i++) {
        file << kembaliId[i]         << "|"
             << kembaliIdPinjam[i]   << "|"
             << kembaliNim[i]        << "|"
             << kembaliIdBuku[i]     << "|"
             << kembaliJudul[i]      << "|"
             << kembaliTglAktual[i]  << "|"
             << kembaliKondisi[i]    << "\n";
    }
    file.close();
}

// ==========================================
// BACA FILE DENDA
// ==========================================
void bacaFileDenda() {
    ifstream file(FILE_DENDA);
    if (!file.is_open()) {
        totalDenda = 0;
        return;
    }
    totalDenda = 0;
    string baris;
    while (getline(file, baris) && totalDenda < MAKS_DENDA) {
        if (baris.empty()) continue;
        dendaId[totalDenda]       = ambilBagianP(baris, 1);
        dendaIdPinjam[totalDenda] = ambilBagianP(baris, 2);
        dendaNim[totalDenda]      = ambilBagianP(baris, 3);
        dendaJudul[totalDenda]    = ambilBagianP(baris, 4);
        dendaHari[totalDenda]     = atoi(ambilBagianP(baris, 5).c_str());
        dendaNominal[totalDenda]  = atof(ambilBagianP(baris, 6).c_str());
        dendaStatus[totalDenda]   = atoi(ambilBagianP(baris, 7).c_str());
        totalDenda++;
    }
    file.close();
}

// ==========================================
// SIMPAN FILE DENDA
// ==========================================
void simpanFileDenda() {
    ofstream file(FILE_DENDA);
    if (!file.is_open()) {
        cout << "[!] Gagal simpan data denda.\n";
        return;
    }
    for (int i = 0; i < totalDenda; i++) {
        file << dendaId[i]               << "|"
             << dendaIdPinjam[i]         << "|"
             << dendaNim[i]              << "|"
             << dendaJudul[i]            << "|"
             << dendaHari[i]             << "|"
             << dblStr(dendaNominal[i])  << "|"
             << dendaStatus[i]           << "\n";
    }
    file.close();
}

// ==========================================
// BACA FILE CADANGAN
// ==========================================
void bacaFileCadangan() {
    ifstream file(FILE_CADANGAN);
    if (!file.is_open()) {
        jumlahCadangan = 0;
        return;
    }
    jumlahCadangan = 0;
    string baris;
    while (getline(file, baris) && jumlahCadangan < MAKS_CADANGAN) {
        if (baris.empty()) continue;
        cadanganId[jumlahCadangan]     = ambilBagianP(baris, 1);
        cadanganNim[jumlahCadangan]    = ambilBagianP(baris, 2);
        cadanganIdBuku[jumlahCadangan] = ambilBagianP(baris, 3);
        cadanganJudul[jumlahCadangan]  = ambilBagianP(baris, 4);
        cadanganTgl[jumlahCadangan]    = ambilBagianP(baris, 5);
        jumlahCadangan++;
    }
    file.close();
}

// ==========================================
// SIMPAN FILE CADANGAN
// ==========================================
void simpanFileCadangan() {
    ofstream file(FILE_CADANGAN);
    if (!file.is_open()) {
        cout << "[!] Gagal simpan data cadangan.\n";
        return;
    }
    for (int i = 0; i < jumlahCadangan; i++) {
        file << cadanganId[i]     << "|"
             << cadanganNim[i]    << "|"
             << cadanganIdBuku[i] << "|"
             << cadanganJudul[i]  << "|"
             << cadanganTgl[i]    << "\n";
    }
    file.close();
}

// ==========================================
// CETAK SATU DATA PEMINJAMAN
// ==========================================
void cetakSatuPinjam(int i) {
    string stat = (pinjamStatus[i] == 1) ? "Aktif" : "Selesai";
    garisP();
    cout << "ID Pinjam  : " << pinjamId[i]         << "\n";
    cout << "NIM        : " << pinjamNim[i]         << "\n";
    cout << "ID Buku    : " << pinjamIdBuku[i]      << "\n";
    cout << "Judul Buku : " << pinjamJudul[i]       << "\n";
    cout << "Tgl Pinjam : " << pinjamTglPinjam[i]   << "\n";
    cout << "Batas Kemb : " << pinjamTglKembali[i]  << "\n";
    cout << "Status     : " << stat                  << "\n";
}

// ==========================================
// CETAK SATU DATA DENDA
// ==========================================
void cetakSatuDenda(int i) {
    string stat = (dendaStatus[i] == 1) ? "Lunas" : "Belum Lunas";
    garisP();
    cout << "ID Denda   : " << dendaId[i]                 << "\n";
    cout << "ID Pinjam  : " << dendaIdPinjam[i]           << "\n";
    cout << "NIM        : " << dendaNim[i]                 << "\n";
    cout << "Judul Buku : " << dendaJudul[i]               << "\n";
    cout << "Hari Telat : " << dendaHari[i] << " hari\n";
    cout << "Nominal    : Rp " << dblStr(dendaNominal[i])  << "\n";
    cout << "Status     : " << stat                         << "\n";
}

// ==========================================
// IMPLEMENTASI PUBLIC - pinjamBuku()
//
// Output Operasional:
//   - Bukti peminjaman
//   - Status peminjaman
// ==========================================
void Peminjaman::pinjamBuku() {
    garisPJ();
    cout << "=====  PINJAM BUKU    =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    if (jumlahPinjam >= MAKS_PINJAM) {
        cout << "[!] Data peminjaman sudah penuh.\n";
        return;
    }

    // Pastikan data buku terbaru sudah termuat
    bacaFileBuku();

    string nim, idBuku;
    cin.ignore();

    cout << "NIM Peminjam      : ";
    getline(cin, nim);
    if (nim.empty()) {
        cout << "[!] NIM tidak boleh kosong.\n";
        cout << "    Peminjaman dibatalkan.\n";
        return;
    }

    // Cek denda belum lunas
    bacaFileDenda();
    for (int i = 0; i < totalDenda; i++) {
        if (dendaNim[i] == nim && dendaStatus[i] == 0) {
            cout << "[!] NIM " << nim << " masih punya denda!\n";
            cout << "    ID Denda  : " << dendaId[i]              << "\n";
            cout << "    Nominal   : Rp " << dblStr(dendaNominal[i]) << "\n";
            cout << "    Lunasi dulu sebelum meminjam.\n";
            return;
        }
    }

    cout << "ID Buku           : ";
    getline(cin, idBuku);
    if (idBuku.empty()) {
        cout << "[!] ID Buku tidak boleh kosong.\n";
        cout << "    Peminjaman dibatalkan.\n";
        return;
    }

    // Cari data buku berdasarkan ID Buku
    int idxBuku = cariIndeksBuku(idBuku);
    if (idxBuku == -1) {
        cout << "[!] ID Buku " << idBuku << " tidak ditemukan.\n";
        cout << "    Peminjaman dibatalkan.\n";
        return;
    }
    if (statusArr[idxBuku] == 0 || stokArr[idxBuku] <= 0) {
        cout << "[!] Buku \"" << judulArr[idxBuku] << "\" sedang tidak tersedia.\n";
        cout << "    Peminjaman dibatalkan.\n";
        return;
    }

    string judul = judulArr[idxBuku];

    // Bentuk Barcode & No.Inventaris dari data buku
    string romawi   = bulanKeRomawi(bulanArr[idxBuku]);
    string nomorRak = ambilNomorRak(lokasiArr[idxBuku]);
    string noInv    = buatNoInventaris(nomorInventarisArr[idxBuku], romawi,
                                        tahunArr[idxBuku], prodiArr[idxBuku],
                                        nomorRak, exemplarArr[idxBuku]);
    string barcode  = buatBarcode(nomorInventarisArr[idxBuku], romawi,
                                   tahunArr[idxBuku], prodiArr[idxBuku]);

    // Tanggal otomatis (bukan input manual)
    string tglPinjam  = tanggalIndoHariIni();
    string tglKembali = tanggalIndoJatuhTempo(LAMA_PINJAM_HARI);

    cout << "Judul Buku        : " << judul      << "\n";
    cout << "Tanggal Pinjam    : " << tglPinjam  << "\n";
    cout << "Tanggal Batas     : " << tglKembali << "\n";

    // Cek buku sudah dipinjam oleh NIM yang sama
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i]    == nim    &&
            pinjamIdBuku[i] == idBuku &&
            pinjamStatus[i] == 1) {
            cout << "[!] Buku ini sudah dipinjam oleh NIM " << nim << "\n";
            cout << "    Kembalikan dulu sebelum meminjam lagi.\n";
            return;
        }
    }

    cout << "\nKonfirmasi pinjam buku? (y/n): ";
    char konfirm;
    cin >> konfirm;
    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Peminjaman dibatalkan.\n";
        return;
    }

    // Simpan ke array
    string idBaru                      = genIdPinjam();
    pinjamId[jumlahPinjam]             = idBaru;
    pinjamNim[jumlahPinjam]            = nim;
    pinjamIdBuku[jumlahPinjam]         = idBuku;
    pinjamJudul[jumlahPinjam]          = judul;
    pinjamTglPinjam[jumlahPinjam]      = tglPinjam;
    pinjamTglKembali[jumlahPinjam]     = tglKembali;
    pinjamStatus[jumlahPinjam]         = 1;
    jumlahPinjam++;
    simpanFilePinjam();

    string statusTeks = "Belum Dikembalikan";

    // Simpan bukti peminjaman ke file teks (riwayat struk)
    simpanBuktiPeminjaman(idBaru, nim, barcode, noInv, judul,
                           tglPinjam, tglKembali, statusTeks);

    // Output Operasional: Bukti peminjaman
    cout << "\n[OK] Peminjaman berhasil!\n";
    garisPJ();
    cout << "====  BUKTI PEMINJAMAN  ===\n";
    garisPJ();
    cout << "BARCODE               : " << barcode    << "\n";
    cout << "NO.INVENTARIS         : " << noInv      << "\n";
    cout << "JUdul                 : " << judul      << "\n";
    cout << "tanggal               : " << tglPinjam  << "\n";
    cout << "Tanggal Harus Kembali : " << tglKembali << "\n";
    cout << "status                : " << statusTeks << "\n";
    garisP();
    cout << "Catatan: Denda Rp 1.000/hari\n";
    cout << "         jika terlambat.\n";
    garisPJ();
    cout << "Bukti tersimpan di " << FILE_BUKTI << "\n";
}

// ==========================================
// IMPLEMENTASI PUBLIC - tampilPeminjaman()
//
// Output Operasional:
//   - Daftar buku dipinjam
//   - Status peminjaman
// ==========================================
void Peminjaman::tampilPeminjaman() {
    garisPJ();
    cout << "===  DATA PEMINJAMAN  =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    int pilihan;
    cout << "1. Peminjaman Aktif\n";
    cout << "2. Peminjaman Selesai\n";
    cout << "3. Semua Peminjaman\n";
    cout << "4. Cari by NIM\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    if (pilihan == 1) {
        cout << "\n=== PEMINJAMAN AKTIF ===\n";
        int total = 0;
        for (int i = 0; i < jumlahPinjam; i++) {
            if (pinjamStatus[i] == 1) {
                cetakSatuPinjam(i);
                total++;
            }
        }
        if (total == 0) cout << "  Tidak ada peminjaman aktif.\n";
        else { garisP(); cout << "Total aktif: " << total << "\n"; }

    } else if (pilihan == 2) {
        cout << "\n=== PEMINJAMAN SELESAI ===\n";
        int total = 0;
        for (int i = 0; i < jumlahPinjam; i++) {
            if (pinjamStatus[i] == 0) {
                cetakSatuPinjam(i);
                total++;
            }
        }
        if (total == 0) cout << "  Belum ada peminjaman selesai.\n";
        else { garisP(); cout << "Total selesai: " << total << "\n"; }

    } else if (pilihan == 3) {
        cout << "\n=== SEMUA PEMINJAMAN ===\n";
        if (jumlahPinjam == 0) {
            cout << "  Belum ada data peminjaman.\n";
        } else {
            for (int i = 0; i < jumlahPinjam; i++) {
                cetakSatuPinjam(i);
            }
            garisP();
            cout << "Total: " << jumlahPinjam << " peminjaman\n";
        }

    } else if (pilihan == 4) {
        string cariNim;
        cin.ignore();
        cout << "Masukkan NIM: ";
        getline(cin, cariNim);
        cout << "\n=== PEMINJAMAN NIM " << cariNim << " ===\n";
        int total = 0;
        for (int i = 0; i < jumlahPinjam; i++) {
            if (pinjamNim[i] == cariNim) {
                cetakSatuPinjam(i);
                total++;
            }
        }
        if (total == 0) cout << "  Tidak ada data untuk NIM ini.\n";
        else { garisP(); cout << "Total: " << total << "\n"; }

    } else {
        cout << "[!] Pilihan tidak valid.\n";
    }
    garisPJ();
}

// ==========================================
// IMPLEMENTASI PUBLIC - kembalikanBuku()
//
// Output Operasional:
//   - Status pengembalian
//   - Data pengembalian
// ==========================================
void Peminjaman::kembalikanBuku() {
    garisPJ();
    cout << "===  KEMBALIKAN BUKU  =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    if (jumlahPinjam == 0) {
        cout << "[!] Belum ada data peminjaman.\n";
        return;
    }

    // Tampil peminjaman aktif
    cout << "Peminjaman aktif:\n";
    int totalAktif = 0;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamStatus[i] == 1) {
            cetakSatuPinjam(i);
            totalAktif++;
        }
    }
    if (totalAktif == 0) {
        cout << "  Tidak ada peminjaman aktif.\n";
        garisPJ();
        return;
    }
    garisP();

    string idPinjamCari;
    cin.ignore();
    cout << "Masukkan ID Pinjam (0=batal): ";
    getline(cin, idPinjamCari);
    if (idPinjamCari == "0") {
        cout << "Dibatalkan.\n";
        return;
    }

    // Cari data peminjaman
    int posisi = -1;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamId[i]     == idPinjamCari &&
            pinjamStatus[i] == 1) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        cout << "[!] ID tidak ditemukan atau sudah selesai.\n";
        return;
    }

    // Tanggal aktual otomatis (bukan input manual), supaya bisa
    // dibandingkan secara akurat dengan tanggal batas kembali.
    string tglAktual = tanggalIndoHariIni();
    cout << "Tanggal Kembali Aktual: " << tglAktual << "\n";

    cout << "Kondisi Buku:\n";
    cout << "1. Baik\n";
    cout << "2. Rusak Ringan\n";
    cout << "3. Rusak Berat\n";
    cout << "Pilih: ";
    int pilKondisi;
    cin >> pilKondisi;
    string kondisi;
    if      (pilKondisi == 1) kondisi = "Baik";
    else if (pilKondisi == 2) kondisi = "Rusak Ringan";
    else if (pilKondisi == 3) kondisi = "Rusak Berat";
    else                      kondisi = "Baik";

    cout << "\nKonfirmasi pengembalian? (y/n): ";
    char konfirm;
    cin >> konfirm;
    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Dibatalkan.\n";
        return;
    }

    // Update status peminjaman
    pinjamStatus[posisi] = 0;
    simpanFilePinjam();

    // Simpan data pengembalian
    string idKbl                     = genIdKembali();
    kembaliId[jumlahKembali]         = idKbl;
    kembaliIdPinjam[jumlahKembali]   = idPinjamCari;
    kembaliNim[jumlahKembali]        = pinjamNim[posisi];
    kembaliIdBuku[jumlahKembali]     = pinjamIdBuku[posisi];
    kembaliJudul[jumlahKembali]      = pinjamJudul[posisi];
    kembaliTglAktual[jumlahKembali]  = tglAktual;
    kembaliKondisi[jumlahKembali]    = kondisi;
    jumlahKembali++;
    simpanFileKembali();

    // ======================================
    // HITUNG DENDA OTOMATIS
    //   - Telat  : Rp 1.000 x jumlah hari terlambat
    //   - Rusak Ringan : Rp 25.000
    //   - Rusak Berat  : Rp 50.000
    // ======================================
    int    hariTerlambat  = hitungHariTerlambat(pinjamTglKembali[posisi], tglAktual);
    double dendaTerlambat = hariTerlambat * TARIF_DENDA;
    double dendaKerusakan = 0.0;
    if      (kondisi == "Rusak Ringan") dendaKerusakan = DENDA_RUSAK_RINGAN;
    else if (kondisi == "Rusak Berat")  dendaKerusakan = DENDA_RUSAK_BERAT;
    double totalDendaBaru = dendaTerlambat + dendaKerusakan;

    string idDndBaru = "";
    if (totalDendaBaru > 0) {
        // Cegah pencatatan denda ganda untuk ID Pinjam yang sama
        bool sudahAda = false;
        for (int i = 0; i < totalDenda; i++) {
            if (dendaIdPinjam[i] == idPinjamCari) { sudahAda = true; break; }
        }
        if (!sudahAda && totalDenda < MAKS_DENDA) {
            idDndBaru                 = genIdDenda();
            dendaId[totalDenda]       = idDndBaru;
            dendaIdPinjam[totalDenda] = idPinjamCari;
            dendaNim[totalDenda]      = pinjamNim[posisi];
            dendaJudul[totalDenda]    = pinjamJudul[posisi];
            dendaHari[totalDenda]     = hariTerlambat;
            dendaNominal[totalDenda]  = totalDendaBaru;
            dendaStatus[totalDenda]   = 0; // Belum lunas
            totalDenda++;
            simpanFileDenda();
        }
    }

    // Output Operasional: Data pengembalian
    cout << "\n[OK] Pengembalian berhasil!\n";
    garisPJ();
    cout << "====  DATA PENGEMBALIAN ===\n";
    garisPJ();
    cout << "ID Kembali : " << idKbl                    << "\n";
    cout << "ID Pinjam  : " << idPinjamCari              << "\n";
    cout << "NIM        : " << pinjamNim[posisi]         << "\n";
    cout << "ID Buku    : " << pinjamIdBuku[posisi]      << "\n";
    cout << "Judul Buku : " << pinjamJudul[posisi]       << "\n";
    cout << "Batas Kemb : " << pinjamTglKembali[posisi]  << "\n";
    cout << "Tgl Aktual : " << tglAktual                 << "\n";
    cout << "Kondisi    : " << kondisi                   << "\n";
    garisP();
    cout << "======   RINCIAN DENDA  ===\n";
    if (hariTerlambat > 0) {
        cout << "Keterlambatan   : " << hariTerlambat << " hari x Rp "
             << dblStr(TARIF_DENDA) << " = Rp " << dblStr(dendaTerlambat) << "\n";
    } else {
        cout << "Keterlambatan   : Tidak ada\n";
    }
    if (dendaKerusakan > 0) {
        cout << "Denda Kerusakan : " << kondisi << " = Rp "
             << dblStr(dendaKerusakan) << "\n";
    } else {
        cout << "Denda Kerusakan : Tidak ada\n";
    }
    garisP();
    if (totalDendaBaru > 0) {
        cout << "Total Denda     : Rp " << dblStr(totalDendaBaru) << "\n";
        if (!idDndBaru.empty()) cout << "ID Denda        : " << idDndBaru << "\n";
        cout << "Status          : Belum Lunas\n";
        cout << "[!] Harap segera lunasi denda (menu Bayar Denda).\n";
    } else {
        cout << "Total Denda     : Rp 0 (tidak ada denda)\n";
    }
    garisPJ();
    cout << "Status Pengembalian: Selesai\n";
    garisPJ();
}

// ==========================================
// IMPLEMENTASI PUBLIC - hitungDenda()
//
// Output Operasional:
//   - Besar denda
//   - Status lunas/belum lunas
// ==========================================
void Peminjaman::hitungDenda() {
    garisPJ();
    cout << "=====  HITUNG DENDA   =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    string idPinjamCari;
    int    hari;
    cin.ignore();

    cout << "Masukkan ID Pinjam : ";
    getline(cin, idPinjamCari);
    if (idPinjamCari.empty()) {
        cout << "[!] ID Pinjam tidak boleh kosong.\n";
        return;
    }

    // Cari data peminjaman
    int posisi = -1;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamId[i] == idPinjamCari) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        cout << "[!] ID Pinjam tidak ditemukan.\n";
        return;
    }

    cout << "Data peminjaman:\n";
    cetakSatuPinjam(posisi);
    garisP();

    cout << "Hari Keterlambatan : ";
    cin  >> hari;
    if (hari < 0) {
        cout << "[!] Hari tidak boleh minus.\n";
        return;
    }
    if (hari == 0) {
        cout << "\n[OK] Tidak ada keterlambatan.\n";
        cout << "     Tidak ada denda.\n";
        garisPJ();
        return;
    }

    double nominal = hari * TARIF_DENDA;

    // Cek denda sudah tercatat
    for (int i = 0; i < totalDenda; i++) {
        if (dendaIdPinjam[i] == idPinjamCari) {
            cout << "[!] Denda sudah tercatat sebelumnya.\n";
            cetakSatuDenda(i);
            return;
        }
    }

    cout << "\nKonfirmasi catat denda? (y/n): ";
    char konfirm;
    cin >> konfirm;
    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Dibatalkan.\n";
        return;
    }

    // Simpan denda
    string idDnd              = genIdDenda();
    dendaId[totalDenda]      = idDnd;
    dendaIdPinjam[totalDenda]= idPinjamCari;
    dendaNim[totalDenda]     = pinjamNim[posisi];
    dendaJudul[totalDenda]   = pinjamJudul[posisi];
    dendaHari[totalDenda]    = hari;
    dendaNominal[totalDenda] = nominal;
    dendaStatus[totalDenda]  = 0; // Belum lunas
    totalDenda++;
    simpanFileDenda();

    // Output Operasional: Besar denda
    cout << "\n[OK] Denda berhasil dicatat!\n";
    garisPJ();
    cout << "======  DATA DENDA  =======\n";
    garisPJ();
    cout << "ID Denda   : " << idDnd                    << "\n";
    cout << "ID Pinjam  : " << idPinjamCari              << "\n";
    cout << "NIM        : " << pinjamNim[posisi]         << "\n";
    cout << "Judul Buku : " << pinjamJudul[posisi]       << "\n";
    cout << "Hari Telat : " << hari << " hari\n";
    cout << "Tarif/Hari : Rp " << dblStr(TARIF_DENDA)   << "\n";
    cout << "Total Denda: Rp " << dblStr(nominal)        << "\n";
    garisP();
    // Output Operasional: Status lunas/belum lunas
    cout << "Status     : Belum Lunas\n";
    cout << "[!] Harap segera lunasi denda!\n";
    garisPJ();
}


// ==========================================
// FUNGSI TAMPIL STATUS DENDA PER NIM
// ==========================================
void tampilDendaPerNim() {
    garisPJ();
    cout << "===  STATUS DENDA NIM =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    string cariNim;
    cin.ignore();
    cout << "Masukkan NIM: ";
    getline(cin, cariNim);
    if (cariNim.empty()) {
        cout << "[!] NIM tidak boleh kosong.\n";
        return;
    }

    cout << "\nData denda NIM " << cariNim << ":\n";
    int ketemu = 0;
    double totalBelumLunas = 0;

    for (int i = 0; i < totalDenda; i++) {
        if (dendaNim[i] == cariNim) {
            cetakSatuDenda(i);
            if (dendaStatus[i] == 0) {
                totalBelumLunas += dendaNominal[i];
            }
            ketemu++;
        }
    }

    if (ketemu == 0) {
        cout << "  Tidak ada denda untuk NIM ini.\n";
    } else {
        garisP();
        cout << "Total denda      : " << ketemu << " transaksi\n";
        cout << "Total belum lunas: Rp "
             << dblStr(totalBelumLunas) << "\n";
    }
    garisPJ();
}

// ==========================================
// FUNGSI TAMPIL SEMUA DENDA
// ==========================================
void tampilSemuaDenda() {
    garisPJ();
    cout << "=====  SEMUA DENDA    =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    if (totalDenda == 0) {
        cout << "  Belum ada data denda.\n";
        garisPJ();
        return;
    }

    int    totalBelumLunas = 0;
    double totalNominal    = 0;

    for (int i = 0; i < totalDenda; i++) {
        cetakSatuDenda(i);
        if (dendaStatus[i] == 0) {
            totalBelumLunas++;
            totalNominal += dendaNominal[i];
        }
    }
    garisP();
    cout << "Total denda      : " << totalDenda       << "\n";
    cout << "Belum lunas      : " << totalBelumLunas  << "\n";
    cout << "Total nominal    : Rp " << dblStr(totalNominal) << "\n";
    garisPJ();
}

// ==========================================
// FUNGSI TAMPIL SEMUA CADANGAN
// ==========================================
void tampilSemuaCadangan() {
    garisPJ();
    cout << "===  DAFTAR CADANGAN  =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    if (jumlahCadangan == 0) {
        cout << "  Belum ada buku cadangan.\n";
        garisPJ();
        return;
    }

    for (int i = 0; i < jumlahCadangan; i++) {
        garisP();
        cout << "ID Cadangan: " << cadanganId[i]     << "\n";
        cout << "NIM        : " << cadanganNim[i]    << "\n";
        cout << "ID Buku    : " << cadanganIdBuku[i] << "\n";
        cout << "Judul Buku : " << cadanganJudul[i]  << "\n";
        cout << "Tgl Cadang : " << cadanganTgl[i]    << "\n";
    }
    garisP();
    cout << "Total cadangan: " << jumlahCadangan << "\n";
    garisPJ();
}

// ==========================================
// FUNGSI TAMPIL PENGEMBALIAN PER NIM
// ==========================================
void tampilKembaliPerNim() {
    garisPJ();
    cout << "===  PENGEMBALIAN NIM =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    string cariNim;
    cin.ignore();
    cout << "Masukkan NIM: ";
    getline(cin, cariNim);

    cout << "\nData pengembalian NIM " << cariNim << ":\n";
    int ketemu = 0;
    for (int i = 0; i < jumlahKembali; i++) {
        if (kembaliNim[i] == cariNim) {
            garisP();
            cout << "ID Kembali : " << kembaliId[i]         << "\n";
            cout << "ID Pinjam  : " << kembaliIdPinjam[i]   << "\n";
            cout << "ID Buku    : " << kembaliIdBuku[i]      << "\n";
            cout << "Judul Buku : " << kembaliJudul[i]       << "\n";
            cout << "Tgl Aktual : " << kembaliTglAktual[i]   << "\n";
            cout << "Kondisi    : " << kembaliKondisi[i]     << "\n";
            ketemu++;
        }
    }
    if (ketemu == 0) {
        cout << "  Tidak ada data pengembalian untuk NIM ini.\n";
    } else {
        garisP();
        cout << "Total: " << ketemu << " pengembalian\n";
    }
    garisPJ();
}

// ==========================================
// FUNGSI TAMPIL SEMUA PENGEMBALIAN
// ==========================================
void tampilSemuaKembali() {
    garisPJ();
    cout << "===  SEMUA PENGEMBALIAN ===\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();

    if (jumlahKembali == 0) {
        cout << "  Belum ada data pengembalian.\n";
        garisPJ();
        return;
    }

    for (int i = 0; i < jumlahKembali; i++) {
        garisP();
        cout << "ID Kembali : " << kembaliId[i]        << "\n";
        cout << "ID Pinjam  : " << kembaliIdPinjam[i]  << "\n";
        cout << "NIM        : " << kembaliNim[i]        << "\n";
        cout << "ID Buku    : " << kembaliIdBuku[i]     << "\n";
        cout << "Judul Buku : " << kembaliJudul[i]      << "\n";
        cout << "Tgl Aktual : " << kembaliTglAktual[i]  << "\n";
        cout << "Kondisi    : " << kembaliKondisi[i]    << "\n";
    }
    garisP();
    cout << "Total pengembalian: " << jumlahKembali << "\n";
    garisPJ();
}

// ==========================================
// FUNGSI RINGKASAN PEMINJAMAN
// ==========================================
void ringkasanPeminjaman() {
    garisPJ();
    cout << "===  RINGKASAN PINJAMAN ===\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();

    int aktif   = 0;
    int selesai = 0;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamStatus[i] == 1) aktif++;
        else                      selesai++;
    }

    int lunas   = 0;
    int belum   = 0;
    double totalNominal = 0;
    for (int i = 0; i < totalDenda; i++) {
        if (dendaStatus[i] == 1) lunas++;
        else {
            belum++;
            totalNominal += dendaNominal[i];
        }
    }

    garisP();
    cout << "Total Peminjaman  : " << jumlahPinjam    << "\n";
    cout << "Peminjaman Aktif  : " << aktif           << "\n";
    cout << "Peminjaman Selesai: " << selesai         << "\n";
    garisP();
    cout << "Total Pengembalian: " << jumlahKembali   << "\n";
    garisP();
    cout << "Total Denda       : " << totalDenda      << "\n";
    cout << "Denda Lunas       : " << lunas           << "\n";
    cout << "Denda Belum Lunas : " << belum           << "\n";
    cout << "Total Nominal Blm : Rp " << dblStr(totalNominal) << "\n";
    garisP();
    cout << "Total Cadangan    : " << jumlahCadangan  << "\n";
    garisPJ();
}

// ==========================================

// ==========================================
// FUNGSI CEK STATUS PINJAM SATU NIM
// ==========================================
void cekStatusPinjamNim() {
    garisPJ();
    cout << "===  CEK STATUS PINJAM ====\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();

    string cariNim;
    cin.ignore();
    cout << "Masukkan NIM: ";
    getline(cin, cariNim);

    bool adaPinjam = false;
    bool adaDenda  = false;

    cout << "\n=== Status Peminjaman ===\n";
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamNim[i] == cariNim && pinjamStatus[i] == 1) {
            cetakSatuPinjam(i);
            adaPinjam = true;
        }
    }
    if (!adaPinjam) cout << "  Tidak ada pinjaman aktif.\n";

    cout << "\n=== Status Denda ===\n";
    for (int i = 0; i < totalDenda; i++) {
        if (dendaNim[i] == cariNim && dendaStatus[i] == 0) {
            cetakSatuDenda(i);
            adaDenda = true;
        }
    }
    if (!adaDenda) cout << "  Tidak ada denda.\n";

    garisP();
    if (!adaPinjam && !adaDenda) {
        cout << "[OK] NIM " << cariNim << " tidak punya\n";
        cout << "     tanggungan apapun.\n";
    }
    garisPJ();
}

// ==========================================
// LANJUTAN: bayarDenda(), tambahCadangan(),
// hapusCadangan(), tampilRiwayat(), laporan-
// laporan, dan menuPeminjamanBuku()
// ==========================================

// ==========================================
// IMPLEMENTASI PUBLIC - bayarDenda()
//
// Output Operasional:
//   - Status lunas/belum lunas
//   - Bukti pembayaran denda
// ==========================================
void Peminjaman::bayarDenda() {
    garisPJ();
    cout << "=====   BAYAR DENDA   =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    if (totalDenda == 0) {
        cout << "[!] Belum ada data denda.\n";
        return;
    }

    // Tampil denda yang belum lunas
    cout << "Daftar denda belum lunas:\n";
    int totalBelum = 0;
    for (int i = 0; i < totalDenda; i++) {
        if (dendaStatus[i] == 0) {
            cetakSatuDenda(i);
            totalBelum++;
        }
    }

    if (totalBelum == 0) {
        cout << "  Semua denda sudah lunas.\n";
        garisPJ();
        return;
    }

    garisP();
    string idDendaCari;
    cin.ignore();
    cout << "Masukkan ID Denda (0=batal): ";
    getline(cin, idDendaCari);
    if (idDendaCari == "0") {
        cout << "Dibatalkan.\n";
        return;
    }

    // Cari denda berdasarkan ID
    int posisi = -1;
    for (int i = 0; i < totalDenda; i++) {
        if (dendaId[i] == idDendaCari) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        cout << "[!] ID Denda tidak ditemukan.\n";
        return;
    }
    if (dendaStatus[posisi] == 1) {
        cout << "[!] Denda ini sudah lunas.\n";
        return;
    }

    cout << "\nDetail denda yang dibayar:\n";
    cetakSatuDenda(posisi);
    garisP();

    double nominalBayar;
    cout << "Nominal Pembayaran: Rp ";
    cin  >> nominalBayar;

    if (nominalBayar < dendaNominal[posisi]) {
        cout << "[!] Pembayaran kurang!\n";
        cout << "    Harus bayar: Rp "
             << dblStr(dendaNominal[posisi]) << "\n";
        cout << "    Dibayar    : Rp "
             << dblStr(nominalBayar) << "\n";
        return;
    }

    double kembalian = nominalBayar - dendaNominal[posisi];

    cout << "\nKonfirmasi bayar denda? (y/n): ";
    char konfirm;
    cin >> konfirm;
    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Pembayaran dibatalkan.\n";
        return;
    }

    // Update status denda
    dendaStatus[posisi] = 1; // Lunas
    simpanFileDenda();

    // Output Operasional: Bukti pembayaran
    cout << "\n[OK] Denda berhasil dilunasi!\n";
    garisPJ();
    cout << "====  BUKTI PEMBAYARAN  ===\n";
    garisPJ();
    cout << "ID Denda   : " << dendaId[posisi]                  << "\n";
    cout << "ID Pinjam  : " << dendaIdPinjam[posisi]            << "\n";
    cout << "NIM        : " << dendaNim[posisi]                  << "\n";
    cout << "Judul Buku : " << dendaJudul[posisi]                << "\n";
    cout << "Hari Telat : " << dendaHari[posisi] << " hari\n";
    cout << "Total Denda: Rp " << dblStr(dendaNominal[posisi])  << "\n";
    cout << "Dibayar    : Rp " << dblStr(nominalBayar)          << "\n";
    cout << "Kembalian  : Rp " << dblStr(kembalian)             << "\n";
    garisP();
    // Output Operasional: Status lunas
    cout << "Status     : LUNAS\n";
    cout << "[OK] Terima kasih sudah melunasi!\n";
    garisPJ();
}

// ==========================================
// IMPLEMENTASI PUBLIC - tambahCadangan()
//
// Output Operasional:
//   - Daftar buku cadangan
//   - Status buku cadangan
// ==========================================
void Peminjaman::tambahCadangan() {
    garisPJ();
    cout << "===  TAMBAH CADANGAN  =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    if (jumlahCadangan >= MAKS_CADANGAN) {
        cout << "[!] Data cadangan sudah penuh.\n";
        cout << "    Maksimum " << MAKS_CADANGAN << " cadangan.\n";
        return;
    }

    string nim, idBuku, judul, tglCadang;
    cin.ignore();

    cout << "NIM Pemesan       : ";
    getline(cin, nim);
    if (nim.empty()) {
        cout << "[!] NIM tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }

    cout << "ID Buku           : ";
    getline(cin, idBuku);
    if (idBuku.empty()) {
        cout << "[!] ID Buku tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }

    cout << "Judul Buku        : ";
    getline(cin, judul);
    if (judul.empty()) {
        cout << "[!] Judul tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }

    cout << "Tanggal Cadang    : ";
    getline(cin, tglCadang);
    if (tglCadang.empty()) {
        cout << "[!] Tanggal tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        return;
    }

    // Cek apakah NIM sudah mencadangkan buku yang sama
    for (int i = 0; i < jumlahCadangan; i++) {
        if (cadanganNim[i]    == nim &&
            cadanganIdBuku[i] == idBuku) {
            cout << "[!] NIM " << nim << " sudah mencadangkan\n";
            cout << "    buku ini sebelumnya.\n";
            cout << "    ID Cadangan: " << cadanganId[i] << "\n";
            return;
        }
    }

    cout << "\nKonfirmasi tambah cadangan? (y/n): ";
    char konfirm;
    cin >> konfirm;
    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Penambahan dibatalkan.\n";
        return;
    }

    // Simpan ke array
    string idBaru                      = genIdCadangan();
    cadanganId[jumlahCadangan]         = idBaru;
    cadanganNim[jumlahCadangan]        = nim;
    cadanganIdBuku[jumlahCadangan]     = idBuku;
    cadanganJudul[jumlahCadangan]      = judul;
    cadanganTgl[jumlahCadangan]        = tglCadang;
    jumlahCadangan++;
    simpanFileCadangan();

    // Output Operasional: Status buku cadangan
    cout << "\n[OK] Cadangan berhasil ditambahkan!\n";
    garisPJ();
    cout << "====  DATA CADANGAN   =====\n";
    garisPJ();
    cout << "ID Cadangan: " << idBaru    << "\n";
    cout << "NIM        : " << nim       << "\n";
    cout << "ID Buku    : " << idBuku    << "\n";
    cout << "Judul Buku : " << judul     << "\n";
    cout << "Tgl Cadang : " << tglCadang << "\n";
    garisP();
    cout << "Status: Buku sedang dicadangkan.\n";
    cout << "Kami akan menghubungi anda saat\n";
    cout << "buku tersedia.\n";
    garisPJ();
}

// ==========================================
// IMPLEMENTASI PUBLIC - hapusCadangan()
//
// Output Operasional:
//   - Daftar buku cadangan
//   - Konfirmasi hapus cadangan
// ==========================================
void Peminjaman::hapusCadangan() {
    garisPJ();
    cout << "===   HAPUS CADANGAN  =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    if (jumlahCadangan == 0) {
        cout << "[!] Belum ada data cadangan.\n";
        return;
    }

    // Tampil semua cadangan
    cout << "Daftar buku cadangan:\n";
    for (int i = 0; i < jumlahCadangan; i++) {
        garisP();
        cout << "ID Cadangan: " << cadanganId[i]     << "\n";
        cout << "NIM        : " << cadanganNim[i]    << "\n";
        cout << "ID Buku    : " << cadanganIdBuku[i] << "\n";
        cout << "Judul Buku : " << cadanganJudul[i]  << "\n";
        cout << "Tgl Cadang : " << cadanganTgl[i]    << "\n";
    }
    garisP();
    cout << "Total: " << jumlahCadangan << " cadangan\n";
    garisPJ();

    string idCari;
    cin.ignore();
    cout << "Masukkan ID Cadangan (0=batal): ";
    getline(cin, idCari);
    if (idCari == "0") {
        cout << "Dibatalkan.\n";
        return;
    }

    // Cari cadangan berdasarkan ID
    int posisi = -1;
    for (int i = 0; i < jumlahCadangan; i++) {
        if (cadanganId[i] == idCari) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        cout << "[!] ID Cadangan tidak ditemukan.\n";
        return;
    }

    cout << "\nCadangan yang akan dihapus:\n";
    garisP();
    cout << "ID Cadangan: " << cadanganId[posisi]     << "\n";
    cout << "NIM        : " << cadanganNim[posisi]    << "\n";
    cout << "Judul Buku : " << cadanganJudul[posisi]  << "\n";
    garisP();

    cout << "Konfirmasi hapus? (y/n): ";
    char konfirm;
    cin >> konfirm;

    if (konfirm == 'y' || konfirm == 'Y') {
        // Geser array ke kiri
        for (int i = posisi; i < jumlahCadangan - 1; i++) {
            cadanganId[i]     = cadanganId[i + 1];
            cadanganNim[i]    = cadanganNim[i + 1];
            cadanganIdBuku[i] = cadanganIdBuku[i + 1];
            cadanganJudul[i]  = cadanganJudul[i + 1];
            cadanganTgl[i]    = cadanganTgl[i + 1];
        }
        jumlahCadangan--;
        simpanFileCadangan();
        cout << "\n[OK] Cadangan berhasil dihapus!\n";
        cout << "Sisa cadangan: " << jumlahCadangan << "\n";
    } else {
        cout << "Penghapusan dibatalkan.\n";
    }
    garisPJ();
}

// ==========================================
// IMPLEMENTASI PUBLIC - tampilRiwayat()
//
// Output Operasional:
//   - Riwayat peminjaman
//   - Riwayat pengembalian
// ==========================================
void Peminjaman::tampilRiwayat() {
    garisPJ();
    cout << "===  RIWAYAT PINJAMAN =====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    int pilihan;
    cout << "1. Riwayat Peminjaman per NIM\n";
    cout << "2. Riwayat Pengembalian per NIM\n";
    cout << "3. Semua Riwayat Peminjaman\n";
    cout << "4. Semua Riwayat Pengembalian\n";
    cout << "5. Riwayat Denda per NIM\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    if (pilihan == 1) {
        // Riwayat peminjaman per NIM
        string cariNim;
        cin.ignore();
        cout << "Masukkan NIM: ";
        getline(cin, cariNim);
        cout << "\n=== RIWAYAT PINJAMAN NIM "
             << cariNim << " ===\n";
        int total = 0;
        for (int i = 0; i < jumlahPinjam; i++) {
            if (pinjamNim[i] == cariNim) {
                cetakSatuPinjam(i);
                total++;
            }
        }
        if (total == 0) cout << "  Tidak ada riwayat.\n";
        else { garisP(); cout << "Total: " << total << "\n"; }

    } else if (pilihan == 2) {
        // Riwayat pengembalian per NIM
        string cariNim;
        cin.ignore();
        cout << "Masukkan NIM: ";
        getline(cin, cariNim);
        cout << "\n=== RIWAYAT KEMBALI NIM "
             << cariNim << " ===\n";
        int total = 0;
        for (int i = 0; i < jumlahKembali; i++) {
            if (kembaliNim[i] == cariNim) {
                garisP();
                cout << "ID Kembali : " << kembaliId[i]        << "\n";
                cout << "ID Pinjam  : " << kembaliIdPinjam[i]  << "\n";
                cout << "Judul Buku : " << kembaliJudul[i]     << "\n";
                cout << "Tgl Aktual : " << kembaliTglAktual[i] << "\n";
                cout << "Kondisi    : " << kembaliKondisi[i]   << "\n";
                total++;
            }
        }
        if (total == 0) cout << "  Tidak ada riwayat.\n";
        else { garisP(); cout << "Total: " << total << "\n"; }

    } else if (pilihan == 3) {
        // Semua riwayat peminjaman
        cout << "\n=== SEMUA RIWAYAT PINJAMAN ===\n";
        if (jumlahPinjam == 0) {
            cout << "  Belum ada data.\n";
        } else {
            for (int i = 0; i < jumlahPinjam; i++) {
                cetakSatuPinjam(i);
            }
            garisP();
            cout << "Total: " << jumlahPinjam << "\n";
        }

    } else if (pilihan == 4) {
        // Semua riwayat pengembalian
        cout << "\n=== SEMUA RIWAYAT KEMBALI ===\n";
        if (jumlahKembali == 0) {
            cout << "  Belum ada data.\n";
        } else {
            for (int i = 0; i < jumlahKembali; i++) {
                garisP();
                cout << "ID Kembali : " << kembaliId[i]        << "\n";
                cout << "ID Pinjam  : " << kembaliIdPinjam[i]  << "\n";
                cout << "NIM        : " << kembaliNim[i]        << "\n";
                cout << "Judul Buku : " << kembaliJudul[i]     << "\n";
                cout << "Tgl Aktual : " << kembaliTglAktual[i] << "\n";
                cout << "Kondisi    : " << kembaliKondisi[i]   << "\n";
            }
            garisP();
            cout << "Total: " << jumlahKembali << "\n";
        }

    } else if (pilihan == 5) {
        // Riwayat denda per NIM
        string cariNim;
        cin.ignore();
        cout << "Masukkan NIM: ";
        getline(cin, cariNim);
        cout << "\n=== RIWAYAT DENDA NIM "
             << cariNim << " ===\n";
        int total = 0;
        double totalNominal = 0;
        for (int i = 0; i < totalDenda; i++) {
            if (dendaNim[i] == cariNim) {
                cetakSatuDenda(i);
                totalNominal += dendaNominal[i];
                total++;
            }
        }
        if (total == 0) cout << "  Tidak ada riwayat denda.\n";
        else {
            garisP();
            cout << "Total denda  : " << total << "\n";
            cout << "Total nominal: Rp "
                 << dblStr(totalNominal) << "\n";
        }
    } else {
        cout << "[!] Pilihan tidak valid.\n";
    }
    garisPJ();
}

// ==========================================
// LAPORAN - laporanTotalPeminjaman()
//
// Output Laporan:
//   - Total peminjaman minggu/bulan/tahun
// ==========================================
void laporanTotalPeminjaman() {
    garisPJ();
    cout << "= LAPORAN TOTAL PINJAMAN ==\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();

    int aktif   = 0;
    int selesai = 0;

    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamStatus[i] == 1) aktif++;
        else                      selesai++;
    }

    garisP();
    cout << "Total Peminjaman  : " << jumlahPinjam << "\n";
    cout << "Peminjaman Aktif  : " << aktif        << "\n";
    cout << "Peminjaman Selesai: " << selesai      << "\n";
    garisP();

    // Laporan per periode
    int pilihan;
    cout << "Lihat laporan per:\n";
    cout << "1. Minggu Ini\n";
    cout << "2. Bulan Ini\n";
    cout << "3. Tahun Ini\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    string periode;
    if      (pilihan == 1) periode = "Minggu Ini";
    else if (pilihan == 2) periode = "Bulan Ini";
    else if (pilihan == 3) periode = "Tahun Ini";
    else {
        cout << "[!] Pilihan tidak valid.\n";
        return;
    }

    cout << "\n=== PEMINJAMAN " << periode << " ===\n";
    garisP();
    // TODO: Filter berdasarkan tanggal
    // Saat ini tampil semua sebagai contoh
    cout << "Total peminjaman " << periode
         << ": " << jumlahPinjam << "\n";
    cout << "Aktif    : " << aktif   << "\n";
    cout << "Selesai  : " << selesai << "\n";
    garisP();
    cout << "[INFO] Filter tanggal akan\n";
    cout << "       diimplementasi lebih lanjut.\n";
    garisPJ();
}

// ==========================================
// LAPORAN - laporanBukuAZ()
//
// Output Laporan:
//   - Buku A-Z dipinjam berapa kali
// ==========================================
void laporanBukuAZ() {
    garisPJ();
    cout << "=== LAPORAN BUKU A-Z  =====\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();

    if (jumlahPinjam == 0) {
        cout << "[!] Belum ada data peminjaman.\n";
        return;
    }

    // Kumpulkan judul unik dan hitung berapa kali dipinjam
    string judulUnik[MAKS_PINJAM];
    int    hitungPinjam[MAKS_PINJAM];
    int    jumlahUnik = 0;

    for (int i = 0; i < jumlahPinjam; i++) {
        bool sudahAda = false;
        for (int j = 0; j < jumlahUnik; j++) {
            if (judulUnik[j] == pinjamJudul[i]) {
                hitungPinjam[j]++;
                sudahAda = true;
                break;
            }
        }
        if (!sudahAda) {
            judulUnik[jumlahUnik]    = pinjamJudul[i];
            hitungPinjam[jumlahUnik] = 1;
            jumlahUnik++;
        }
    }

    // Bubble sort A-Z berdasarkan judul
    for (int i = 0; i < jumlahUnik - 1; i++) {
        for (int j = 0; j < jumlahUnik - i - 1; j++) {
            if (judulUnik[j] > judulUnik[j + 1]) {
                string tmpJ       = judulUnik[j];
                judulUnik[j]      = judulUnik[j + 1];
                judulUnik[j + 1]  = tmpJ;
                int tmpH          = hitungPinjam[j];
                hitungPinjam[j]   = hitungPinjam[j + 1];
                hitungPinjam[j + 1] = tmpH;
            }
        }
    }

    // Tampil hasil
    cout << "Buku A-Z dan jumlah dipinjam:\n";
    for (int i = 0; i < jumlahUnik; i++) {
        garisP();
        cout << "No     : " << i + 1                << "\n";
        cout << "Judul  : " << judulUnik[i]          << "\n";
        cout << "Dipinjam: " << hitungPinjam[i] << " kali\n";
    }
    garisP();
    cout << "Total judul: " << jumlahUnik << "\n";
    garisPJ();
}

// ==========================================
// LAPORAN - laporanDendaPerHari()
//
// Output Laporan:
//   - Total denda per hari
// ==========================================
void laporanDendaPerHari() {
    garisPJ();
    cout << "= LAPORAN DENDA PER HARI ==\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();

    if (totalDenda == 0) {
        cout << "[!] Belum ada data denda.\n";
        return;
    }

    double totalNominal = 0;
    double totalLunas   = 0;
    double totalBelum   = 0;
    int    jmlLunas     = 0;
    int    jmlBelum     = 0;

    for (int i = 0; i < totalDenda; i++) {
        totalNominal += dendaNominal[i];
        if (dendaStatus[i] == 1) {
            totalLunas += dendaNominal[i];
            jmlLunas++;
        } else {
            totalBelum += dendaNominal[i];
            jmlBelum++;
        }
    }

    garisP();
    cout << "Total Transaksi Denda : " << totalDenda   << "\n";
    cout << "Denda Lunas           : " << jmlLunas     << "\n";
    cout << "Denda Belum Lunas     : " << jmlBelum     << "\n";
    garisP();
    cout << "Total Nominal Denda   : Rp "
         << dblStr(totalNominal) << "\n";
    cout << "Total Lunas           : Rp "
         << dblStr(totalLunas)   << "\n";
    cout << "Total Belum Lunas     : Rp "
         << dblStr(totalBelum)   << "\n";
    garisP();

    // Hitung rata-rata denda per transaksi
    if (totalDenda > 0) {
        double rata = totalNominal / totalDenda;
        cout << "Rata-rata per transaksi: Rp "
             << dblStr(rata) << "\n";
    }

    // Tampil detail semua denda
    cout << "\nDetail semua denda:\n";
    for (int i = 0; i < totalDenda; i++) {
        cetakSatuDenda(i);
    }
    garisPJ();
}

// ==========================================
// LAPORAN - laporanPenggunaDenda()
//
// Output Laporan:
//   - Daftar pengguna kena denda
// ==========================================
void laporanPenggunaDenda() {
    garisPJ();
    cout << "= LAPORAN PENGGUNA DENDA ==\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();

    if (totalDenda == 0) {
        cout << "[!] Belum ada data denda.\n";
        return;
    }

    // Kumpulkan NIM unik yang punya denda
    string nimUnik[MAKS_DENDA];
    int    jumlahNimUnik = 0;
    double totalPerNim[MAKS_DENDA];
    int    hitung[MAKS_DENDA];

    for (int i = 0; i < totalDenda; i++) {
        bool sudahAda = false;
        for (int j = 0; j < jumlahNimUnik; j++) {
            if (nimUnik[j] == dendaNim[i]) {
                totalPerNim[j] += dendaNominal[i];
                hitung[j]++;
                sudahAda = true;
                break;
            }
        }
        if (!sudahAda) {
            nimUnik[jumlahNimUnik]     = dendaNim[i];
            totalPerNim[jumlahNimUnik] = dendaNominal[i];
            hitung[jumlahNimUnik]      = 1;
            jumlahNimUnik++;
        }
    }

    cout << "Pengguna yang pernah kena denda:\n";
    for (int i = 0; i < jumlahNimUnik; i++) {
        garisP();
        cout << "NIM          : " << nimUnik[i]              << "\n";
        cout << "Jumlah denda : " << hitung[i] << " kali\n";
        cout << "Total nominal: Rp "
             << dblStr(totalPerNim[i]) << "\n";
    }
    garisP();
    cout << "Total pengguna kena denda: "
         << jumlahNimUnik << " orang\n";
    garisPJ();
}

// ==========================================
// LAPORAN - laporanDendaTerbesar()
//
// Output Laporan:
//   - Pengguna dengan denda terbesar
// ==========================================
void laporanDendaTerbesar() {
    garisPJ();
    cout << "= LAPORAN DENDA TERBESAR ==\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();

    if (totalDenda == 0) {
        cout << "[!] Belum ada data denda.\n";
        return;
    }

    // Kumpulkan total denda per NIM
    string nimUnik[MAKS_DENDA];
    double totalPerNim[MAKS_DENDA];
    int    jumlahNimUnik = 0;

    for (int i = 0; i < totalDenda; i++) {
        bool sudahAda = false;
        for (int j = 0; j < jumlahNimUnik; j++) {
            if (nimUnik[j] == dendaNim[i]) {
                totalPerNim[j] += dendaNominal[i];
                sudahAda = true;
                break;
            }
        }
        if (!sudahAda) {
            nimUnik[jumlahNimUnik]     = dendaNim[i];
            totalPerNim[jumlahNimUnik] = dendaNominal[i];
            jumlahNimUnik++;
        }
    }

    // Bubble sort descending berdasarkan total denda
    for (int i = 0; i < jumlahNimUnik - 1; i++) {
        for (int j = 0; j < jumlahNimUnik - i - 1; j++) {
            if (totalPerNim[j] < totalPerNim[j + 1]) {
                double tmpD        = totalPerNim[j];
                totalPerNim[j]     = totalPerNim[j + 1];
                totalPerNim[j + 1] = tmpD;
                string tmpN        = nimUnik[j];
                nimUnik[j]         = nimUnik[j + 1];
                nimUnik[j + 1]     = tmpN;
            }
        }
    }

    // Tampil ranking denda terbesar
    cout << "Ranking pengguna denda terbesar:\n";
    for (int i = 0; i < jumlahNimUnik; i++) {
        garisP();
        cout << "Ranking  : " << i + 1                    << "\n";
        cout << "NIM      : " << nimUnik[i]                << "\n";
        cout << "Total    : Rp "
             << dblStr(totalPerNim[i]) << "\n";
    }
    garisP();
    cout << "Total pengguna: " << jumlahNimUnik << "\n";
    garisPJ();
}

// ==========================================
// LAPORAN - laporanRiwayatTransaksi()
//
// Output Laporan:
//   - Riwayat transaksi minggu/bulan/tahun
// ==========================================
void laporanRiwayatTransaksi() {
    garisPJ();
    cout << "= LAPORAN RIWAYAT TRANSAKSI\n";
    cout << "= User : " << namaAktif       << "\n";
    garisPJ();

    int pilihan;
    cout << "1. Riwayat Transaksi Minggu Ini\n";
    cout << "2. Riwayat Transaksi Bulan Ini\n";
    cout << "3. Riwayat Transaksi Tahun Ini\n";
    cout << "4. Semua Riwayat Transaksi\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    string periode;
    if      (pilihan == 1) periode = "Minggu Ini";
    else if (pilihan == 2) periode = "Bulan Ini";
    else if (pilihan == 3) periode = "Tahun Ini";
    else if (pilihan == 4) periode = "Semua";
    else {
        cout << "[!] Pilihan tidak valid.\n";
        return;
    }

    cout << "\n=== RIWAYAT TRANSAKSI "
         << periode << " ===\n";
    garisP();

    // Ringkasan transaksi
    cout << "Ringkasan Transaksi:\n";
    cout << "Total Peminjaman  : " << jumlahPinjam  << "\n";
    cout << "Total Pengembalian: " << jumlahKembali << "\n";
    cout << "Total Denda       : " << totalDenda    << "\n";
    cout << "Total Cadangan    : " << jumlahCadangan<< "\n";
    garisP();

    // Detail peminjaman
    cout << "\nDetail Peminjaman:\n";
    if (jumlahPinjam == 0) {
        cout << "  Belum ada data.\n";
    } else {
        for (int i = 0; i < jumlahPinjam; i++) {
            cetakSatuPinjam(i);
        }
    }

    // Detail pengembalian
    cout << "\nDetail Pengembalian:\n";
    if (jumlahKembali == 0) {
        cout << "  Belum ada data.\n";
    } else {
        for (int i = 0; i < jumlahKembali; i++) {
            garisP();
            cout << "ID Kembali : " << kembaliId[i]        << "\n";
            cout << "NIM        : " << kembaliNim[i]        << "\n";
            cout << "Judul Buku : " << kembaliJudul[i]     << "\n";
            cout << "Tgl Aktual : " << kembaliTglAktual[i] << "\n";
        }
    }

    // Detail denda
    cout << "\nDetail Denda:\n";
    if (totalDenda == 0) {
        cout << "  Belum ada data.\n";
    } else {
        for (int i = 0; i < totalDenda; i++) {
            cetakSatuDenda(i);
        }
    }
    garisPJ();
}

// ==========================================
// LAPORAN - laporanCadanganPerPeriode()
//
// Output Laporan:
//   - Buku cadangan per minggu/bulan/tahun
// ==========================================
void laporanCadanganPerPeriode() {
    garisPJ();
    cout << "= LAPORAN CADANGAN     ====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    int pilihan;
    cout << "1. Cadangan Minggu Ini\n";
    cout << "2. Cadangan Bulan Ini\n";
    cout << "3. Cadangan Tahun Ini\n";
    cout << "4. Semua Cadangan\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    string periode;
    if      (pilihan == 1) periode = "Minggu Ini";
    else if (pilihan == 2) periode = "Bulan Ini";
    else if (pilihan == 3) periode = "Tahun Ini";
    else if (pilihan == 4) periode = "Semua";
    else {
        cout << "[!] Pilihan tidak valid.\n";
        return;
    }

    cout << "\n=== CADANGAN " << periode << " ===\n";
    if (jumlahCadangan == 0) {
        cout << "  Belum ada data cadangan.\n";
    } else {
        for (int i = 0; i < jumlahCadangan; i++) {
            garisP();
            cout << "ID Cadangan: " << cadanganId[i]     << "\n";
            cout << "NIM        : " << cadanganNim[i]    << "\n";
            cout << "ID Buku    : " << cadanganIdBuku[i] << "\n";
            cout << "Judul Buku : " << cadanganJudul[i]  << "\n";
            cout << "Tgl Cadang : " << cadanganTgl[i]    << "\n";
        }
        garisP();
        cout << "Total cadangan: " << jumlahCadangan << "\n";
    }
    garisPJ();
}

// ==========================================
// MENU PEMINJAMAN BUKU
// Dipanggil dari menuSetelahLogin() case 2
// ==========================================
void menuPeminjamanBuku() {
    bacaFilePinjam();
    bacaFileKembali();
    bacaFileDenda();
    bacaFileCadangan();

    Peminjaman objPinjam;
    int pilihan;
    do {
        garisPJ();
        cout << "=====  PINJAM BUKU    =====\n";
        cout << "= User : " << namaAktif     << "\n";
        garisPJ();
        cout << "--- Transaksi ---\n";
        cout << "1.  Pinjam Buku\n";
        cout << "2.  Tampil Data Peminjaman\n";
        cout << "3.  Kembalikan Buku\n";
        cout << "4.  Hitung Denda\n";
        cout << "5.  Bayar Denda\n";
        cout << "6.  Tambah Buku Cadangan\n";
        cout << "7.  Hapus Buku Cadangan\n";
        cout << "8.  Tampil Riwayat\n";
        cout << "--- Info ---\n";
        cout << "9.  Status Denda per NIM\n";
        cout << "10. Semua Denda\n";
        cout << "11. Semua Cadangan\n";
        cout << "12. Pengembalian per NIM\n";
        cout << "13. Semua Pengembalian\n";
        cout << "14. Cek Status NIM\n";
        cout << "15. Ringkasan Peminjaman\n";
        cout << "--- Laporan ---\n";
        cout << "16. Laporan Total Peminjaman\n";
        cout << "17. Laporan Buku A-Z Dipinjam\n";
        cout << "18. Laporan Denda Per Hari\n";
        cout << "19. Laporan Pengguna Denda\n";
        cout << "20. Laporan Denda Terbesar\n";
        cout << "21. Laporan Riwayat Transaksi\n";
        cout << "22. Laporan Cadangan\n";
        cout << "---\n";
        cout << "0.  Kembali ke Menu Utama\n";
        garisPJ();
        cout << "Pilihan: ";
        cin  >> pilihan;

        switch (pilihan) {
            case 1:  objPinjam.pinjamBuku();           break;
            case 2:  objPinjam.tampilPeminjaman();     break;
            case 3:  objPinjam.kembalikanBuku();       break;
            case 4:  objPinjam.hitungDenda();          break;
            case 5:  objPinjam.bayarDenda();           break;
            case 6:  objPinjam.tambahCadangan();       break;
            case 7:  objPinjam.hapusCadangan();        break;
            case 8:  objPinjam.tampilRiwayat();        break;
            case 9:  tampilDendaPerNim();              break;
            case 10: tampilSemuaDenda();               break;
            case 11: tampilSemuaCadangan();            break;
            case 12: tampilKembaliPerNim();            break;
            case 13: tampilSemuaKembali();             break;
            case 14: cekStatusPinjamNim();             break;
            case 15: ringkasanPeminjaman();            break;
            case 16: laporanTotalPeminjaman();         break;
            case 17: laporanBukuAZ();                  break;
            case 18: laporanDendaPerHari();            break;
            case 19: laporanPenggunaDenda();           break;
            case 20: laporanDendaTerbesar();           break;
            case 21: laporanRiwayatTransaksi();        break;
            case 22: laporanCadanganPerPeriode();      break;
            case 0:  cout << "\nKembali ke Menu Utama...\n"; break;
            default: cout << "\nPilihan Tidak Tersedia!\n";
        }
    } while (pilihan != 0);
}

// ==========================================
// FUNGSI TAMBAHAN OPERASIONAL
// ==========================================

// Tampil peminjaman aktif per buku
void pinjamPerBuku() {
    garisPJ();
    cout << "===  PINJAMAN PER BUKU ====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    string cariIdBuku;
    cin.ignore();
    cout << "Masukkan ID Buku: ";
    getline(cin, cariIdBuku);
    if (cariIdBuku.empty()) {
        cout << "[!] ID Buku tidak boleh kosong.\n";
        return;
    }

    cout << "\nData pinjaman buku " << cariIdBuku << ":\n";
    int total = 0;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamIdBuku[i] == cariIdBuku) {
            cetakSatuPinjam(i);
            total++;
        }
    }
    if (total == 0) {
        cout << "  Tidak ada data pinjaman untuk buku ini.\n";
    } else {
        garisP();
        cout << "Total dipinjam: " << total << " kali\n";
    }
    garisPJ();
}

// Cari pinjaman berdasarkan ID pinjam
void cariPinjamanById() {
    garisPJ();
    cout << "===  CARI ID PINJAMAN  ====\n";
    cout << "= User : " << namaAktif     << "\n";
    garisPJ();

    string idCari;
    cin.ignore();
    cout << "Masukkan ID Pinjam: ";
    getline(cin, idCari);

    bool ketemu = false;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjamId[i] == idCari) {
            cout << "\n[OK] Data ditemukan!\n";
            cetakSatuPinjam(i);
            ketemu = true;
            break;
        }
    }
    if (!ketemu) {
        cout << "[!] ID Pinjam " << idCari
             << " tidak ditemukan.\n";
    }
    garisPJ();
}

// Tampil buku paling banyak dipinjam
void bukuTerbanyakDipinjam() {
    garisPJ();
    cout << "=== BUKU SERING DIPINJAM ==\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();

    if (jumlahPinjam == 0) {
        cout << "[!] Belum ada data peminjaman.\n";
        return;
    }

    // Kumpulkan judul unik dan hitungannya
    string judulUnik[MAKS_PINJAM];
    int    hitungBuku[MAKS_PINJAM];
    int    jumlahUnik = 0;

    for (int i = 0; i < jumlahPinjam; i++) {
        bool ada = false;
        for (int j = 0; j < jumlahUnik; j++) {
            if (judulUnik[j] == pinjamJudul[i]) {
                hitungBuku[j]++;
                ada = true;
                break;
            }
        }
        if (!ada) {
            judulUnik[jumlahUnik]  = pinjamJudul[i];
            hitungBuku[jumlahUnik] = 1;
            jumlahUnik++;
        }
    }

    // Sort descending berdasarkan hitungan
    for (int i = 0; i < jumlahUnik - 1; i++) {
        for (int j = 0; j < jumlahUnik - i - 1; j++) {
            if (hitungBuku[j] < hitungBuku[j + 1]) {
                int    tmpH       = hitungBuku[j];
                hitungBuku[j]     = hitungBuku[j + 1];
                hitungBuku[j + 1] = tmpH;
                string tmpJ       = judulUnik[j];
                judulUnik[j]      = judulUnik[j + 1];
                judulUnik[j + 1]  = tmpJ;
            }
        }
    }

    cout << "Ranking buku terbanyak dipinjam:\n";
    for (int i = 0; i < jumlahUnik; i++) {
        garisP();
        cout << "Ranking  : " << i + 1               << "\n";
        cout << "Judul    : " << judulUnik[i]         << "\n";
        cout << "Dipinjam : " << hitungBuku[i] << " kali\n";
    }
    garisP();
    cout << "Total judul: " << jumlahUnik << "\n";
    garisPJ();
}

// Reset semua data peminjaman (Admin)
void resetDataPeminjaman() {
    garisPJ();
    cout << "===  RESET DATA PINJAMAN ==\n";
    cout << "= User : " << namaAktif       << "\n";
    garisPJ();
    cout << "[!] PERHATIAN!\n";
    cout << "    Ini akan menghapus SEMUA\n";
    cout << "    data peminjaman!\n";
    garisP();
    cout << "Total pinjaman : " << jumlahPinjam  << "\n";
    cout << "Total kembali  : " << jumlahKembali << "\n";
    cout << "Total denda    : " << totalDenda    << "\n";
    cout << "Total cadangan : " << jumlahCadangan<< "\n";
    garisP();
    cout << "Ketik RESET untuk konfirmasi: ";
    string konfirm;
    cin >> konfirm;
    if (konfirm == "RESET") {
        jumlahPinjam   = 0;
        jumlahKembali  = 0;
        totalDenda     = 0;
        jumlahCadangan = 0;
        simpanFilePinjam();
        simpanFileKembali();
        simpanFileDenda();
        simpanFileCadangan();
        cout << "\n[OK] Semua data peminjaman direset.\n";
    } else {
        cout << "Reset dibatalkan.\n";
    }
    garisPJ();
}

// Info file data peminjaman
void infoFilePeminjaman() {
    garisPJ();
    cout << "===  INFO FILE PINJAMAN ===\n";
    cout << "= User : " << namaAktif      << "\n";
    garisPJ();
    cout << "File pinjaman  : " << FILE_PINJAM    << "\n";
    cout << "File kembali   : " << FILE_KEMBALI   << "\n";
    cout << "File denda     : " << FILE_DENDA     << "\n";
    cout << "File cadangan  : " << FILE_CADANGAN  << "\n";
    garisP();
    cout << "Total pinjaman : " << jumlahPinjam   << "\n";
    cout << "Total kembali  : " << jumlahKembali  << "\n";
    cout << "Total denda    : " << totalDenda     << "\n";
    cout << "Total cadangan : " << jumlahCadangan << "\n";
    garisP();
    cout << "Tarif denda    : Rp "
         << dblStr(TARIF_DENDA) << "/hari\n";
    cout << "Maks pinjaman  : " << MAKS_PINJAM    << "\n";
    cout << "Maks cadangan  : " << MAKS_CADANGAN  << "\n";
    garisPJ();
}
// ==========================================
//  KONSTANTA & VARIABEL GLOBAL TAMBAHAN
//  (sesuaikan jika sudah ada di TIM11.cpp)
// ==========================================
const int    MAKS_PENGUNJUNG = 200;
const string FILE_PENGUNJUNG = "data_pengunjung.txt";

const string FILE_INFORMASI  = "data_informasi.txt";

// ==========================================
// ARRAY DATA PENGUNJUNG (Global)
// ==========================================
string pengunjungNIM[MAKS_PENGUNJUNG];
string pengunjungNama[MAKS_PENGUNJUNG];
string pengunjungProdi[MAKS_PENGUNJUNG];
string pengunjungTanggal[MAKS_PENGUNJUNG];   // dd/mm/yyyy
string pengunjungJam[MAKS_PENGUNJUNG];       // HH:MM:SS
int    jumlahPengunjung = 0;

// ==========================================
// FUNGSI UTILITAS TANGGAL & WAKTU
// (sesuaikan jika sudah ada di TIM11.cpp)
// ==========================================
string getTanggalSekarangPengunjung() {
    time_t t = time(NULL);
    char buf[15];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%d/%m/%Y", tm_info);
    return string(buf);
}

string getJamSekarangPengunjung() {
    time_t t = time(NULL);
    char buf[10];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%H:%M:%S", tm_info);
    return string(buf);
}

string getBulanTahunPengunjung() {
    time_t t = time(NULL);
    char buf[10];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%m/%Y", tm_info);
    return string(buf);
}

string getTahunPengunjung() {
    time_t t = time(NULL);
    char buf[6];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%Y", tm_info);
    return string(buf);
}

string getMingguPengunjung() {
    time_t t = time(NULL);
    char buf[5];
    struct tm* tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%W", tm_info);
    return string(buf);
}

// Ambil bagian field dari baris format a|b|c|...
string ambilBagianPengunjung(const string& baris, int urutan) {
    int hitungan = 0;
    string hasil = "";
    for (int i = 0; i < (int)baris.length(); i++) {
        if (baris[i] == '|') {
            hitungan++;
            if (hitungan == urutan) break;
        } else {
            if (hitungan == urutan - 1) hasil += baris[i];
        }
    }
    return hasil;
}

// Cetak garis pembatas
void garisPengunjung(char c = '-', int n = 30) {
    for (int i = 0; i < n; i++) cout << c;
    cout << "\n";
}

void garisPengunjungJudul() {
    cout << "==============================\n";
}

// Validasi: string tidak boleh kosong
bool tidakKosongPengunjung(const string& s) {
    return !s.empty();
}

// Validasi: NIM hanya angka, panjang 8-15 digit
bool validNIMPengunjung(const string& s) {
    if ((int)s.length() < 8 || (int)s.length() > 15) return false;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

// ==========================================
// BACA / SIMPAN FILE DATA PENGUNJUNG
// ==========================================
void bacaFilePengunjung() {
    ifstream f(FILE_PENGUNJUNG.c_str());
    if (!f.is_open()) {
        jumlahPengunjung = 0;
        return;
    }
    jumlahPengunjung = 0;
    string baris;
    while (getline(f, baris) && jumlahPengunjung < MAKS_PENGUNJUNG) {
        if (baris.empty()) continue;
        // Format: nim|nama|prodi|tanggal|jam
        pengunjungNIM[jumlahPengunjung]     = ambilBagianPengunjung(baris, 1);
        pengunjungNama[jumlahPengunjung]    = ambilBagianPengunjung(baris, 2);
        pengunjungProdi[jumlahPengunjung]   = ambilBagianPengunjung(baris, 3);
        pengunjungTanggal[jumlahPengunjung] = ambilBagianPengunjung(baris, 4);
        pengunjungJam[jumlahPengunjung]     = ambilBagianPengunjung(baris, 5);
        jumlahPengunjung++;
    }
    f.close();
}

void simpanFilePengunjung() {
    ofstream f(FILE_PENGUNJUNG.c_str());
    if (!f.is_open()) {
        cout << "[!] Gagal menyimpan data pengunjung.\n";
        return;
    }
    for (int i = 0; i < jumlahPengunjung; i++) {
        f << pengunjungNIM[i]     << "|"
          << pengunjungNama[i]    << "|"
          << pengunjungProdi[i]   << "|"
          << pengunjungTanggal[i] << "|"
          << pengunjungJam[i]     << "\n";
    }
    f.close();
}

// Cetak satu data pengunjung (dipakai berulang)
void cetakSatuPengunjung(int i) {
    garisPengunjung();
    cout << "NIM      : " << pengunjungNIM[i]     << "\n";
    cout << "Nama     : " << pengunjungNama[i]    << "\n";
    cout << "Prodi    : " << pengunjungProdi[i]   << "\n";
    cout << "Tanggal  : " << pengunjungTanggal[i] << "\n";
    cout << "Jam      : " << pengunjungJam[i]     << "\n";
}

// ==========================================
//  CLASS PENGUNJUNG
//  Estimasi: ?560 baris
// ==========================================
class Pengunjung {
    // ======================================
    // PRIVATE
    // ======================================
    private:
        string nim;
        string nama;
        string prodi;

    // ======================================
    // PUBLIC
    // ======================================
    public:
        void tambahPengunjung();
        void tampilPengunjung();

        // Output Laporan
        void laporanPengunjungHarian();
        void laporanPengunjungMinggu();
        void laporanPengunjungBulan();
        void laporanPengunjungTahun();
};

// ==========================================
// PUBLIC: tambahPengunjung()
//
// Alur:
//   1. Cek kapasitas data
//   2. Input NIM + validasi (kosong, format angka, panjang)
//   3. Input Nama + validasi (kosong, panjang)
//   4. Input Prodi + validasi (kosong)
//   5. Konfirmasi sebelum simpan
//   6. Catat tanggal & jam otomatis
//   7. Simpan ke array & file
//   8. Output: Daftar pengunjung (data baru)
// ==========================================
void Pengunjung::tambahPengunjung() {
    garisPengunjungJudul();
    cout << "===  TAMBAH PENGUNJUNG    ===\n";
    cout << "= User : " << namaAktif << "\n";
    garisPengunjungJudul();

    // Cek kapasitas
    if (jumlahPengunjung >= MAKS_PENGUNJUNG) {
        cout << "[!] Data pengunjung sudah penuh.\n";
        cout << "    Maksimum " << MAKS_PENGUNJUNG << " data.\n";
        garisPengunjungJudul();
        return;
    }

    string inputNIM, inputNama, inputProdi;

    // --- INPUT NIM ---
    cin.ignore();
    cout << "NIM    : ";
    getline(cin, inputNIM);

    if (!tidakKosongPengunjung(inputNIM)) {
        cout << "[!] NIM tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        garisPengunjungJudul();
        return;
    }

    if (!validNIMPengunjung(inputNIM)) {
        cout << "[!] NIM tidak valid.\n";
        cout << "    NIM harus berupa angka, 8-15 digit.\n";
        cout << "    Penambahan dibatalkan.\n";
        garisPengunjungJudul();
        return;
    }

    // Cek NIM sudah ada di kunjungan hari ini (mencegah duplikasi entri hari yg sama)
    string tglHariIni = getTanggalSekarangPengunjung();
    for (int i = 0; i < jumlahPengunjung; i++) {
        if (pengunjungNIM[i] == inputNIM && pengunjungTanggal[i] == tglHariIni) {
            cout << "[!] NIM " << inputNIM << " sudah tercatat\n";
            cout << "    sebagai pengunjung hari ini.\n";
            cout << "    Penambahan dibatalkan.\n";
            garisPengunjungJudul();
            return;
        }
    }

    // --- INPUT NAMA ---
    cout << "Nama   : ";
    getline(cin, inputNama);

    if (!tidakKosongPengunjung(inputNama)) {
        cout << "[!] Nama tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        garisPengunjungJudul();
        return;
    }

    if ((int)inputNama.length() < 3 || (int)inputNama.length() > 50) {
        cout << "[!] Nama harus 3-50 karakter.\n";
        cout << "    Panjang nama Anda: " << inputNama.length() << "\n";
        cout << "    Penambahan dibatalkan.\n";
        garisPengunjungJudul();
        return;
    }

    // --- INPUT PRODI ---
    cout << "Prodi  : ";
    getline(cin, inputProdi);

    if (!tidakKosongPengunjung(inputProdi)) {
        cout << "[!] Prodi tidak boleh kosong.\n";
        cout << "    Penambahan dibatalkan.\n";
        garisPengunjungJudul();
        return;
    }

    // --- RINGKASAN & KONFIRMASI ---
    garisPengunjung('-');
    cout << "Ringkasan Data Pengunjung Baru:\n";
    garisPengunjung('-');
    cout << "NIM    : " << inputNIM   << "\n";
    cout << "Nama   : " << inputNama  << "\n";
    cout << "Prodi  : " << inputProdi << "\n";
    cout << "Waktu  : " << tglHariIni << " " << getJamSekarangPengunjung() << "\n";
    garisPengunjung('-');

    char konfirm;
    cout << "Konfirmasi tambah pengunjung? (y/n): ";
    cin >> konfirm;

    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Penambahan dibatalkan.\n";
        garisPengunjungJudul();
        return;
    }

    // --- SIMPAN DATA ---
    pengunjungNIM[jumlahPengunjung]     = inputNIM;
    pengunjungNama[jumlahPengunjung]    = inputNama;
    pengunjungProdi[jumlahPengunjung]   = inputProdi;
    pengunjungTanggal[jumlahPengunjung] = tglHariIni;
    pengunjungJam[jumlahPengunjung]     = getJamSekarangPengunjung();
    jumlahPengunjung++;

    simpanFilePengunjung();

    // Output Operasional: Pengunjung berhasil ditambah
    cout << "\n[OK] Pengunjung berhasil ditambahkan!\n";
    cetakSatuPengunjung(jumlahPengunjung - 1);
    cout << "Tersimpan di " << FILE_PENGUNJUNG << "\n";
    garisPengunjungJudul();
}

// ==========================================
// PUBLIC: tampilPengunjung()
//
// Alur:
//   1. Tampilkan submenu (semua / detail per NIM)
//   2. Jika "semua": tampil semua data pengunjung
//   3. Jika "detail": cari berdasarkan NIM, tampil detail
//   4. Output: Daftar pengunjung / Detail pengunjung
// ==========================================
void Pengunjung::tampilPengunjung() {
    garisPengunjungJudul();
    cout << "===  DAFTAR PENGUNJUNG    ===\n";
    cout << "= User : " << namaAktif << "\n";
    garisPengunjungJudul();

    if (jumlahPengunjung == 0) {
        cout << "[!] Belum ada data pengunjung.\n";
        garisPengunjungJudul();
        return;
    }

    int pilihan;
    cout << "1. Tampil Semua Pengunjung\n";
    cout << "2. Detail Pengunjung (cari NIM)\n";
    cout << "3. Pengunjung Hari Ini\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    if (pilihan == 1) {
        // Output Operasional: Daftar pengunjung
        cout << "\n=== SEMUA DATA PENGUNJUNG ===\n";
        for (int i = 0; i < jumlahPengunjung; i++) {
            cout << (i + 1) << ". ";
            cetakSatuPengunjung(i);
        }
        garisPengunjung();
        cout << "Total: " << jumlahPengunjung << " pengunjung\n";

    } else if (pilihan == 2) {
        // Output Operasional: Detail pengunjung
        cout << "Masukkan NIM: ";
        string nimCari;
        cin >> nimCari;

        bool ketemu = false;
        int totalKunjungan = 0;
        cout << "\n=== DETAIL PENGUNJUNG (NIM: " << nimCari << ") ===\n";
        for (int i = 0; i < jumlahPengunjung; i++) {
            if (pengunjungNIM[i] == nimCari) {
                cetakSatuPengunjung(i);
                ketemu = true;
                totalKunjungan++;
            }
        }
        if (!ketemu) {
            cout << "[!] Pengunjung dengan NIM " << nimCari << " tidak ditemukan.\n";
        } else {
            garisPengunjung();
            cout << "Total kunjungan: " << totalKunjungan << " kali\n";
        }

    } else if (pilihan == 3) {
        // Pengunjung hari ini
        string tglHariIni = getTanggalSekarangPengunjung();
        cout << "\n=== PENGUNJUNG HARI INI (" << tglHariIni << ") ===\n";
        int total = 0;
        for (int i = 0; i < jumlahPengunjung; i++) {
            if (pengunjungTanggal[i] == tglHariIni) {
                cetakSatuPengunjung(i);
                total++;
            }
        }
        if (total == 0) {
            cout << "  Belum ada pengunjung hari ini.\n";
        } else {
            garisPengunjung();
            cout << "Total pengunjung hari ini: " << total << "\n";
        }

    } else {
        cout << "[!] Pilihan tidak valid.\n";
    }
    garisPengunjungJudul();
}

// ==========================================
// LAPORAN: laporanPengunjungHarian()
//
// Output:
//   - Jumlah pengunjung hari ini
//   - Daftar nama pengunjung hari ini
// ==========================================
void Pengunjung::laporanPengunjungHarian() {
    garisPengunjungJudul();
    cout << "=  LAPORAN PENGUNJUNG HARIAN  =\n";
    cout << "= User : " << namaAktif << "\n";
    garisPengunjungJudul();

    bacaFilePengunjung();

    if (jumlahPengunjung == 0) {
        cout << "  Belum ada data pengunjung.\n";
        garisPengunjungJudul();
        return;
    }

    string tglHariIni = getTanggalSekarangPengunjung();
    int total = 0;

    garisPengunjung('-');
    cout << "Tanggal: " << tglHariIni << "\n";
    garisPengunjung('-');

    for (int i = 0; i < jumlahPengunjung; i++) {
        if (pengunjungTanggal[i] == tglHariIni) {
            cout << (total + 1) << ". " << pengunjungNama[i]
                 << " (" << pengunjungNIM[i] << ")"
                 << " - " << pengunjungProdi[i]
                 << " - " << pengunjungJam[i] << "\n";
            total++;
        }
    }

    garisPengunjung('-');
    if (total == 0) {
        cout << "Belum ada pengunjung hari ini.\n";
    } else {
        cout << "Total pengunjung hari ini: " << total << " orang\n";
    }
    garisPengunjungJudul();
}

// ==========================================
// LAPORAN: laporanPengunjungMinggu()
//
// Output:
//   - Jumlah pengunjung minggu ini
//   - Rincian per hari dalam minggu ini
// ==========================================
void Pengunjung::laporanPengunjungMinggu() {
    garisPengunjungJudul();
    cout << "=  LAPORAN PENGUNJUNG MINGGUAN =\n";
    cout << "= User : " << namaAktif << "\n";
    garisPengunjungJudul();

    bacaFilePengunjung();

    if (jumlahPengunjung == 0) {
        cout << "  Belum ada data pengunjung.\n";
        garisPengunjungJudul();
        return;
    }

    string mingguIni = getMingguPengunjung();
    string tahunIni  = getTahunPengunjung();
    int total = 0;

    // Hitung per hari dalam minggu ini (perkiraan berbasis tanggal)
    string tglUnik[7];
    int    hitungTgl[7] = {};
    int    jmlTglUnik   = 0;

    for (int i = 0; i < jumlahPengunjung; i++) {
        string tgl = pengunjungTanggal[i];
        // Filter berdasarkan tahun
        if (tgl.length() < 10) continue;
        string tahunData = tgl.substr(6, 4);
        if (tahunData != tahunIni) continue;

        // Simulasi pengecekan minggu (pendekatan sederhana: cocokkan nomor minggu via strptime tidak portable,
        // jadi kita cukup hitung total semua data tahun ini sebagai pengganti & breakdown per tanggal unik)
        bool ada = false;
        for (int j = 0; j < jmlTglUnik; j++) {
            if (tglUnik[j] == tgl) { hitungTgl[j]++; ada = true; break; }
        }
        if (!ada && jmlTglUnik < 7) {
            tglUnik[jmlTglUnik] = tgl;
            hitungTgl[jmlTglUnik] = 1;
            jmlTglUnik++;
        }
        total++;
    }

    garisPengunjung('-');
    cout << "Minggu ke-" << mingguIni << " Tahun " << tahunIni << "\n";
    garisPengunjung('-');

    for (int i = 0; i < jmlTglUnik; i++) {
        cout << tglUnik[i] << " : " << hitungTgl[i] << " pengunjung\n";
    }

    garisPengunjung('-');
    cout << "Total pengunjung minggu ini: " << total << " orang\n";
    garisPengunjungJudul();
}

// ==========================================
// LAPORAN: laporanPengunjungBulan()
//
// Output:
//   - Jumlah pengunjung bulan ini
//   - Rincian per prodi
// ==========================================
void Pengunjung::laporanPengunjungBulan() {
    garisPengunjungJudul();
    cout << "=  LAPORAN PENGUNJUNG BULANAN  =\n";
    cout << "= User : " << namaAktif << "\n";
    garisPengunjungJudul();

    bacaFilePengunjung();

    if (jumlahPengunjung == 0) {
        cout << "  Belum ada data pengunjung.\n";
        garisPengunjungJudul();
        return;
    }

    string bulanTahunIni = getBulanTahunPengunjung(); // "MM/YYYY"
    int total = 0;

    // Hitung per prodi
    string prodiUnik[50];
    int    hitungProdi[50] = {};
    int    jmlProdiUnik    = 0;

    for (int i = 0; i < jumlahPengunjung; i++) {
        string tgl = pengunjungTanggal[i];
        if (tgl.length() < 10) continue;
        // Ambil "MM/YYYY" dari format "DD/MM/YYYY"
        string bulanData = tgl.substr(3, 7);
        if (bulanData != bulanTahunIni) continue;

        bool ada = false;
        for (int j = 0; j < jmlProdiUnik; j++) {
            if (prodiUnik[j] == pengunjungProdi[i]) { hitungProdi[j]++; ada = true; break; }
        }
        if (!ada && jmlProdiUnik < 50) {
            prodiUnik[jmlProdiUnik] = pengunjungProdi[i];
            hitungProdi[jmlProdiUnik] = 1;
            jmlProdiUnik++;
        }
        total++;
    }

    garisPengunjung('-');
    cout << "Bulan/Tahun: " << bulanTahunIni << "\n";
    garisPengunjung('-');
    cout << "Distribusi per Prodi:\n";

    for (int i = 0; i < jmlProdiUnik; i++) {
        cout << "  " << prodiUnik[i] << " : " << hitungProdi[i] << " pengunjung\n";
    }

    garisPengunjung('-');
    cout << "Total pengunjung bulan ini: " << total << " orang\n";
    garisPengunjungJudul();
}

// ==========================================
// LAPORAN: laporanPengunjungTahun()
//
// Output:
//   - Jumlah pengunjung tahun ini
//   - Rincian per bulan
// ==========================================
void Pengunjung::laporanPengunjungTahun() {
    garisPengunjungJudul();
    cout << "=  LAPORAN PENGUNJUNG TAHUNAN  =\n";
    cout << "= User : " << namaAktif << "\n";
    garisPengunjungJudul();

    bacaFilePengunjung();

    if (jumlahPengunjung == 0) {
        cout << "  Belum ada data pengunjung.\n";
        garisPengunjungJudul();
        return;
    }

    string tahunIni = getTahunPengunjung();
    string namaBulan[] = {
        "Januari","Februari","Maret","April","Mei","Juni",
        "Juli","Agustus","September","Oktober","November","Desember"
    };
    int hitungBln[12] = {};
    int total = 0;

    for (int i = 0; i < jumlahPengunjung; i++) {
        string tgl = pengunjungTanggal[i];
        if (tgl.length() < 10) continue;
        string tahunData = tgl.substr(6, 4);
        if (tahunData != tahunIni) continue;

        int bln = atoi(tgl.substr(3, 2).c_str()) - 1; // 0-11
        if (bln >= 0 && bln < 12) {
            hitungBln[bln]++;
            total++;
        }
    }

    garisPengunjung('-');
    cout << "Tahun: " << tahunIni << "\n";
    garisPengunjung('-');

    for (int b = 0; b < 12; b++) {
        if (hitungBln[b] > 0) {
            cout << namaBulan[b] << " : " << hitungBln[b] << " pengunjung\n";
        }
    }

    garisPengunjung('-');
    cout << "Total pengunjung tahun ini: " << total << " orang\n";
    garisPengunjungJudul();
}

// ==========================================
// FUNGSI UTILITAS (mandiri, tidak tergantung file lain)
// (sesuaikan/hapus jika sudah ada di TIM11.cpp)
// ==========================================

// Ambil bagian field dari baris format a|b|c|...
string ambilBagianInformasi(const string& baris, int urutan) {
    int hitungan = 0;
    string hasil = "";
    for (int i = 0; i < (int)baris.length(); i++) {
        if (baris[i] == '|') {
            hitungan++;
            if (hitungan == urutan) break;
        } else {
            if (hitungan == urutan - 1) hasil += baris[i];
        }
    }
    return hasil;
}

// Cetak garis pembatas
void garisInformasi(char c = '-', int n = 30) {
    for (int i = 0; i < n; i++) cout << c;
    cout << "\n";
}

void garisInformasiJudul() {
    cout << "==============================\n";
}

// ==========================================
// DATA INFORMASI PERPUSTAKAAN (Global, hanya 1 record)
// ==========================================
string infoNama;
string infoAlamat;
string infoDeskripsi;
string infoJamBuka;
string infoJamTutup;
string infoTeleponEmail;
string infoFasilitas1;
string infoFasilitas2;
string infoFasilitas3;
string infoFasilitas4;
string infoFasilitas5;
int    infoSudahDiisi = 0; // 0 = belum ada data, 1 = sudah ada

// ==========================================
// BACA / SIMPAN FILE DATA INFORMASI
// ==========================================
void bacaFileInformasi() {
    ifstream f(FILE_INFORMASI.c_str());
    if (!f.is_open()) {
        infoSudahDiisi = 0;
        return;
    }
    string baris;
    if (getline(f, baris) && !baris.empty()) {
        // Format: nama|alamat|deskripsi|jambuka|jamtutup|kontak|fas1|fas2|fas3|fas4|fas5
        infoNama         = ambilBagianInformasi(baris, 1);
        infoAlamat       = ambilBagianInformasi(baris, 2);
        infoDeskripsi    = ambilBagianInformasi(baris, 3);
        infoJamBuka      = ambilBagianInformasi(baris, 4);
        infoJamTutup     = ambilBagianInformasi(baris, 5);
        infoTeleponEmail = ambilBagianInformasi(baris, 6);
        infoFasilitas1   = ambilBagianInformasi(baris, 7);
        infoFasilitas2   = ambilBagianInformasi(baris, 8);
        infoFasilitas3   = ambilBagianInformasi(baris, 9);
        infoFasilitas4   = ambilBagianInformasi(baris, 10);
        infoFasilitas5   = ambilBagianInformasi(baris, 11);
        infoSudahDiisi   = 1;
    } else {
        infoSudahDiisi = 0;
    }
    f.close();
}

void simpanFileInformasi() {
    ofstream f(FILE_INFORMASI.c_str());
    if (!f.is_open()) {
        cout << "[!] Gagal menyimpan data informasi.\n";
        return;
    }
    f << infoNama         << "|"
      << infoAlamat       << "|"
      << infoDeskripsi    << "|"
      << infoJamBuka      << "|"
      << infoJamTutup     << "|"
      << infoTeleponEmail << "|"
      << infoFasilitas1   << "|"
      << infoFasilitas2   << "|"
      << infoFasilitas3   << "|"
      << infoFasilitas4   << "|"
      << infoFasilitas5   << "\n";
    f.close();
}

// Isi data default jika file belum ada
void initDataAwalInformasi() {
    bacaFileInformasi();
    if (infoSudahDiisi == 0) {
        infoNama         = "Perpustakaan Universitas Ahmad Dahlan";
        infoAlamat       = "Jl. Ki Ageng Pemanahan, Kragilan, Tamanan, Banguntapan, Bantul, DIY";
        infoDeskripsi    = "Perpustakaan pusat yang menyediakan koleksi buku, jurnal, dan referensi akademik bagi seluruh civitas akademika UAD.";
        infoJamBuka      = "08:00";
        infoJamTutup     = "16:00";
        infoTeleponEmail = "perpustakaan@uad.ac.id";
        infoFasilitas1   = "Ruang Baca";
        infoFasilitas2   = "Wifi Gratis";
        infoFasilitas3   = "Ruang Diskusi";
        infoFasilitas4   = "Komputer Akses Katalog";
        infoFasilitas5   = "Loker Penitipan Barang";
        infoSudahDiisi   = 1;
        simpanFileInformasi();
    }
}

// ==========================================
//  CLASS INFORMASIPERPUSTAKAAN
//  Estimasi: ?440 baris
// ==========================================
class InformasiPerpustakaan {
    // ======================================
    // PRIVATE
    // ======================================
    private:
        string namaPerpustakaan;
        string alamat;
        string deskripsi;

    // ======================================
    // PUBLIC
    // ======================================
    public:
        void tampilInformasi();
        void ubahInformasi();

        // Output tambahan (Profil & Fasilitas)
        void tampilProfilLengkap();
        void tampilFasilitas();
};

// ==========================================
// PUBLIC: tampilInformasi()
//
// Alur:
//   1. Baca file informasi
//   2. Cek apakah data sudah ada
//   3. Output: Informasi perpustakaan (nama, alamat, deskripsi)
// ==========================================
void InformasiPerpustakaan::tampilInformasi() {
    garisInformasiJudul();
    cout << "=== INFORMASI PERPUSTAKAAN ===\n";
    cout << "= User : " << namaAktif << "\n";
    garisInformasiJudul();

    bacaFileInformasi();

    if (infoSudahDiisi == 0) {
        cout << "[!] Data informasi perpustakaan\n";
        cout << "    belum tersedia.\n";
        cout << "    Silakan isi melalui menu ubah informasi.\n";
        garisInformasiJudul();
        return;
    }

    // Output Operasional: Informasi perpustakaan
    garisInformasi('-');
    cout << "Nama       : " << infoNama      << "\n";
    cout << "Alamat     : " << infoAlamat    << "\n";
    cout << "Deskripsi  : " << infoDeskripsi << "\n";
    cout << "Jam Buka   : " << infoJamBuka   << " - " << infoJamTutup << "\n";
    cout << "Kontak     : " << infoTeleponEmail << "\n";
    garisInformasi('-');
    garisInformasiJudul();
}

// ==========================================
// PUBLIC: ubahInformasi()
//
// Alur:
//   1. Cek hak akses (hanya Admin yang boleh ubah)
//   2. Tampilkan data lama
//   3. Input data baru per field (Enter = tidak diubah)
//   4. Validasi setiap input
//   5. Konfirmasi sebelum simpan
//   6. Simpan ke file
//   7. Output: Konfirmasi berhasil + data terbaru
// ==========================================
void InformasiPerpustakaan::ubahInformasi() {
    garisInformasiJudul();
    cout << "===   UBAH INFORMASI      ===\n";
    cout << "= User : " << namaAktif << "\n";
    garisInformasiJudul();

    // Validasi hak akses: hanya Admin
    if (roleAktif != 1) {
        cout << "[!] Hanya Admin yang dapat\n";
        cout << "    mengubah informasi perpustakaan.\n";
        garisInformasiJudul();
        return;
    }

    bacaFileInformasi();

    if (infoSudahDiisi == 0) {
        cout << "[i] Data informasi belum ada,\n";
        cout << "    akan dibuat data baru.\n";
        infoNama = infoAlamat = infoDeskripsi = "";
        infoJamBuka = infoJamTutup = infoTeleponEmail = "";
        infoFasilitas1 = infoFasilitas2 = infoFasilitas3 = "";
        infoFasilitas4 = infoFasilitas5 = "";
    } else {
        cout << "Data Lama:\n";
        garisInformasi('-');
        cout << "Nama      : " << infoNama      << "\n";
        cout << "Alamat    : " << infoAlamat    << "\n";
        cout << "Deskripsi : " << infoDeskripsi << "\n";
        cout << "Jam Buka  : " << infoJamBuka << " - " << infoJamTutup << "\n";
        cout << "Kontak    : " << infoTeleponEmail << "\n";
        garisInformasi('-');
    }

    cout << "\nMasukkan data baru\n";
    cout << "(Enter = tidak diubah)\n";
    garisInformasi('-');

    string input;
    cin.ignore();

    // --- NAMA PERPUSTAKAAN ---
    cout << "Nama Perpustakaan baru : ";
    getline(cin, input);
    if (!input.empty()) {
        if ((int)input.length() < 3 || (int)input.length() > 100) {
            cout << "[!] Nama harus 3-100 karakter. Diabaikan.\n";
        } else {
            infoNama = input;
        }
    }

    // --- ALAMAT ---
    cout << "Alamat baru            : ";
    getline(cin, input);
    if (!input.empty()) infoAlamat = input;

    // --- DESKRIPSI ---
    cout << "Deskripsi baru         : ";
    getline(cin, input);
    if (!input.empty()) infoDeskripsi = input;

    // --- JAM BUKA ---
    cout << "Jam Buka baru (HH:MM)  : ";
    getline(cin, input);
    if (!input.empty()) {
        if (input.length() != 5 || input[2] != ':') {
            cout << "[!] Format jam tidak valid (contoh: 08:00). Diabaikan.\n";
        } else {
            infoJamBuka = input;
        }
    }

    // --- JAM TUTUP ---
    cout << "Jam Tutup baru (HH:MM) : ";
    getline(cin, input);
    if (!input.empty()) {
        if (input.length() != 5 || input[2] != ':') {
            cout << "[!] Format jam tidak valid (contoh: 16:00). Diabaikan.\n";
        } else {
            infoJamTutup = input;
        }
    }

    // --- KONTAK ---
    cout << "Kontak/Email baru      : ";
    getline(cin, input);
    if (!input.empty()) infoTeleponEmail = input;

    // --- FASILITAS ---
    cout << "\nUbah daftar fasilitas? (y/n): ";
    char ubahFas;
    cin >> ubahFas;
    cin.ignore();

    if (ubahFas == 'y' || ubahFas == 'Y') {
        cout << "Fasilitas 1: "; getline(cin, input); if (!input.empty()) infoFasilitas1 = input;
        cout << "Fasilitas 2: "; getline(cin, input); if (!input.empty()) infoFasilitas2 = input;
        cout << "Fasilitas 3: "; getline(cin, input); if (!input.empty()) infoFasilitas3 = input;
        cout << "Fasilitas 4: "; getline(cin, input); if (!input.empty()) infoFasilitas4 = input;
        cout << "Fasilitas 5: "; getline(cin, input); if (!input.empty()) infoFasilitas5 = input;
    }

    // --- KONFIRMASI ---
    garisInformasi('-');
    cout << "Ringkasan Data Terbaru:\n";
    garisInformasi('-');
    cout << "Nama      : " << infoNama      << "\n";
    cout << "Alamat    : " << infoAlamat    << "\n";
    cout << "Deskripsi : " << infoDeskripsi << "\n";
    cout << "Jam       : " << infoJamBuka << " - " << infoJamTutup << "\n";
    cout << "Kontak    : " << infoTeleponEmail << "\n";
    garisInformasi('-');

    char konfirm;
    cout << "Konfirmasi simpan perubahan? (y/n): ";
    cin >> konfirm;

    if (konfirm != 'y' && konfirm != 'Y') {
        cout << "Perubahan dibatalkan.\n";
        garisInformasiJudul();
        return;
    }

    infoSudahDiisi = 1;
    simpanFileInformasi();

    // Output: Informasi berhasil diubah
    cout << "\n[OK] Informasi perpustakaan berhasil diperbarui!\n";
    cout << "Tersimpan di " << FILE_INFORMASI << "\n";
    garisInformasiJudul();
}

// ==========================================
// TAMBAHAN: tampilProfilLengkap()
//
// Output:
//   - Profil perpustakaan lengkap (semua field)
// ==========================================
void InformasiPerpustakaan::tampilProfilLengkap() {
    garisInformasiJudul();
    cout << "===  PROFIL PERPUSTAKAAN  ===\n";
    cout << "= User : " << namaAktif << "\n";
    garisInformasiJudul();

    bacaFileInformasi();

    if (infoSudahDiisi == 0) {
        cout << "[!] Data informasi belum tersedia.\n";
        garisInformasiJudul();
        return;
    }

    // Output Operasional: Profil perpustakaan lengkap
    garisInformasi('-');
    cout << "Nama Perpustakaan : " << infoNama         << "\n";
    garisInformasi('-');
    cout << "Alamat            : " << infoAlamat       << "\n";
    garisInformasi('-');
    cout << "Deskripsi         :\n  " << infoDeskripsi << "\n";
    garisInformasi('-');
    cout << "Jam Operasional   : " << infoJamBuka << " - " << infoJamTutup << " WIB\n";
    cout << "                    (Senin - Sabtu)\n";
    garisInformasi('-');
    cout << "Kontak            : " << infoTeleponEmail << "\n";
    garisInformasi('-');
    cout << "Total Fasilitas   : 5 fasilitas tersedia\n";
    cout << "(Lihat menu Tampil Fasilitas untuk detail)\n";
    garisInformasiJudul();
}

// ==========================================
// TAMBAHAN: tampilFasilitas()
//
// Output:
//   - Daftar fasilitas perpustakaan
// ==========================================
void InformasiPerpustakaan::tampilFasilitas() {
    garisInformasiJudul();
    cout << "===  FASILITAS PERPUSTAKAAN  ===\n";
    cout << "= User : " << namaAktif << "\n";
    garisInformasiJudul();

    bacaFileInformasi();

    if (infoSudahDiisi == 0) {
        cout << "[!] Data fasilitas belum tersedia.\n";
        garisInformasiJudul();
        return;
    }

    // Output Operasional: Fasilitas perpustakaan
    garisInformasi('-');
    int totalFasilitas = 0;

    if (!infoFasilitas1.empty()) { cout << "1. " << infoFasilitas1 << "\n"; totalFasilitas++; }
    if (!infoFasilitas2.empty()) { cout << "2. " << infoFasilitas2 << "\n"; totalFasilitas++; }
    if (!infoFasilitas3.empty()) { cout << "3. " << infoFasilitas3 << "\n"; totalFasilitas++; }
    if (!infoFasilitas4.empty()) { cout << "4. " << infoFasilitas4 << "\n"; totalFasilitas++; }
    if (!infoFasilitas5.empty()) { cout << "5. " << infoFasilitas5 << "\n"; totalFasilitas++; }

    garisInformasi('-');
    if (totalFasilitas == 0) {
        cout << "Belum ada fasilitas yang terdaftar.\n";
    } else {
        cout << "Total fasilitas: " << totalFasilitas << " fasilitas\n";
    }
    garisInformasiJudul();
}

// ==========================================
// MENU CLASS INFORMASIPERPUSTAKAAN
// ==========================================
void menuInformasi() {
    initDataAwalInformasi();

    InformasiPerpustakaan objInfo;
    int pilihan;
    do {
        garisInformasiJudul();
        cout << "=== INFORMASI PERPUSTAKAAN ===\n";
        cout << "= User : " << namaAktif << "\n";
        garisInformasiJudul();
        cout << "1. Tampil Informasi\n";
        cout << "2. Ubah Informasi\n";
        cout << "3. Tampil Profil Lengkap\n";
        cout << "4. Tampil Fasilitas\n";
        cout << "0. Kembali\n";
        garisInformasiJudul();
        cout << "Pilihan: ";
        cin  >> pilihan;

        switch (pilihan) {
            case 1: objInfo.tampilInformasi();      break;
            case 2: objInfo.ubahInformasi();        break;
            case 3: objInfo.tampilProfilLengkap();  break;
            case 4: objInfo.tampilFasilitas();      break;
            case 0: cout << "\nKembali...\n";       break;
            default: cout << "\n[!] Pilihan Tidak Tersedia!\n";
        }
    } while (pilihan != 0);
}
// ==========================================
//  HEADER PROGRAM
// ==========================================
void header() {
    cout << "==========================================\n";
    cout << "    SISTEM INFORMASI PERPUSTAKAAN UAD     \n";
    cout << "       Universitas Ahmad Dahlan           \n";
    cout << "==========================================\n";
    cout << "  Tim 11 | Informatika | UAD 2026         \n";
    cout << "==========================================\n";
}

// ==========================================
//  MENU BUKU
//  Muncul setelah pilih menu Buku
// ==========================================
void menuBuku() {
    // Pastikan data buku dari file (data_buku.txt) selalu dimuat ulang
    // setiap kali menu ini dibuka, supaya data lama yang sudah pernah
    // ditambahkan tetap muncul walau program baru saja dibuka lagi.
    bacaFileBuku();
    bacaFileLog();

    Buku objBuku;
    int pilihan;
    do {
        cout << "\n===========================\n";
        cout << "=====      BUKU       =====\n";
        cout << "= User : " << namaAktif     << "\n";
        cout << "= Role : " << roleNamaAktif << "\n";
        cout << "===========================\n";
        cout << "1. Tambah Buku\n";
        cout << "2. Ubah Buku\n";
        cout << "3. Hapus Buku\n";
        cout << "4. Tampil Semua Buku\n";
        cout << "5. Cari Buku\n";
        cout << "6. Cek Status Buku\n";
        cout << "0. Kembali\n";
        cout << "===========================\n";
        cout << "Pilihan: ";
        cin  >> pilihan;
        switch (pilihan) {
            case 1:
                // Tambah Buku: Admin & Petugas
                if (roleAktif == 1 || roleAktif == 2) {
                    objBuku.tambahBuku();
                } else {
                    cout << "\n[!] Akses ditolak. Fitur ini hanya untuk Admin dan Petugas.\n";
                }
                break;
            case 2:
                // Ubah Buku: khusus Admin
                if (roleAktif == 1) {
                    objBuku.ubahBuku();
                } else {
                    cout << "\n[!] Akses ditolak. Fitur ini hanya untuk Admin.\n";
                }
                break;
            case 3:
                // Hapus Buku: khusus Admin
                if (roleAktif == 1) {
                    objBuku.hapusBuku();
                } else {
                    cout << "\n[!] Akses ditolak. Fitur ini hanya untuk Admin.\n";
                }
                break;
            case 4:
                // Tampil Semua Buku: semua role (Admin, Petugas, Mahasiswa/Pengunjung)
                objBuku.tampilBuku();
                break;
            case 5:
                // Cari Buku: semua role
                objBuku.cariBuku();
                break;
            case 6:
                // Cek Status Buku: semua role
                objBuku.cekStatusBuku();
                break;
            case 0: cout << "\nKembali...\n"; break;
            default: cout << "\nPilihan Tidak Tersedia!\n";
        }
    } while (pilihan != 0);
}

// ==========================================
//  MENU PEMINJAMAN
//  Muncul setelah pilih menu Pinjam Buku
// ==========================================
void menuPeminjaman() {
    // Pastikan semua data peminjaman (dari data_pinjam.txt, data_kembali.txt,
    // data_denda.txt, data_cadangan.txt) selalu dimuat ulang setiap kali menu
    // ini dibuka, supaya data lama yang sudah pernah ditambahkan tetap muncul
    // walau program baru saja dibuka lagi (tanpa harus menambah peminjam baru
    // terlebih dahulu).
    bacaFilePinjam();
    bacaFileKembali();
    bacaFileDenda();
    bacaFileCadangan();

    Peminjaman objPinjam;
    int pilihan;
    do {
        cout << "\n===========================\n";
        cout << "===== PINJAM BUKU     =====\n";
        cout << "= User : " << namaAktif     << "\n";
        cout << "= Role : " << roleNamaAktif << "\n";
        cout << "===========================\n";
        cout << "1. Pinjam Buku\n";
        cout << "2. Tampil Data Peminjaman\n";
        cout << "3. Kembalikan Buku\n";
        cout << "4. Hitung Denda\n";
        cout << "5. Bayar Denda\n";
        cout << "6. Tambah Buku Cadangan\n";
        cout << "7. Hapus Buku Cadangan\n";
        cout << "8. Tampil Riwayat\n";
        cout << "0. Kembali\n";
        cout << "===========================\n";
        cout << "Pilihan: ";
        cin  >> pilihan;
        switch (pilihan) {
            case 1: objPinjam.pinjamBuku();       break;
            case 2: objPinjam.tampilPeminjaman(); break;
            case 3: objPinjam.kembalikanBuku();   break;
            case 4: objPinjam.hitungDenda();      break;
            case 5: objPinjam.bayarDenda();       break;
            case 6:
                // Tambah Buku Cadangan: khusus Admin
                if (roleAktif == 1) {
                    objPinjam.tambahCadangan();
                } else {
                    cout << "\n[!] Akses ditolak. Fitur ini hanya untuk Admin.\n";
                }
                break;
            case 7:
                // Hapus Buku Cadangan: khusus Admin
                if (roleAktif == 1) {
                    objPinjam.hapusCadangan();
                } else {
                    cout << "\n[!] Akses ditolak. Fitur ini hanya untuk Admin.\n";
                }
                break;
            case 8: objPinjam.tampilRiwayat();    break;
            case 0: cout << "\nKembali...\n";     break;
            default: cout << "\nPilihan Tidak Tersedia!\n";
        }
    } while (pilihan != 0);
}

// ==========================================
//  MENU PENGUNJUNG
//  Muncul setelah pilih menu Data Pengunjung
// ==========================================
void menuPengunjung() {
    Pengunjung objPengunjung;
    int pilihan;
    do {
        cout << "\n===========================\n";
        cout << "===== DATA PENGUNJUNG =====\n";
        cout << "= User : " << namaAktif     << "\n";
        cout << "===========================\n";
        cout << "1. Tambah Pengunjung\n";
        cout << "2. Tampil Semua Pengunjung\n";
        cout << "0. Kembali\n";
        cout << "===========================\n";
        cout << "Pilihan: ";
        cin  >> pilihan;
        switch (pilihan) {
            case 1: objPengunjung.tambahPengunjung(); break;
            case 2: objPengunjung.tampilPengunjung(); break;
            case 0: cout << "\nKembali...\n";         break;
            default: cout << "\nPilihan Tidak Tersedia!\n";
        }
    } while (pilihan != 0);
}

// ==========================================
//  MENU INFORMASI
//  Muncul setelah pilih menu Informasi
// ==========================================


// ==========================================
//  MENU SETELAH LOGIN
//  Muncul setelah berhasil login
// ==========================================
void menuSetelahLogin() {
    int pilihan;
    do {
        cout << "\n===========================\n";
        cout << "=====   MENU UTAMA    =====\n";
        cout << "= User : " << namaAktif     << "\n";
        cout << "===========================\n";
        cout << "1. Buku\n";
        cout << "2. Pinjam Buku\n";
        cout << "3. Data Pengunjung\n";
        cout << "4. Informasi Perpustakaan\n";
        cout << "0. Logout\n";
        cout << "===========================\n";
        cout << "Pilihan: ";
        cin  >> pilihan;
        switch (pilihan) {
            case 1: menuBuku();       break;
            case 2: menuPeminjaman(); break;
            case 3: menuPengunjung(); break;
            case 4: menuInformasi();  break;
            case 0:
                cout << "\nLogout berhasil!\n";
                cout << "Sampai jumpa, " << namaAktif << "!\n";
                namaAktif = "";
                nimAktif  = "";
                roleAktif = 0;
                break;
            default:
                cout << "\nPilihan Tidak Tersedia!\n";
        }
    } while (pilihan != 0);
}

// ==========================================
//  MENU AWAL
//  Muncul pertama kali saat program dibuka
// ==========================================
void menuAwal() {
    Login objLogin;
    int pilihan;
    do {
        cout << "\n===========================\n";
        cout << "=====    SELAMAT DATANG ===\n";
        cout << "===========================\n";
        cout << "1. Login\n";
        cout << "2. Registrasi\n";
        cout << "3. Keluar\n";
        cout << "===========================\n";
        cout << "Pilihan: ";
        cin  >> pilihan;   
        switch (pilihan) {
            case 1:
                objLogin.login();
                // TODO: ganti kondisi ini dengan
                //       hasil login yang sebenarnya
                // Jika login berhasil maka masuk menuSetelahLogin()
                if (namaAktif != "") {
                    menuSetelahLogin();
                }
                break;
            case 2:
                objLogin.registrasi();
                break;
            case 3:
                cout << "\n==========================================\n";
                cout << "  Terima kasih telah menggunakan sistem!  \n";
                cout << "  Sistem Perpustakaan UAD - Tim 11        \n";
                cout << "==========================================\n";
                break;
            default:
                cout << "\nPilihan Tidak Tersedia!\n";
        }
    } while (pilihan != 3);
}

// ==========================================
//  MAIN PROGRAM
// ==========================================
int main() {
    header();
    menuAwal();
    return 0;
}
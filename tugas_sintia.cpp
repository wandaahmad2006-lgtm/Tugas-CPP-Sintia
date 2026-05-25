#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

// 1. STRUKTUR DATA BARU (BERBEDA TOTAL DARI SEMUA TEMAN)
struct ModelDataAkademik {
    string nomorIndukSiswa;
    string namaLengkapSiswa;
    float nilaiHarianTugas;
    float nilaiUjianTengah;
    float nilaiUjianAkhir;
};

// Nama file database menggunakan format pemisah tanda dan (&)
const string NAMA_FILE_DATABASE = "dokumen_sintia.txt";

// 2. FUNGSI HITUNG NILAI AKHIR (20% Tugas, 30% UTS, 50% UAS)
float hitungSkorAkademik(const ModelDataAkademik& mhs) {
    return (0.20f * mhs.nilaiHarianTugas) + (0.30f * mhs.nilaiUjianTengah) + (0.50f * mhs.nilaiUjianAkhir);
}

// 3. FUNGSI VALIDASI NIM GANDA (Struktur logika perulangan mundur / while loop)
bool cekValiditasIdentitas(const vector<ModelDataAkademik>& dataKelas, const string& nimCari) {
    if (dataKelas.empty()) return false;
    int idx = dataKelas.size() - 1;
    while (idx >= 0) {
        if (dataKelas[idx].nomorIndukSiswa == nimCari) {
            return true; // NIM ganda ditemukan
        }
        idx--;
    }
    return false; // Aman
}

// 4. FITUR 1: TAMBAH DATA MAHASISWA
void inputSiswaBaru(vector<ModelDataAkademik>& dataKelas) {
    ModelDataAkademik siswaBaru;
    cout << "\n=====================================\n";
    cout << "       REGISTRASI SISWA BARU         \n";
    cout << "=====================================\n";
    
    while (true) {
        cout << "Masukkan NIM  : ";
        cin >> siswaBaru.nomorIndukSiswa;
        if (cekValiditasIdentitas(dataKelas, siswaBaru.nomorIndukSiswa)) {
            cout << "[Sistem] Error: NIM tersebut sudah dikunci oleh data lain!\n";
        } else {
            break;
        }
    }
    
    cin.ignore(); 
    cout << "Masukkan Nama : ";
    getline(cin, siswaBaru.namaLengkapSiswa);
    
    while (true) {
        cout << "Nilai Tugas (0-100): ";
        cin >> siswaBaru.nilaiHarianTugas;
        if (siswaBaru.nilaiHarianTugas >= 0 && siswaBaru.nilaiHarianTugas <= 100) break;
        cout << "[Sistem] Batas nilai salah! Input rentang 0 s/d 100.\n";
    }
    
    while (true) {
        cout << "Nilai UTS (0-100)  : ";
        cin >> siswaBaru.nilaiUjianTengah;
        if (siswaBaru.nilaiUjianTengah >= 0 && siswaBaru.nilaiUjianTengah <= 100) break;
        cout << "[Sistem] Batas nilai salah! Input rentang 0 s/d 100.\n";
    }
    
    while (true) {
        cout << "Nilai UAS (0-100)  : ";
        cin >> siswaBaru.nilaiUjianAkhir;
        if (siswaBaru.nilaiUjianAkhir >= 0 && siswaBaru.nilaiUjianAkhir <= 100) break;
        cout << "[Sistem] Batas nilai salah! Input rentang 0 s/d 100.\n";
    }
    
    dataKelas.push_back(siswaBaru);
    cout << "\n[Sukses] Berkas mahasiswa berhasil terekam ke RAM.\n";
}

// 5. FITUR 2: TAMPILKAN SEMUA DATA (TABEL RAPI)
void rilisTabelAkademik(const vector<ModelDataAkademik>& dataKelas) {
    cout << "\n===========================================================================\n";
    cout << "                      TABEL LAPORAN AKADEMIK KELAS                         \n";
    cout << "===========================================================================\n";
    
    if (dataKelas.empty()) {
        cout << "              [Sistem] Data kosong. Belum ada rekaman tersimpan.           \n";
        cout << "===========================================================================\n";
        return;
    }
    
    cout << left << setw(15) << "NIM" 
         << setw(25) << "Nama Mahasiswa" 
         << right << setw(8) << "Tugas" 
         << setw(7) << "UTS" 
         << setw(7) << "UAS" 
         << setw(13) << "Nilai Akhir" << endl;
    cout << "---------------------------------------------------------------------------\n";
    
    for (size_t i = 0; i < dataKelas.size(); ++i) {
        cout << left << setw(15) << dataKelas[i].nomorIndukSiswa 
             << setw(25) << dataKelas[i].namaLengkapSiswa 
             << right << setw(8) << fixed << setprecision(2) << dataKelas[i].nilaiHarianTugas 
             << setw(7) << dataKelas[i].nilaiUjianTengah 
             << setw(7) << dataKelas[i].nilaiUjianAkhir 
             << setw(13) << hitungSkorAkademik(dataKelas[i]) << endl;
    }
    cout << "===========================================================================\n";
}

// 6. FITUR 3: CARI DATA BERDASARKAN NIM
void cariInformasiSiswa(const vector<ModelDataAkademik>& dataKelas) {
    cout << "\n=== PANEL PENCARIAN MAHASISWA ===\n";
    if (dataKelas.empty()) {
        cout << "Sistem kosong. Tidak ada data untuk dicari.\n";
        return;
    }
    
    string keywordNim;
    cout << "Masukkan NIM yang ingin dicari: ";
    cin >> keywordNim;
    
    for (size_t i = 0; i < dataKelas.size(); ++i) {
        if (dataKelas[i].nomorIndukSiswa == keywordNim) {
            cout << "\n[Data Ditemukan]\n";
            cout << "NIM         : " << dataKelas[i].nomorIndukSiswa << endl;
            cout << "Nama        : " << dataKelas[i].namaLengkapSiswa << endl;
            cout << "Nilai Tugas : " << dataKelas[i].nilaiHarianTugas << endl;
            cout << "Nilai UTS   : " << dataKelas[i].nilaiUjianTengah << endl;
            cout << "Nilai UAS   : " << dataKelas[i].nilaiUjianAkhir << endl;
            cout << "Nilai Akhir : " << fixed << setprecision(2) << hitungSkorAkademik(dataKelas[i]) << endl;
            return;
        }
    }
    cout << "Pesan: Tidak ditemukan\n";
}

// 7. FITUR 4: HAPUS DATA BERDASARKAN NIM
void hapusInformasiSiswa(vector<ModelDataAkademik>& dataKelas) {
    cout << "\n=== PANEL DELETION DATA MAHASISWA ===\n";
    if (dataKelas.empty()) {
        cout << "Sistem kosong. Tidak ada data yang bisa dihapus.\n";
        return;
    }
    
    string targetNim;
    cout << "Masukkan NIM yang akan dieliminasi: ";
    cin >> targetNim;
    
    for (size_t i = 0; i < dataKelas.size(); ++i) {
        if (dataKelas[i].nomorIndukSiswa == targetNim) {
            dataKelas.erase(dataKelas.begin() + i);
            cout << "[Sukses] Berkas mahasiswa berhasil dieliminasi dari sistem.\n";
            return;
        }
    }
    cout << "[Error] Identitas NIM tidak cocok. Gagal menghapus.\n";
}

// 8. FITUR 5: HITUNG RATA-RATA NILAI AKHIR KELAS
void hitungRataRataKelas(const vector<ModelDataAkademik>& dataKelas) {
    cout << "\n=== ANALISIS STATISTIK NILAI ===\n";
    if (dataKelas.empty()) {
        cout << "Belum ada nilai mahasiswa di memori.\n";
        return;
    }
    
    float akumulasiSkor = 0;
    for (size_t i = 0; i < dataKelas.size(); ++i) {
        akumulasiSkor += hitungSkorAkademik(dataKelas[i]);
    }
    
    float hasilRerata = akumulasiSkor / dataKelas.size();
    cout << "Total Sampel Kelas  : " << dataKelas.size() << " mahasiswa\n";
    cout << "Rerata Nilai Akhir  : " << fixed << setprecision(2) << hasilRerata << endl;
}

// 9. FITUR 6: SIMPAN DATA KE FILE TEKS (Format khusus memakai '&')
void eksporKeBerkasSistem(const vector<ModelDataAkademik>& dataKelas) {
    ofstream fileOutput(NAMA_FILE_DATABASE.c_str());
    if (!fileOutput.is_open()) {
        cout << "[Gagal] Penulisan arsip ke hardisk ditolak oleh sistem.\n";
        return;
    }
    
    for (size_t i = 0; i < dataKelas.size(); ++i) {
        fileOutput << dataKelas[i].nomorIndukSiswa << "&" 
                   << dataKelas[i].namaLengkapSiswa << "&" 
                   << dataKelas[i].nilaiHarianTugas << "&" 
                   << dataKelas[i].nilaiUjianTengah << "&" 
                   << dataKelas[i].nilaiUjianAkhir << "\n";
    }
    
    fileOutput.close();
    cout << "[Sukses] Semua data aman terduplikasi ke file '" << NAMA_FILE_DATABASE << "'.\n";
}

// 10. FITUR 7: MUAT DATA DARI FILE TEKS
void imporDariBerkasSistem(vector<ModelDataAkademik>& dataKelas, bool statusBoot = false) {
    ifstream fileInput(NAMA_FILE_DATABASE.c_str());
    
    // DATA DEFAULT UTAMA KHUSUS SINTIA LASAHARU
    if (!fileInput.is_open()) {
        if (statusBoot) {
            ModelDataAkademik mhsSintia;
            mhsSintia.nomorIndukSiswa = "F401125016";
            mhsSintia.namaLengkapSiswa = "Sintia lasaharu";
            mhsSintia.nilaiHarianTugas = 90.0f; // Tugas Sintia
            mhsSintia.nilaiUjianTengah = 80.0f; // UTS Sintia
            mhsSintia.nilaiUjianAkhir = 95.0f;  // UAS Sintia
            dataKelas.push_back(mhsSintia);
        }
        return;
    }
    
    dataKelas.clear(); 
    string teksPerBaris;
    
    while (getline(fileInput, teksPerBaris)) {
        if (teksPerBaris.empty()) continue;
        
        stringstream streamKalimat(teksPerBaris);
        ModelDataAkademik mhs;
        string t, u, a;
        
        // Memecah baris teks berdasarkan karakter tanda dan (&)
        getline(streamKalimat, mhs.nomorIndukSiswa, '&');
        getline(streamKalimat, mhs.namaLengkapSiswa, '&');
        getline(streamKalimat, t, '&');
        getline(streamKalimat, u, '&');
        getline(streamKalimat, a, '&');
        
        stringstream ts(t), us(u), as(a);
        if (ts >> mhs.nilaiHarianTugas && us >> mhs.nilaiUjianTengah && as >> mhs.nilaiUjianAkhir) {
            dataKelas.push_back(mhs);
        }
    }
    fileInput.close();
    if (!statusBoot) {
        cout << "[Sistem] Sinkronisasi data sukses. Memperbarui " << dataKelas.size() << " record.\n";
    }
}

// 11. STRUKTUR MENU UTAMA INTERAKTIF
int main() {
    vector<ModelDataAkademik> tabelSiswaSintia;
    int opsiNavigasi;
    
    // Memuat data otomatis saat pertama dijalankan
    imporDariBerkasSistem(tabelSiswaSintia, true);
    
    do {
        cout << "\n=====================================\n";
        cout << "      KONSOL SISTEM AKADEMIK DATA    \n";
        cout << "=====================================\n";
        cout << "1. Masukkan Berkas Siswa Baru\n";
        cout << "2. Tampilkan Format Tabel Utama\n";
        cout << "3. Cari Informasi via NIM\n";
        cout << "4. Hapus Rekord via NIM\n";
        cout << "5. Tampilkan Rataan Nilai Kelas\n";
        cout << "6. Backup Data ke Memori Eksternal\n";
        cout << "7. Sinkronisasi Ulang dari File\n";
        cout << "8. Keluar Sistem Konsol\n";
        cout << "-------------------------------------\n";
        cout << "Masukkan Pilihan Anda (1-8): ";
        
        if (!(cin >> opsiNavigasi)) {
            cout << "[Sistem] Format salah! Gunakan angka.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        
        switch (opsiNavigasi) {
            case 1: inputSiswaBaru(tabelSiswaSintia); break;
            case 2: rilisTabelAkademik(tabelSiswaSintia); break;
            case 3: cariInformasiSiswa(tabelSiswaSintia); break;
            case 4:    hapusInformasiSiswa(tabelSiswaSintia); break;
            case 5: hitungRataRataKelas(tabelSiswaSintia); break;
            case 6: eksporKeBerkasSistem(tabelSiswaSintia); break;
            case 7: imporDariBerkasSistem(tabelSiswaSintia, false); break;
            case 8: cout << "\n[Selesai] Konsol ditutup. Sukses selalu Sintia!\n"; break;
            default: cout << "[Sistem] Opsi tidak sah! Masukkan rentang 1-8.\n";
        }
    } while (opsiNavigasi != 8);
    
    return 0;
}

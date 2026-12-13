# Sistem Manajemen Bank Sampah

Program konsol C++ untuk mencatat nasabah, setoran sampah, dan penarikan saldo pada bank sampah.

Proyek UAS mata kuliah **Dasar Komputer dan Pemrograman (C++)**, Pendidikan Teknik Elektro, FPTI, Universitas Pendidikan Indonesia, 2026.
Tema 3: Sistem Manajemen Sampah dan Bank Sampah (SDGs 11 dan 12).

## Kelompok 6 (Kelas B)

| Nama | NIM |
|---|---|
| Naufal Fadhlul Aziz | 2606266 |
| Karima Zahra | 2605460 |
| Aghniya Nur Latifa | 2601486 |
| Rizqi Tegar Wibowo | 2602320 |

Dosen pengampu: Dr. Siscka Elvyanti, M.T.

## Fitur

1. **Data Nasabah**: tampilkan, tambah (ID otomatis N001, N002, ...), ubah nama, aktifkan/nonaktifkan
2. **Setoran Sampah**: nilai = berat × harga per kg, ditambah bonus berlapis
3. **Penarikan Saldo**: minimal Rp5.000 dan tidak boleh melebihi saldo
4. **Cari / Filter**: berdasarkan ID, nama, level, rentang saldo, dan jenis sampah
5. **Peringkat / Laporan**: bubble sort berdasarkan saldo atau total berat, serta statistik
6. **Riwayat Transaksi**: semua riwayat atau per nasabah
7. **Simpan / Baca Data**: data tersimpan otomatis ke file setiap ada perubahan

### Harga sampah per kg

| Jenis | Harga |
|---|---|
| Plastik | Rp3.000 |
| Kertas | Rp2.000 |
| Logam | Rp8.000 |
| Kaca | Rp1.500 |
| Organik | Rp500 |

### Aturan bonus

- Setoran ≥ 10 kg: bonus +10%
- Level nasabah, dihitung dari total berat sebelum setoran:
  - Gold (≥ 100 kg): +5%
  - Silver (≥ 50 kg): +2%
  - Reguler: +0%

## Cara menjalankan

Butuh compiler g++ yang mendukung C++11 (misalnya MinGW-w64 di Windows).

```
g++ bank_sampah_uas.cpp -o bank_sampah_uas
.\bank_sampah_uas
```

Di Linux/macOS, jalankan dengan `./bank_sampah_uas`.

Jalankan program di folder yang sama dengan `nasabah.txt` dan `riwayat.txt` supaya data uji ikut terbaca. Kalau kedua file itu tidak ada, program tetap berjalan dengan data kosong dan akan membuat file baru saat data pertama disimpan.

## Format file data

Satu data per baris, dengan `|` sebagai pemisah kolom.

**nasabah.txt**: `id|nama|saldo|totalBerat|aktif`
```
N001|Siti Aminah|171600.00|57.00|1
```

**riwayat.txt**: `id|idNasabah|tipe|jenis|berat|nilai|hari`
```
1|N001|SETOR|0|12.00|39600.00|1
6|N002|TARIK|-1|0.00|20000.00|4
```

Keterangan kolom:
- `aktif`: 1 = aktif, 0 = nonaktif
- `jenis`: 0 = Plastik, 1 = Kertas, 2 = Logam, 3 = Kaca, 4 = Organik, -1 = penarikan

## Isi repositori

| File/folder | Isi |
|---|---|
| `bank_sampah_uas.cpp` | Kode program |
| `nasabah.txt`, `riwayat.txt` | Data uji awal (5 nasabah, 9 riwayat) |
| `flowchart/` | Flowchart alur utama, setoran, penarikan, dan bubble sort |
| Laporan dan PPT | Dokumen UAS |

## Penggunaan AI

Dalam pengerjaan proyek ini, kelompok menggunakan bantuan Claude Opus 5.5 (Anthropic). Rinciannya ada di Lampiran 5 laporan.

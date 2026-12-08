# FastTrack Logistics — Sistem Manajemen Logistik & Pengiriman Paket

**FastTrack Logistics** membantu admin gudang mengelola data paket, mengurutkan dan mencari paket, mengatur muatan manifest kurir, mencatat riwayat transaksi, menelusuri jaringan kantor cabang, menghitung rute terpendek beserta ongkos kirim, hingga merancang jalur distribusi utama antarkota.

---

## Link Video Presentasi & Live Demo

- **YouTube:** *(Tempelkan link video YouTube di sini — format judul: `UAS StrukturData_FastTrack Logistics_TidakNormal`)*

---

## Anggota Kelompok & Pembagian Tugas

| Peran | Nama | NIM | Tugas & Modul yang Dikerjakan |
| :--- | :--- | :--- | :--- |
| **Ketua (Anggota 1)** | Wan Azzahra Putri Zalfi | 251401092 | Setup repository GitHub, integrasi seluruh modul (`main.cpp`), **Fitur 1** (Merge Sort daftar paket), dan **Fitur 4** (Manajemen manifest kurir menggunakan `std::vector`) |
| **Anggota 2** | Rizqa Faiza | 251401074 | **Fitur 2** (Master data paket dengan Hash Table / Double Hashing), **Fitur 4** (Riwayat transaksi pengiriman dengan Hash Table), dan penyusunan `README.md` |
| **Anggota 3** | Mella Vonia | 251401005 | Representasi **Graf** jaringan 10 cabang, **Fitur 5** (Penelusuran BFS & DFS), dan **Fitur 6** (Rute terpendek & ongkos kirim menggunakan algoritma Dijkstra) |
| **Anggota 4** | Naila Azzahra | 251401026 | **Fitur 3** (Pencarian paket berdasarkan nama/kategori/biaya), **Fitur 7** (Minimum Spanning Tree dengan algoritma Kruskal), dan kerangka menu utama |

---

## Struktur File Proyek

```text
.
├── main.cpp                 # Program utama, inisialisasi data, dan navigasi menu
├── tabelPaket.h             # Header struct barang dan class HashTable master paket
├── tabelPaket.cpp           # Implementasi Hash Table (Double Hashing) & data 20 paket awal
├── sorting.h                # Header fungsi pengurutan daftar paket
├── sorting.cpp              # Implementasi Merge Sort (Kategori, Biaya Termurah, Biaya Termahal)
├── searching.h              # Header fungsi pencarian paket
├── searching.cpp            # Implementasi pencarian berdasarkan nama, kategori, dan rentang biaya
├── manifest.h               # Header struct Transaksi dan fungsi manifest kurir
├── manifest.cpp             # Implementasi tambah, hapus, tampil, dan proses pengiriman manifest
├── riwayatTransaksi.h       # Header class RiwayatPengiriman (Hash Table)
├── riwayatTransaksi.cpp     # Implementasi penyimpanan & pencarian riwayat berdasarkan ID Transaksi
├── graph.h                  # Header class Graph jaringan cabang logistik
├── graph.cpp                # Implementasi Graph, BFS, DFS, dan Dijkstra
├── mst.h                    # Header fungsi Minimum Spanning Tree
├── mst.cpp                  # Implementasi algoritma Kruskal untuk jalur distribusi utama
└── README.md                # Dokumentasi proyek
```

---

## Cara Compile & Menjalankan Program

1. Buka terminal atau Command Prompt di dalam folder proyek.
2. Jalankan perintah berikut untuk melakukan kompilasi seluruh file sumber:

   ```bash
   g++ main.cpp tabelPaket.cpp sorting.cpp searching.cpp manifest.cpp riwayatTransaksi.cpp graph.cpp mst.cpp -o fasttrack.exe
   ```

3. Jalankan program yang telah dikompilasi:

   - **Windows (CMD / PowerShell):**
     ```bash
     fasttrack.exe
     ```
   - **Linux / macOS / Git Bash:**
     ```bash
     ./fasttrack.exe
     ```

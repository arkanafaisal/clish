# Audit Codebase `clish` terhadap Ketentuan Tugas (`README.md`)

Audit ini membandingkan seluruh kode di `repomix-output_3.xml` terhadap ketentuan tugas di `README.md` (termasuk rubrik 11 materi wajib untuk **Tema 9 — Tema Bebas** dan batas waktu **Rabu, 23 Desember 2026 pukul 23.59 WIB**).

---

## 1. Belum Diimplementasi (Materi & Fitur Wajib)

Saat ini ada **5 materi wajib** yang belum ada atau belum memenuhi standar minimal—total potensi kehilangan mencapai **26 dari 60 poin** di komponen Penerapan Materi:

| No | Materi Wajib | Bobot | Status Saat Ini | Yang Masih Kurang |
|----|--------------|------:|-----------------|-------------------|
| 1 | Data Type & Variable + Operators | 4 | Memenuhi | `int`, `float`, `char`, `const`, `#define`, dan semua jenis operator sudah ada |
| 2 | Conditional | 5 | **50% (-2,5)** | `if-else` dan *nested if* sudah ada, tetapi **belum ada `switch-case` sama sekali** |
| 3 | Loop | 5 | **50% (-2,5)** | `for`, `while`, dan *nested loop* sudah ada, tetapi **belum ada `do-while` sama sekali** |
| 4 | Array & Multidimensional Array | 6 | Memenuhi | Ada array 1D (`owned_rods`, `bait_stock`) dan 2D (`inventory`, `screen_buf`, sprite) |
| 5 | Function & Procedure | 6 | Memenuhi | Banyak fungsi ber-return dan prosedur `void` berparameter |
| 6 | Pointers | 6 | **50% (-3)** | *Pass by reference* dan pointer ke struct sudah ada, tetapi **belum ada `malloc`/`calloc` dan `free`** |
| 7 | String | 5 | Memenuhi | Memakai `strcmp`, `strlen`, `strcspn`, `memset`, serta `fgets` |
| 8 | Struct | 5 | Memenuhi | `UserState`, `RodDef`, `BaitDef`, `BiomeDef`, `CatchDef`, `CatchLog` |
| 9 | Linked List (Single / Doubly / Circular) | 12 | **0% (-12)** | **Belum ada sama sekali** (harus ada *insert*, *delete*, *search*, *display*, serta maju–mundur jika Doubly atau berputar jika Circular) |
| 10 | Recursion | 6 | **0% (-6)** | **Belum ada sama sekali** (harus relevan dan benar-benar dipakai program, bukan contoh tempelan) |

### Rekomendasi Penerapan Paling Natural ke `clish`
- **Linked List + `malloc`/`free`:** Ubah `CatchLog` (atau buat daftar **Locked/Favorite Fish** / **Catch History** yang sudah dicatat di `note.md`) menjadi **Doubly Linked List** dengan operasi *insert*, *delete*, *search*, *display*, navigasi `prev`/`next`, dan `free` bersih sebelum program keluar.
- **Recursion:** Gunakan fungsi rekursif untuk menelusuri linked list tersebut (misalnya menghitung total nilai/jumlah tangkapan secara rekursif, pencarian rekursif, atau `free` list secara rekursif) atau *sorting* rekursif (*merge/quick sort*) pada tampilan inventory.
- **`switch-case`:** Ganti rangkaian `if / else if (modal == ...)` di `render_frame()` (`src/render/render.c`) menjadi `switch (modal)`.
- **`do-while`:** Ubah loop utama `while (1)` di `main.c` menjadi `do { ... } while (running);`.

---

## 2. Tidak Sesuai Ketentuan (Yang Dilarang / Berisiko Kena Potongan)

Secara umum kode **bersih dari pelanggaran berat**: hanya memakai standard library C (`stdio.h`, `stdlib.h`, `string.h`, `time.h`), tidak memakai C++ maupun `conio.h`, dan `system("cls")` secara eksplisit diperbolehkan di FAQ. Namun ada dua hal yang bersinggungan dengan larangan/aturan umum:

- **Variabel global *mutable* (`src/render/render.c`):** `char screen_buf[SCREEN_ROWS][SCREEN_COLS + 1];` dideklarasikan global tanpa `static`. Ketentuan Umum #8 meminta menghindari variabel global berlebihan—ubah menjadi `static` (atau jadikan struct/variabel lokal di `render_frame`) agar aman; tabel katalog `const` tetap aman karena *read-only*.
- **Potensi gagal kompilasi jika tanpa `Makefile`:** Di FAQ tertulis pengujian standar memakai `gcc`. Karena seluruh header di-include tanpa nama folder (`#include "rod.h"`, bukan `#include "rod/rod.h"`), proyek ini bergantung pada 10 flag `-Isrc/...` di `Makefile`. Jika asisten mengompilasi langsung tanpa membaca `Makefile` (misal `gcc main.c src/*/*.c -o program`), kompilasi akan langsung gagal dan berisiko kena sanksi "gagal dikompilasi".

---

## 3. Kurang Tepat Implementasinya (Bug Logika & Validasi Input)

Beberapa bug dan celah validasi berikut bisa membuat program salah hitung atau *crash* saat diuji:

- **Exploit batas AFK (`MAX_ELAPSED_MS`) di `src/calculate/calculate.c`:** Saat `elapsed_ms > 300000`, `elapsed_ms` dibatasi 5 menit, tetapi `*last_time_ms` hanya ditambah `catch_count * delay_ms` (~5 menit), tidak dimajukan mendekati `now_ms`. Jika pemain menunggu 15 menit lalu mengetik `fish` 3 kali berturut-turut, ia tetap mendapat 3×5 menit. Seharusnya ketika `elapsed_ms` terkena *cap*, `*last_time_ms` disetel ke `now_ms - (elapsed_ms % (unsigned int)delay_ms)`.
- **Integer overflow pada `now_ms()` di `main.c`:** `(unsigned int)time(NULL) * 1000` langsung *overflow* pada 32-bit `unsigned int` (epoch 2026 ~1,79 miliar × 1000 melebihi batas `4,29 × 10^9`). Jika nilai melewati batas *wrap-around*, kondisi `now_ms <= *last_time_ms` akan mengembalikan `0` terus-menerus. Gunakan `unsigned long long` atau hitung selisih detik dengan `time_t` / `difftime`.
- **Perintah multi-kata & tanda kutip gagal di `src/command/command.c`:** `sscanf(input, "%31s %31s %63s %d", ...)` memotong argumen di setiap spasi dan tidak menghapus tanda kutip `"`. Padahal pesan bantuannya sendiri menyuruh `buy rod "<name>"` dan modal Biome menampilkan nama `"deep sea"`, `"frozen sea"`, `"lava sea"`, `"abyss sea"`. Mengetik `use biome deep sea` atau `buy rod "carbon rod"` langsung ditolak.
- **Signed integer overflow di `command_buy_bait()` (`src/command/command.c`):** `bait->price * qty` dihitung sebagai `int` sebelum di-cast ke `unsigned int`. Input seperti `buy bait leviathan 5000000` memicu *overflow* dan berpotensi membuat biaya jadi kecil/nol. Cek batas maksimum `qty` atau hitung dengan `unsigned long long`.
- **Rawan *crash* (*out-of-bounds*) saat memuat `save.txt` (`src/save/save.c`):** `load_user()` tidak memvalidasi rentang `equipped_rod`, `equipped_bait`, `current_biome`, maupun nilai negatif pada `bait_stock`/`inventory`. Jika `save.txt` rusak atau angka di luar rentang, `ROD_SPRITE[user->equipped_rod]` di `render.c` akan mengakses memori ilegal (*segfault*).
- **Sisa input > 127 karakter di `main.c`:** Jika pengguna memasukkan baris lebih panjang dari `input[128]`, sisa karakter tertinggal di `stdin` dan langsung dieksekusi sebagai perintah pada iterasi berikutnya.
- **UI tidak konsisten saat stok bait habis (`src/render/render.c`):** Di `calculate.c`, jika stok bait 0, perhitungan otomatis *fallback* ke `BAIT_NONE` (`x1`), tetapi panel EQUIPMENT di `render.c` tetap menampilkan nama bait dan `Size : x2` (bukan `x1` atau kembali ke `none`).
- **Inventory terpotong di 22 entri (`src/render/render.c`):** Loop dibatasi `inv_shown < 22` tanpa pagination, sehingga ikan ke-23 dst. tidak terlihat sama sekali (sesuai catatan `inventory page` di `note.md`).
- **Portabilitas `system("cls")` (`main.c`):** Hanya jalan di Windows; di Linux/macOS muncul pesan `cls: not found` setiap frame. Bungkus dengan `#ifdef _WIN32 system("cls"); #else system("clear"); #endif`.

---

## 4. Kurang Rapih & Sulit Di-Infer

- **Hampir tidak ada komentar kode:** Ketentuan Umum #7 dan komponen Kualitas Kode (10%) mewajibkan komentar singkat pada bagian penting. Saat ini `main.c`, `command.c`, `render.c`, `calculate.c`, `save.c`, `user.c`, `rod.c`, `biome.c`, dan `sprite.c` sama sekali tanpa komentar penjelasan fungsi/logika.
- **Compiler warning `-Wunused-parameter`:** Di `src/render/render.c`, parameter `status_msg` pada `draw_base_layout()` tidak pernah dipakai (pencetakan dilakukan di `render_frame()`), sehingga memicu *warning* saat dikompilasi dengan `-Wall -Wextra`.
- **Return value `fscanf()` diabaikan (`src/save/save.c`):** Beberapa pemanggilan `fscanf` tidak memeriksa hasil bacaan, sehingga gagal baca tidak terdeteksi dan memicu warning `-Wunused-result` di beberapa konfigurasi GCC.
- **Banyak *magic numbers* di `src/render/render.c`:** Koordinat dan ukuran panel (`27`, `62`, `15`, `59`, `29`, `14`, `22`, `11`, `86`) ditulis mentah tanpa konstanta `#define` atau komentar layout, sehingga sulit di-infer tanpa membuka `layout.md`.
- **Helper internal tanpa `static`:** Fungsi internal seperti `buf_*`, `draw_*` (`render.c`), serta `find_id`, `command_sell`, `command_buy_*`, `command_equip` (`command.c`) tidak diberi `static`, padahal tidak dideklarasikan di `.h`.
- **Duplikasi konstanta string:** `rarity_names[RARITY_COUNT]` didefinisikan ulang di dua fungsi berbeda di `render.c` (sebaiknya satu `extern const char *RARITY_NAME[RARITY_COUNT]` di `catch.c`/`catch.h`, konsisten dengan `SIZE_NAME` di `bait.c`).
- **Inkonsistensi tipe `int` vs `unsigned int`:** `user->coins` memakai `unsigned int`, sedangkan `RodDef.price`, `BaitDef.price`, dan `total_catches` memakai `int`, menghasilkan banyak *casting* manual di `command.c` dan `calculate.c`.
- **File draft & *line endings* tidak seragam:** `context.md` sudah tidak sinkron dengan struktur kode saat ini (masih menyebut `data/` dan `game.c`), dan ada campuran CRLF (`bait`, `biome`, `catch`, `rod`) dengan LF (`main.c`, `render`, `command`, dll.). Bersihkan file draft sebelum di-zip.

---

## 5. Kurang Modular

- **Ketergantungan terbalik (`calculate` bergantung ke `render`):** `src/calculate/calculate.h` meng-`#include "render.h"` hanya untuk memakai struct `CatchLog`. Modul logika/perhitungan seharusnya tidak bergantung pada modul UI/rendering—pindahkan `CatchLog` (dan nanti struktur Linked List-nya) ke modul domain sendiri seperti `src/log/` atau `src/history/`.
- **Logika bisnis bercampur dengan parsing CLI di `src/command/command.c`:** `command.c` langsung menghitung harga jual, memodifikasi `user->inventory`, mengurangi `user->coins`, dan mengisi `owned_rods`/`bait_stock`. Lebih modular jika mutasi state pemain berada di `src/user/user.c` (misal `user_sell_fish()`, `user_buy_rod()`, `user_buy_bait()`, `user_equip_*()`), sementara `command.c` hanya mem-parsing teks input dan memformat `status_msg`.
- **Fungsi terlalu besar:** `draw_base_layout()` (~110 baris di `render.c`) menggambar 5 panel sekaligus (Equipment, Inventory, Biome, Logs, Command bar) dan sebaiknya dipecah menjadi satu fungsi `static` per panel.
- **Dead code:** `get_highest_unlocked_biome()` di `src/biome/biome.c` didefinisikan tetapi tidak pernah dipanggil di seluruh codebase.
- **Include path terlalu bergantung pada flag `-I`:** Jika header di-include dengan path relatif terhadap `src/` (misal `#include "rod/rod.h"`), cukup satu flag `-Isrc` alih-alih 10 flag `-Isrc/...`.

---

## 6. Ketentuan Tugas Lainnya (Administrasi & Laporan)

- **Deadline ketat:** Rabu, **23 Desember 2026 pukul 23.59 WIB** (keterlambatan langsung bernilai **0**).
- **Format & penamaan file pengumpulan di Google Classroom:**
  - Source code (multi-file digabung ke `.zip`): `NIM_NamaLengkap_Responsi2.zip` (sertakan `Makefile` dan pastikan tidak ada file `.exe` / `save.txt` sisa testing yang mengganggu).
  - Laporan (menggunakan template `.docx` dari Classroom, diekspor ke PDF): `NIM_NamaLengkap_Responsi2.pdf`.
- **9 bagian wajib laporan (15% nilai):**
  1. Cover (judul program, nama, NIM)
  2. Pendahuluan (latar belakang dan tujuan program)
  3. Deskripsi Program (gambaran umum dan daftar fitur)
  4. Alur Program (flowchart atau diagram alur menu utama)
  5. Struktur Data (penjelasan struct dan linked list yang digunakan)
  6. **Tabel Pemetaan Materi** (materi, nama fungsi, tangkapan layar kode, penjelasan singkat—wajib lengkap agar tidak ada materi yang terlewat dinilai)
  7. Penjelasan Kode (fungsi-fungsi penting saja, bukan menyalin seluruh kode)
  8. Hasil Running Program (*screenshot* setiap fitur beserta keterangannya)
  9. Kesimpulan (ringkasan dan kendala yang dihadapi)
- **Sinkronisasi kode & laporan:** Pastikan seluruh kode (termasuk Linked List, Recursion, `switch-case`, `do-while`, `malloc`/`free`, dan komentar) sudah final **sebelum** mengambil *screenshot* untuk laporan, karena kode yang dikumpulkan harus versi yang sama persis dengan laporan.
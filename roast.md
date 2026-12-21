# Roast & Audit Codebase `clish` (v2 — Post-Refactor)

> **Konteks:** Perbandingan codebase terbaru (`repomix-output_4.xml`) terhadap `README.md` (Responsi 2), klaim di `breakdown.md`, serta **best practice standar industri bahasa C**.
> **Sisa waktu menuju deadline (Rabu, 23 Des 2026 23.59 WIB):** ~2 hari.

Progress dari audit sebelumnya **jauh lebih bagus** — `switch-case`, `do-while`, `malloc`/`free`, Single Linked List, rekursi, pemisahan modul `log`/`inventory`/`user`, validasi `save.txt`, dan `#include "modul/modul.h"` dengan `-Isrc` tunggal sudah masuk. **Tapi jangan lega dulu:** masih ada **poin materi yang bolong**, **bug baru hasil refactor**, dan **banyak kebiasaan non-standar C** yang bakal bikin senior C developer geleng-geleng.

---

## 1. Miss Ketentuan Tugas (`README.md`) & Cek Klaim `breakdown.md`

### A. Poin Materi yang Masih Terancam Dipotong (Potensi Hilang 6–10+ Poin)

| Materi / Ketentuan | Bobot | Status | Roast / Masalah Nyata |
|---|---:|---|---|
| **Linked List (`src/log/log.c`)** | **12%** | **50% (-6 poin!)** | `README.md` eksplisit mensyaratkan 4 operasi: **insert, delete, search, dan display**. Di `log.c` cuma ada `insert`, `display` (di `render.c`), dan *implicit tail trim* / `clear`. **Tidak ada `search` sama sekali** (bahkan `breakdown.md` mengakuinya sendiri!), dan tidak ada fungsi `delete` node spesifik berdasarkan kriteria/ID. Di rubrik, kurang dari standar minimal langsung jatuh ke **50%**. |
| **Komentar Kode (Kualitas Kode)** | **10%** | **Kena potong** | Ketentuan Umum #7 & rubrik Kualitas Kode mewajibkan komentar singkat pada bagian penting. Saat ini seluruh file logika (`main.c`, `command.c`, `render.c`, `calculate.c`, `inventory.c`, `log.c`, `user.c`, `save.c`, `rod.c`, `biome.c`, `sprite.c`) **0 komentar fungsi/logika**. Menulis *"belum ditambahkan sesuai preferensi"* di `breakdown.md` tidak menggugurkan rubrik penilaian. |
| **Variabel Global Berlebihan** | Ketentuan Umum #8 | **Masih nyangkut** | `char screen_buf[SCREEN_ROWS][SCREEN_COLS + 1];` di `src/render/render.c` **masih dideklarasikan global non-`static`** (external linkage), padahal sudah masuk catatan roast pertama. |
| **Recursion (`src/log/log.c`)** | **6%** | **Sah, tapi tipis** | `catch_log_free_node()` memang valid dan dipakai nyata. Namun secara rubrik sekaligus *engineering*, rekursif untuk `free` saja terasa "asal memenuhi syarat". Jika kamu menambahkan `catch_log_search()` secara rekursif (atau hitung statistik log secara rekursif), kamu **sekaligus menutup bolong `search` Linked List dan memperkuat bukti Recursion**. |

### B. Klaim di `breakdown.md` yang Perlu Diluruskan
- `breakdown.md` mengklaim *"hanya ada 1 variabel global mutable (`screen_buf`)"*, tapi karena tanpa `static`, simbol itu terbuka ke seluruh program (external linkage).
- `breakdown.md` mengklaim validasi input di `command.c` dan `save.c` sudah ketat & anti-crash — faktanya masih ada celah bypass token dan risiko *division by zero* / *signed overflow* (lihat Section 2).
- `breakdown.md` menulis contoh perintah `gcc` dengan `-o main.exe`. Kalau laporan/pengujian asisten dijalankan di Linux/macOS, format nama output `.exe` terlihat kurang profesional (cukup `-o clish`).

---

## 2. Bug Logika, Visual & Undefined Behavior (UB) yang Baru / Belum Beres

### Bug Kritis & Visual Nyata
1. **Border bawah Modal Inventory ketimpa teks (`src/render/render.c` — `draw_modal_inventory`)**
   - `h = 15`, sehingga `buf_draw_box(x, y, 64, 15)` menggambar border bawah (`+---+`) di baris `y + 14`.
   - Lalu dua baris terakhir fungsi melakukan:
     ```c
     buf_draw_hline(x + 1, y + 13, w - 2, '-');
     buf_put_text(x + 2, y + 14, "prev | next | sell <fish> [size] | close", w - 4);
     ```
   - Baris footer **menimpa garis border bawah kotak**! Seharusnya `h = 16` (sama seperti `draw_modal_store_biome`).
2. **Fitur `inventory` / `inv` "gaib" dari UI (`src/render/render.c`)**
   - `draw_panel_command()` dan `draw_modal_help()` **sama sekali tidak mencantumkan perintah `inventory` / `inv`**. Asisten yang mencoba program lewat `help` tidak akan pernah tahu ada fitur pagination inventory!
3. **Cooldown pecahan (`1.3s`, `2.2s`, `3.2s`, dst.) rusak oleh resolusi `time(NULL)` + sisa waktu dibuang (`main.c` & `src/calculate/calculate.c`)**
   - `now_ms()` mengembalikan kelipatan `1000 ms` (`time(NULL)` hanya beresolusi 1 detik).
   - Di `calculate_count_catches()`, baris `*last_time_ms = now_ms;` **membuang sisa waktu (`elapsed_ms % delay_ms`)**.
   - Dampaknya brutal: dengan **Abyssal Rod** (`delay_ms = 1300`), di detik ke-1 (`1000ms`) gagal, baru sukses di detik ke-2 (`2000ms`), lalu sisa `700ms` hangus—**efektifnya cooldown jadi 2.0 detik, bukan 1.3 detik!** Dengan **Bamboo Rod** (`8.0s`), kalau tunggu 15 detik lalu `fish`, 7 detik sisanya lenyap.
   - Seharusnya: hanya reset `*last_time_ms = now_ms` saat `elapsed_ms >= MAX_ELAPSED_MS` (kena cap AFK); selain itu majukan `*last_time_ms += (unsigned int)catch_count * (unsigned int)delay_ms;`.
4. **Division by Zero (Crash `SIGFPE`) di `user_buy_bait()` (`src/user/user.c`)**
   - `unsigned int max_can_buy = user->coins / (unsigned int)bait->price;`
   - Jika suatu saat dipanggil dengan `bait_id == BAIT_NONE` atau `bait_id` di luar rentang (yang oleh `bait_get()` di-fallback ke `BAIT_NONE` dengan `price == 0`), program langsung **crash pembagian dengan nol**. Fungsi publik tidak boleh hanya berharap pemanggilnya (`command.c`) sudah menyaring.
5. **Signed Integer Overflow (Undefined Behavior) di `src/inventory/inventory.c`**
   - Di `inv_sell_all`, `inv_sell_fish`, dan `inv_sell_fish_size`:
     ```c
     int each = (int)(CATCH_CATALOG[c].base_value * SIZE_PRICE_MULT[s]);
     total_earned += (unsigned int)(qty * each);
     ```
   - `qty * each` dikalikan sebagai **signed `int`** sebelum di-cast! Untuk Leviathan Titan (`each = 54800`), jika `qty >= 39188`, `qty * each` melewati `INT_MAX` → **UB**. Juga belum ada proteksi *saturation* pada `user->coins += total_earned;` terhadap `UINT_MAX`.
6. **Parser CLI `sscanf` masih gampang dibypass dengan input sampah (`src/command/command.c`)**
   - `sscanf(input, "%31s %31s %63s %d", cmd, type, name, &qty)` diam-diam mengabaikan token trailing yang gagal cocok `%d`:
     - `buy rod bamboo sampah123` → `"sampah123"` gagal parse ke `%d`, jadi `parsed == 3` → **berhasil beli rod!**
     - `use biome deep apasaja` → `parsed == 3`, `name = "deep"` → **berhasil pindah ke `deep sea`!**
     - `sell carp small ngawur` → `parsed == 3` → **berhasil jual!**
     - `buy bait worm 10abc` → `qty` terbaca `10`, `"abc"` diabaikan → **berhasil beli 10 worm!**
   - Ini kebalikan dari validasi ketat yang diklaim di `breakdown.md`.
7. **Inkonsistensi antar-field di `load_user()` (`src/save/save.c`)**
   - `equipped_rod` dicek rentangnya, tapi **tidak dicek apakah `owned_rods[equipped_rod] == 1`**.
   - `current_biome` dicek rentangnya, tapi **tidak dicek apakah `is_biome_unlocked(current_biome, total_catches)`**.
   - `rod owned` berisi `0, 0, 0, 0, 0, 0, 0` lolos validasi (semua 0/1) sehingga pemain kehilangan `ROD_BAMBOO`.
   - `bait_stock[BAIT_NONE]` bisa diset > 0 di `save.txt` dan lolos.
   - `sscanf(buf, "%u", &val)` tidak mendeteksi overflow jika angka di `save.txt` melebihi `UINT_MAX` (di C, numeric overflow di `*scanf` adalah **UB** — standar industri memakai `strtoul` + `errno == ERANGE`).
8. **UI Equipment bohong saat stok bait habis (`src/render/render.c`)**
   - Jika `equipped_bait != BAIT_NONE` namun `bait_stock == 0`, `calculate.c` diam-diam jatuh ke `BAIT_NONE` (`x1`), tetapi panel EQUIPMENT tetap menampilkan `Size : x2` (atau `x30`). Selain itu, untuk `BAIT_NONE`, tulisan `Stock: 0` membingungkan (seharusnya `-` atau disembunyikan).
9. **Keluar (`q`/`quit`/`exit`) langsung buang progres tanpa auto-save atau peringatan (`main.c` / `command.c`)**
   - Pemain main lama lalu ketik `quit` tanpa `save` → seluruh tangkapan hilang diam-diam.

---

## 3. Roast Best Practice Standar Industri Bahasa C

Kalau kode ini masuk *code review* di proyek C produksi (embedded, systems, atau game engine C), ini daftar masalah yang langsung bikin PR ditolak:

### 1. Nol `static` Linkage — Polusi Global Symbol Namespace
- **Hampir tidak ada keyword `static` di seluruh repo.**
- Semua fungsi helper privat yang tidak ada di `.h` — `buf_clear`, `buf_put_char`, `buf_put_text`, `buf_draw_hline`, `buf_clear_rect`, `buf_draw_box`, `draw_panel_*`, `draw_modal_*`, `draw_base_layout` (`render.c`), `find_id`, `command_sell`, `command_buy_*`, `command_equip` (`command.c`), `now_ms` (`main.c`), plus variabel `screen_buf` (`render.c`) — semuanya punya **external linkage**.
- **Aturan industri C:** setiap fungsi/variabel yang hanya dipakai dalam satu translation unit (`.c`) **wajib `static`**. Ini mencegah *symbol collision* saat linking dan mengizinkan compiler mengoptimalkan (*inline*) dengan aman.

### 2. Modulo Bias Parah pada `rand() % 10000` di Windows MinGW (+33% Buff Ilegal!)
- Di Windows MinGW (`gcc` default Windows), **`RAND_MAX` hanya `32767`** (15-bit), bukan `2147483647`.
- `rand() % 10000` memetakan rentang `0..32767`:
  - Angka `0..2767` muncul **4 kali** dalam 32768 hasil.
  - Angka `2768..9999` hanya muncul **3 kali**.
- Karena `roll_rarity()` dan `roll_size()` mengecek tier tertinggi dulu (`MYTHIC`, `LEGENDARY`, `EPIC`, `RARE` dan `TITAN`, `GIANT`, `HUGE`) di rentang bawah `roll < cumulative` (mulai dari `0`), **peluang dapat ikan Mythic/Legendary/Titan di Windows diam-diam naik +33,3% dari tabel desain!**
- **Standar industri:** gunakan *rejection sampling* (buang nilai `r >= RAND_MAX - (RAND_MAX % scale)` atau gabungkan 2 call `rand()` jadi 30-bit bila `RAND_MAX == 32767`).

### 3. Alokasi Heap Sia-Sia (*Alloc-Then-Immediate-Free*) di `src/log/log.c`
- Di `catch_log_insert()`, setiap kali ikan baru lebih lemah dari 10 ikan di `CatchLog`, fungsi **tetap memanggil `malloc()`**, berjalan sampai akhir list, menyisipkan node di posisi ke-11, lalu berjalan lagi dari `head` sampai ke-10 hanya untuk memanggil `free()` pada node yang baru dibuat!
- Saat AFK 5 menit dengan Abyssal Rod (~230 tangkapan), terjadi ratusan `malloc`/`free` percuma + traversal $O(N)$ ganda.
- **Standar industri:** sebelum `malloc()`, cek dulu apakah `log->count == MAX_CATCH_LOGS` dan item baru lebih rendah/sama dengan tail — jika iya, langsung `return` tanpa menyentuh heap! (Atau simpan pointer `tail` jika pakai Doubly Linked List).

### 4. Rekursi untuk `free()` Berisiko *Stack Overflow*
- `catch_log_free_node()` memakai post-order recursion. Di sini kebetulan aman hanya karena `MAX_CATCH_LOGS = 10`, tapi tidak ada komentar/jaminan batas di fungsi tersebut. Di standar industri C, pembebasan linked list selalu iteratif ($O(1)$ stack), sedangkan rekursi dipakai pada operasi terukur (misal pencarian / agregasi) dengan dokumentasi batas kedalaman.

### 5. `const`-Correctness Setengah Hati
- `extern const char *SIZE_NAME[SIZE_COUNT];`, `RARITY_NAME`, `ROD_SPRITE`, `BAIT_SPRITE`, `BIOME_SPRITE` membuat *isi string* read-only, tetapi **array pointer-nya sendiri mutable** (bisa ditimpa `SIZE_NAME[0] = "hacked"`).
- **Standar industri:** gunakan `const char * const SIZE_NAME[SIZE_COUNT]` agar tabel pointer ikut masuk segmen `.rodata`.

### 6. Tidak Ada Defensive Guards di Batas Modul (API Boundary)
- Fungsi publik di `.h` tidak memvalidasi argumen:
  - `user_buy_rod`, `user_buy_bait`, `user_equip_*` tidak cek bounds ID maupun pointer `NULL` (`user`, `qty_io`, `cost_out`, `capped_out`).
  - `inv_sell_fish`, `inv_sell_fish_size` tidak cek bounds `catch_id` / `size_id` maupun `sold_out == NULL`.
  - `*_find_by_name(const char *name)` langsung `strcmp(..., name)` tanpa cek `if (!name) return -1;`.
- **Aturan industri:** setiap fungsi non-`static` (public API) harus memvalidasi precondition inputnya sendiri.

### 7. Magic Return Codes & Inkonsistensi Tipe Data
- `user_buy_rod` dan `user_buy_bait` mengembalikan `-1`, `0`, `1` tanpa `enum` (misal `USER_BUY_OK`, `USER_BUY_OWNED`, `USER_BUY_NO_COINS`). Di `command.c`, pembaca harus bolak-balik buka `user.c` buat tahu arti `res == 0` vs `res < 0`.
- `coins` memakai `unsigned int`, tapi `RodDef.price`, `BaitDef.price`, `unlock_catches`, `total_catches`, `bait_stock`, `inventory` memakai `int` — memaksa banyak *explicit cast* rawan bug di seluruh codebase.
- `owned_rods` dan flag `bad`/`capped`/`running` memakai `int` alih-alih `bool` (`<stdbool.h>`).

### 8. File I/O Tidak Atomic & Error Write Diabaikan (`src/save/save.c`)
- `fopen(SAVE_PATH, "w")` langsung menghapus isi `save.txt` sebelum satu byte pun berhasil ditulis.
- Tidak pernah mengecek `ferror(fp)` atau return value `fclose(fp)` (di POSIX/Windows, error flush buffer bisa baru ketahuan saat `fclose`).
- **Standar industri:** tulis ke file sementara (`save.txt.tmp`), cek `ferror` & `fclose == 0`, baru ganti `save.txt` dengan `rename()`.

### 9. Waktu Sistem (`time(NULL)`) Tidak Monotonik (`main.c`)
- Jika jam sistem mundur 1 detik (sinkronisasi NTP/DST), `(time(NULL) - start_time)` menjadi `-1`, lalu cast ke `unsigned int` menghasilkan `4294967295 * 1000` (wrap-around masif). Minimal guard `time_t diff = time(NULL) - start_time; if (diff < 0) diff = 0;`.

### 10. `Makefile` Belum Standar Industri
- Tidak menentukan standar bahasa C (`-std=c11` atau `-std=c99`).
- Flag warning masih minimal (`-Wall -Wextra`). Tambah `-Wpedantic -Wshadow -Wstrict-prototypes -Wconversion` bakal langsung membongkar banyak masalah implisit.
- Tidak ada `.PHONY: all run clean` (kalau suatu saat ada file bernama `clean` atau `run`, target rusak).
- Mengompilasi ulang seluruh `.c` dari nol setiap kali build (belum pakai object files `.o`).
- Output binary di-hardcode `OUT = main.exe` padahal `main.c` mendukung non-Windows.

---

## 4. Struktur, Modularitas & Kebersihan Repo

- **Unused `#include` di `main.c`:** `#include "calculate/calculate.h"` tidak pernah dipakai di `main.c` (semua pemanggilan `calculate_*` ada di `command.c`).
- **Duplikasi triple nested loop di `src/render/render.c`:** pola iterasi sorting inventory (`rarity -> size -> biome`) di-copy-paste persis antara `draw_panel_inventory()` dan `draw_modal_inventory()`. Ekstrak ke satu helper/iterator (misal `inv_collect_sorted()`).
- **Hardcoded *magic numbers* di `src/render/render.c`:** koordinat layout (`27`, `62`, `15`, `59`, `29`, `14`, `22`, `11`, `86`) tersebar mentah tanpa `#define` konstanta layout.
- **Hardcoded nama rod terpisah dari katalog:** `short_names[ROD_COUNT]` di `draw_modal_store_rod()` menduplikasi data `ROD_CATALOG`, sementara `command.c` menempelkan `" rod"` / `" sea"` secara manual.
- **Line endings tidak konsisten:** campuran CRLF (`src/bait`, `src/biome`, `src/catch`, `src/rod`, `note.md`, `sprites.md`) dan LF (`main.c`, `src/log`, `src/inventory`, `src/user`, `src/save`, `src/render`, `src/command`). Samakan semua ke LF (atau CRLF konsisten).
- **Kebersihan `.zip` pengumpulan:** sebelum di-zip jadi `NIM_NamaLengkap_Responsi2.zip`, pastikan file kerja internal (`roast.md`, `note.md`, `sprites.md`, `main.exe`, `save.txt`) **tidak ikut terselip** ke arsip final.

---

## 5. Prioritas Action Plan (Sisa ~2 Hari Sebelum Deadline)

Kerjakan berurutan dari atas ke bawah agar **nilai aman 95–100%** sebelum kamu mulai menulis laporan & ambil *screenshot*:

1. **[WAJIB — +6 Poin Materi]** Tambahkan operasi **`search`** (dan sekalian **`delete` node spesifik** atau fitur *lock/remove log* agar 4 operasi CRUD Linked List mutlak lengkap) di `src/log/log.c` & `src/log/log.h`. Jadikan fungsi `search`-nya **rekursif** supaya bukti Recursion makin kuat.
2. **[WAJIB — Kualitas Kode 10%]** Tambahkan **komentar singkat yang jelas** di atas setiap fungsi penting & bagian logika inti di semua file `.c`/`.h`.
3. **[WAJIB — Bug Visual & UX]**
   - Perbaiki `h = 16` di `draw_modal_inventory()` agar footer tidak menimpa border bawah.
   - Tambahkan perintah `inventory` / `inv` ke `draw_modal_help()` dan `draw_panel_command()`.
   - Tampilkan status bait yang jujur di `draw_panel_equipment()` saat stok habis.
4. **[WAJIB — Bug Logika & Anti-Crash]**
   - Perbaiki `*last_time_ms` di `calculate_count_catches()` agar tidak membuang remainder waktu (kecuali saat kena `MAX_ELAPSED_MS`).
   - Perbaiki parser `command.c` agar menolak trailing garbage & menerima argumen valid secara bersih (misal cek sisa karakter / `strtol`).
   - Tambah guard `bait_id <= BAIT_NONE || bait->price <= 0` di `user_buy_bait()` (cegah division by zero) + cek bounds di `user.c` & `inventory.c` + cast `unsigned int` sebelum `qty * each`.
   - Validasi relasi antar-field di `load_user()` (`owned_rods[equipped_rod]`, `is_biome_unlocked`, `owned_rods[ROD_BAMBOO] = 1`).
5. **[STANDAR INDUSTRI — Cepat & Rapi]**
   - Jadikan `screen_buf` dan seluruh helper internal `static`.
   - Hapus `#include "calculate/calculate.h"` di `main.c`.
   - Perbaiki *early exit* di `catch_log_insert()` agar tidak `malloc` lalu `free` sia-sia.
   - Tambahkan `.PHONY` dan `-std=c11 -Wpedantic` di `Makefile`, pastikan kompilasi tetap **0 error 0 warning**.
6. **[FINALISASI LAPORAN]** Update `breakdown.md` sebagai bahan **Tabel Pemetaan Materi** di laporan PDF, ambil screenshot dari versi kode final, bersihkan file sementara, lalu bungkus `NIM_NamaLengkap_Responsi2.zip` + `NIM_NamaLengkap_Responsi2.pdf`.
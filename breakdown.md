# Clish — Rincian Bukti Penerapan Materi

Dokumen ini memetakan pemenuhan Ketentuan Umum dan seluruh 11 materi ketentuan tugas ke file dan fungsi nyata di dalam proyek `clish`.

---

## Ketentuan Umum
- **Individu**: proyek dikerjakan secara individu secara bertahap (**60+ commit** di riwayat git: https://github.com/arkanafaisal/clish), dengan seluruh keputusan arsitektur, mekanika, dan logika diarahkan serta dipahami sendiri.
- **Bahasa C & Standard Library**: seluruh file (`.c` dan `.h`) ditulis dalam bahasa C dan hanya memakai standard library (`<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<time.h>`). Tidak ada `<windows.h>`, `conio.h`, library eksternal, maupun C++.
- **Kompilasi `gcc`**: dapat dikompilasi dengan `gcc -Wall -Wextra -Isrc main.c src/rod/rod.c src/bait/bait.c src/biome/biome.c src/catch/catch.c src/user/user.c src/save/save.c src/log/log.c src/calculate/calculate.c src/inventory/inventory.c src/sprite/sprite.c src/render/render.c src/command/command.c -o main.exe` dengan **0 error dan 0 warning**.
- **CLI dengan Menu Utama Berulang**: loop utama `do { ... } while (running);` di `main.c` terus menerima perintah (`fish`, `buy`, `use`/`equip`, `sell`, `store`, `inventory`, `help`, `save`, `close`, `prev`, `next`) hingga pengguna mengetik `q`, `quit`, atau `exit`.
- **Validasi Input & Anti-Crash**:
  - `src/command/command.c`: jumlah argumen diperiksa ketat (`parsed`), nama item dicocokkan persis (`*_find_by_name()`), `qty > 0` pada `buy bait`, batas `MAX_BAIT_STOCK`, serta cek saldo dengan pembagian untuk mencegah overflow.
  - `src/save/save.c`: setiap `fscanf()` diperiksa return value-nya; nilai negatif (termasuk `COINS` bertanda `-`) atau di luar rentang otomatis me-reset section yang rusak ke nilai default.
  - `main.c`: sisa input lebih dari `127` karakter dibuang dari `stdin`.
- **Pembebasan Memori Dinamis (`malloc`/`free`)**: setiap `CatchLogNode` yang dialokasikan dengan `malloc()` di `catch_log_insert()` dibebaskan dengan `free()` saat pemangkasan node ke-11, saat reset log (`catch_log_reset()`), dan sebelum program keluar (`catch_log_clear(&log)` di `main.c`).
- **Kerapian Kode**: indentasi konsisten, pemisahan modul per domain (`rod`, `bait`, `biome`, `catch`, `user`, `save`, `log`, `calculate`, `inventory`, `sprite`, `render`, `command`), nama fungsi/variabel deskriptif, dan panel `render.c` dipecah per fungsi. *(Catatan: komentar kode belum ditambahkan di sebagian besar file sesuai preferensi saat pengembangan.)*
- **Minimal Variabel Global**: hanya terdapat 1 variabel global *mutable* (`screen_buf` di `src/render/render.c`). Seluruh variabel global lainnya berupa tabel `const` read-only (katalog data dan sprite).
- **Karya Sendiri**: dikembangkan sesuai rancangan dan pemahaman penuh atas mekanika game serta kode yang ada.

---

## 1. Data Type & Variable
- **`int` & `unsigned int`**: digunakan untuk jumlah, harga, ID, stok, bobot RNG, serta `coins` dan `last_time_ms` di `src/user/user.h`, `src/calculate/calculate.c`, dan `main.c`.
- **`float`**: digunakan pada pengali harga ukuran ikan `SIZE_PRICE_MULT[SIZE_COUNT]` di `src/bait/bait.c` serta konversi tampilan cooldown `rod->delay_ms / 1000.0f` di `src/render/render.c`.
- **`char` & array `char`**: digunakan pada buffer input `input[128]`, `status_msg[96]` di `main.c`, buffer layar `screen_buf[SCREEN_ROWS][SCREEN_COLS + 1]` di `src/render/render.c`, dan nama item (`const char *name`).
- **`const`**: digunakan pada tabel katalog read-only `ROD_CATALOG`, `BAIT_CATALOG`, `BIOME_CATALOG`, `CATCH_CATALOG`, `SIZE_NAME`, `RARITY_NAME`, serta `ROD_SPRITE`, `BAIT_SPRITE`, `BIOME_SPRITE`.
- **`#define`**: digunakan pada `ROD_COUNT`, `BAIT_COUNT`, `MAX_BAIT_STOCK`, `BIOME_COUNT`, `CATCH_COUNT`, `SIZE_COUNT`, `RARITY_COUNT`, `MAX_ELAPSED_MS`, `MAX_CATCH_LOGS`, `INV_PAGE_SIZE`, `SAVE_PATH`, `SCREEN_COLS`, dan `SCREEN_ROWS`.

## 2. Operators & Expression
- **Aritmatika (`+`, `-`, `*`, `/`, `%`)**:
  - `src/calculate/calculate.c`: `now_ms - *last_time_ms`, `elapsed_ms / (unsigned int)delay_ms`, `elapsed_ms / 1000`.
  - `src/inventory/inventory.c`: `qty * (int)(CATCH_CATALOG[c].base_value * SIZE_PRICE_MULT[s])`, `(entries + INV_PAGE_SIZE - 1) / INV_PAGE_SIZE`.
  - `src/user/user.c`: `MAX_BAIT_STOCK - user->bait_stock[bait_id]`, `user->coins / (unsigned int)bait->price`, `bait->price * qty`.
  - `src/command/command.c`: `(*biome_page + 1) % BIOME_COUNT`, `(*biome_page + BIOME_COUNT - 1) % BIOME_COUNT`.
- **Relasional (`<`, `<=`, `>`, `>=`, `==`, `!=`)**: validasi rentang ID, saldo, stok, unlock biome, batas `MAX_ELAPSED_MS`, dan pengecekan `fscanf()` di `src/save/save.c`, `src/user/user.c`, dan `src/command/command.c`.
- **Logika (`&&`, `||`, `!`)**:
  - `src/log/log.c`: kondisi sisip terurut `rarity > log->head->rarity || (rarity == log->head->rarity && size > log->head->size)`.
  - `src/save/save.c`: validasi `buf[0] != '-' && sscanf(buf, "%u", &val) == 1`.
  - `src/command/command.c`: validasi command dan jumlah argumen (`parsed == ...`).
- **Penugasan (`=`, `+=`, `-=`, `++`, `--`)**: pembaruan `coins`, `bait_stock`, `total_catches`, `inventory`, dan `last_time_ms` di `src/user/user.c`, `src/inventory/inventory.c`, dan `src/calculate/calculate.c`.

## 3. Conditional
- **`if-else`**: `user_buy_rod()`, `user_buy_bait()`, `user_equip_*()` di `src/user/user.c`, `load_user()` di `src/save/save.c`, serta `command_handle()` di `src/command/command.c`.
- **Nested `if`**:
  - `src/calculate/calculate.c`: pengecekan `if (state->equipped_bait != BAIT_NONE)` di dalamnya `if (state->bait_stock[...] > 0) ... else ...`.
  - `src/command/command.c`: pengecekan `store`, `buy`, `sell`, `next`, `prev`, dan `equip`.
  - `src/save/save.c`: validasi per section dan per elemen array di `load_user()`.
- **`switch-case`**:
  - `src/render/render.c` pada `render_frame()`: `switch (modal)` untuk memilih modal aktif (`MODAL_STORE_ROD`, `MODAL_STORE_BAIT`, `MODAL_STORE_BIOME`, `MODAL_INVENTORY`, `MODAL_HELP`).

## 4. Loop
- **`for`**: iterasi katalog (`rod_find_by_name`, `bait_find_by_name`, `biome_find_by_name`, `catch_find_by_name`), inisialisasi di `user_init()`, loop tangkapan di `calculate_catches()`, serta rendering sprite dan modal di `src/render/render.c`.
- **`while`**: traversal linked list di `catch_log_insert()` (`src/log/log.c`) dan `draw_panel_logs()` (`src/render/render.c`), pembacaan baris file di `load_user()` (`src/save/save.c`), serta pembersihan sisa input `stdin` di `main.c`.
- **`do-while`**: loop utama program `do { ... } while (running);` di `main.c`.
- **Nested loop**:
  - `src/user/user.c`: `user_init()` (`CATCH_COUNT × SIZE_COUNT`).
  - `src/inventory/inventory.c`: `inv_count_entries()`, `inv_total_fish()`, `inv_sell_all()`.
  - `src/render/render.c`: `draw_panel_inventory()` dan `draw_modal_inventory()` (3 tingkat: `rarity → size → biome`), serta `buf_clear()`/`buf_draw_box()`.

## 5. Array & Multidimensional Array
- **Array 1D**: `ROD_CATALOG[ROD_COUNT]`, `BAIT_CATALOG[BAIT_COUNT]`, `BIOME_CATALOG[BIOME_COUNT]`, `CATCH_CATALOG[CATCH_COUNT]`, `SIZE_NAME[SIZE_COUNT]`, `RARITY_NAME[RARITY_COUNT]`, `owned_rods[ROD_COUNT]`, `bait_stock[BAIT_COUNT]`.
- **Array 2D**:
  - `user->inventory[CATCH_COUNT][SIZE_COUNT]` (`54 × 7`) di `src/user/user.h`.
  - `screen_buf[SCREEN_ROWS][SCREEN_COLS + 1]` (`31 × 89`) di `src/render/render.c`.
  - `ROD_SPRITE[ROD_COUNT][ROD_SPRITE_ROWS]`, `BAIT_SPRITE[BAIT_COUNT][BAIT_SPRITE_ROWS]`, `BIOME_SPRITE[BIOME_COUNT][BIOME_SPRITE_ROWS]` di `src/sprite/sprite.c`.

## 6. Function & Procedure
- **Function (mengembalikan nilai)**: `rod_get()`, `bait_get()`, `biome_get()`, `roll_rarity()`, `roll_size()`, `inv_count_entries()`, `inv_total_fish()`, `inv_total_pages()`, `inv_sell_all()`, `user_buy_rod()`, `user_buy_bait()`, `calculate_count_catches()`, `calculate_catches()`, `save_user()`, `load_user()`, `command_handle()`, `now_ms()`.
- **Procedure (`void`)**: `user_init()`, `catch_log_init()`, `catch_log_free_node()`, `catch_log_clear()`, `catch_log_reset()`, `catch_log_insert()`, `buf_clear()`, `buf_put_char()`, `buf_put_text()`, `buf_draw_box()`, `draw_panel_*()`, `draw_modal_*()`, `render_frame()`.
- Hampir seluruh fungsi menerima parameter (pointer struct maupun nilai primitif).

## 7. Pointers
- **Pass by reference**: `unsigned int *last_time_ms` di `calculate_count_catches()` & `calculate_catches()`, `int *qty_io`, `unsigned int *cost_out`, `int *capped_out` di `user_buy_bait()`, `int *sold_out` di `inv_sell_*()`, serta `ModalType *modal`, `int *biome_page`, `int *inv_page` di `command_handle()`.
- **Pointer ke struct**: `UserState *user`, `CatchLog *log`, `CatchLogNode *node`, `const RodDef *rod`, `const BaitDef *bait`, `const BiomeDef *biome`, `const CatchDef *fish`.
- **Alokasi memori dinamis (`malloc`/`free`)**:
  - `malloc(sizeof(CatchLogNode))` di `catch_log_insert()` (`src/log/log.c`).
  - `free(curr->next)` di `catch_log_insert()` saat memangkas node ke-11 (`src/log/log.c`).
  - `free(node)` di `catch_log_free_node()` saat reset log maupun keluar program (`src/log/log.c`, dipanggil dari `main.c`).

## 8. String
- **Fungsi `<string.h>`**:
  - `strcmp()`: parsing perintah di `src/command/command.c`, pencarian nama di `src/rod/rod.c`, `src/bait/bait.c`, `src/biome/biome.c`, `src/catch/catch.c`, dan pembacaan section di `src/save/save.c`.
  - `strlen()`: perhitungan alignment & centering teks di `src/render/render.c`.
  - `strcspn()`: menghapus `\r\n` dari input di `main.c` dan pembacaan baris di `src/save/save.c`.
  - `strchr()`: mendeteksi input lebih dari buffer di `main.c`.
  - `memset()`: membersihkan baris framebuffer di `buf_clear()` (`src/render/render.c`).
- **Input string aman**: `fgets(input, sizeof(input), stdin)` di `main.c` disertai pembersihan sisa karakter di `stdin` jika melebihi 127 karakter.
- **Formatting string aman**: `snprintf()` di `src/command/command.c` dan `src/render/render.c`.

## 9. Struct
- `RodDef` (`src/rod/rod.h`)
- `BaitDef` (`src/bait/bait.h`)
- `BiomeDef` (`src/biome/biome.h`)
- `CatchDef` (`src/catch/catch.h`)
- `UserState` (`src/user/user.h`)
- `CatchLogNode` dan `CatchLog` (`src/log/log.h`)

## 10. Single Linked List
- **Lokasi**: `src/log/log.h` dan `src/log/log.c` (digunakan untuk menampilkan 10 tangkapan terbaik berdasarkan rarity & size pada panel `LOGS`).
- **Operasi yang sudah diterapkan**:
  - **Insert**: `catch_log_insert()` menyisipkan node baru hasil `malloc()` secara terurut (descending `rarity`, lalu `size`).
  - **Delete**: pemangkasan node terakhir di `catch_log_insert()` jika melebihi `MAX_CATCH_LOGS` (`10`), serta `catch_log_clear()` / `catch_log_free_node()` untuk menghapus seluruh list.
  - **Display**: traversal dari `log->head` sampai `NULL` di `draw_panel_logs()` (`src/render/render.c`).
- **Catatan**: operasi **search** pada linked list belum ditambahkan (saat ini pencarian dilakukan pada tabel katalog dengan `*_find_by_name()`).

## 11. Recursion
- **Fungsi rekursif**: `catch_log_free_node(CatchLogNode *node)` di `src/log/log.c`.
- **Relevansi nyata**: menelusuri seluruh node singly linked list `CatchLog` secara rekursif hingga `NULL`, lalu membebaskan setiap node dengan `free(node)`. Dipanggil otomatis setiap kali `fish` baru dijalankan (`catch_log_reset()`) dan sebelum program keluar (`catch_log_clear(&log)` di `main.c`).


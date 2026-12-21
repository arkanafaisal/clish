# Clish — Layout Wireframe (Fixed Width: 88 Kolom)

## 1. Layout Utama (`88 × 31`)

```text
+-------------------------+------------------------------------------------------------+
| EQUIPMENT               | INVENTORY                        Coins: 1,250 | Fish: 11   |
|-------------------------|------------------------------------------------------------|
| +-----+ Bamboo Rod      | Carp        (Normal) x3         Trout       (Small)  x1    |
| |     | Luck : x1       | Carp        (Giant)  x1         Perch       (Normal) x2    |
| |     | Delay: 8.0s     | Crab        (Small)  x2         Catfish     (Large)  x1    |
| |     |                 | Eel         (Tiny)   x1         Koi         (Normal) x1    |
| |     |                 |                                                            |
| |     |                 |                                                            |
| +-----+                 |                                                            |
|                         |                                                            |
| +---+   Worm            |                                                            |
| |   |   Stock: 12       |                                                            |
| +---+   Size : x2       |                                                            |
+-------------------------+--------------------------------+---------------------------+
| BIOME: River                            Total Caught: 42 | LOGS - 15s (+10)          |
|----------------------------------------------------------|---------------------------|
| Common    : Carp                                         | Tiny Carp                 |
| Uncommon  : Crab                                         | Giant Crab                |
| Rare      : Catfish                                      | Normal Catfish            |
| Epic      : Eel                                          | Small Trout               |
| Legendary : Tench                                        | Normal Carp               |
| Mythic    : Koi                                          | Large Eel                 |
|                                                          | Normal Carp               |
|                                                          | Small Crab                |
|                                                          | Normal Perch              |
|                                                          | Tiny Carp                 |
+----------------------------------------------------------+---------------------------+
| Commands: buy | equip | sell | store | help | save | quit                            |
+--------------------------------------------------------------------------------------+
> _
```

- **Lebar total:** `88` kolom (`SCREEN_COLS = 88`, `SCREEN_ROWS = 31`)
- **Baris atas (flex row):** `ROD` (bingkai sprite `5×7`) flex col dengan `BAIT` (bingkai sprite `3×3`, teks sejajar di `x = 10`) di kiri (`27` kolom) + `INVENTORY` (`Coins` & `Total Catch`) di kanan (`62` kolom)
- **Baris bawah (flex row):** `BIOME` (daftar 6 ikan + rarity di kiri, area kosong siap sprite di kanan) (`60` kolom) + `LOGS` (garis pemisah + 10 tangkapan terakhir) di kanan (`29` kolom)

## 2. Modal Store — Rod (`85 × 18`, dengan sprite `5×7`)

```text
 +----------------------------------- STORE: RODS -----------------------------------+
 | Coins: 1,250                                                                      |
 |-----------+-----------+-----------+-----------+-----------+-----------+-----------|
 |  bamboo   |fiberglass |  carbon   |   steel   |    ice    |   lava    |  abyssal  |
 |    __     |     _     |     />    |    .-o    |   *--.    |   ^~-.    |   \v/-.   |
 |   /  |    |    / |    |    />|    |   || |    |  /|\ |    |   }  |    |    |~ |   |
 |   |  |    |   /o |    |   /X |    |   || |    |   |  |    |   {~ |    |   <@> |   |
 |   |  |    |   |o |    |   |X |    |   || |    |  <|> |    |   }* |    |    |  |   |
 |   |  |    |   |  |    |  [O] |    |  [@@]|    |  <*> |    |  (0) |    |   (@) |   |
 |  o|       |  (o)      |   :       |   ||      |   |  *    |   }       |   )|(     |
 |   |       |   #       |  [|]      |  [==]     |   V       |  /#\      |   \V/     |
 |     0     |  12500    |  23000    |  50000    |  100000   |  240000   |  510000   |
 | Luck: x1  | Luck: x2  | Luck: x4  | Luck: x6  | Luck: x10 | Luck: x14 | Luck: x24 |
 | CD: 8.0s  | CD: 6.8s  | CD: 5.6s  | CD: 4.4s  | CD: 3.2s  | CD: 2.2s  | CD: 1.3s  |
 | [EQUIPPED]|  [OWNED]  |           |           |           |           |           |
 |-----------+-----------+-----------+-----------+-----------+-----------+-----------|
 | buy rod <name>  |  equip rod <name>  |  store bait  |  close                      |
 +-----------------------------------------------------------------------------------+
```

## 3. Modal Store — Bait (`76 × 12`, dengan sprite `3×3`)

```text
      +------------------------------ STORE: BAITS ------------------------------+
      | Coins: 1,250                                                             |
      |--------------+--------------+--------------+--------------+--------------|
      |     worm     |    shrimp    |    squid     |   octopus    |  leviathan   |
      |     o-.      |     ~o.      |     /^\      |     .-.      |     W^W      |
      |     .-'      |      ))      |     |o|      |     o_o      |     <@>      |
      |     `-~      |     >-'      |     /|\      |     ~v~      |     \v/      |
      |  Price: 15   |  Price: 45   |  Price: 130  |  Price: 360  |  Price: 950  |
      |  Size: x2    |  Size: x4    |  Size: x8    |  Size: x15   |  Size: x30   |
      |  Stock: 12   |  Stock: 0    |  Stock: 0    |  Stock: 0    |  Stock: 0    |
      |--------------+--------------+--------------+--------------+--------------|
      | buy bait <name> <qty>  |  equip bait <name>  |  store rod  |  close      |
      +--------------------------------------------------------------------------+
```

## 4. Modal Store — Biome (`62 × 16`, 1 biome per halaman)

```text
             +---------------- STORE: BIOMES (1/9) ----------------+
             | river                          [ACTIVE]             |
             |-----------------------------------------------------|
             |  Common    : carp       /\      .-.   v    /\  /\   |
             |  Uncommon  : crab      (___)      v       /  \/  \  |
             |  Rare      : catfish  _,,_          _,,_ /__\/__\   |
             |  Epic      : eel     ~~~~~~~~~~~~~~~~~~/==||=||=    |
             |  Legendary : tench     ~~~     -->    /.::..::..    |
             |  Mythic    : koi        \|/   ~~~    /::..::..::    |
             |                                   |  /:::::..::..   |
             |  ..::..::..::::\ |  o   ~~~  _    | /::::..::..::   |
             |  ::..::..:::::::\__(_)_o_o__(_)_o__|__/::::::..::.. |
             |  ..::..::..::..::..::o::O::o:::::o::O::o:..::..::.. |
             |-----------------------------------------------------|
             | prev | next | use biome <name> | close              |
             +-----------------------------------------------------+
```

*(Jika terkunci, pojok kanan atas menampilkan `[LOCKED 42/50]`.)*

## 5. Modal Inventory (`64 × 15`, 20 item per halaman)

```text
            +------------------- INVENTORY (1/2) -------------------+
            | Coins: 1,250 | Entries: 26                            |
            |-------------------------------------------------------|
            | koi         (titan ) x1      catfish     (large ) x2  |
            | koi         (normal) x1      catfish     (normal) x3  |
            | tench       (giant ) x1      crab        (small ) x4  |
            | eel         (huge  ) x1      carp        (normal) x9  |
            | ...                                                   |
            |-------------------------------------------------------|
            | prev | next | sell <fish> [size] | close              |
            +-------------------------------------------------------+
```

## 6. Modal Help / Command (`62 × 16`)

```text
             +------------------- COMMANDS -------------------+
             | fish / catch          Tangkap ikan             |
             | buy rod <name>        Beli rod                 |
             | buy bait <name> <n>   Beli n umpan             |
             | use/equip rod <name>  Pakai rod                |
             | use/equip bait <name> Pakai umpan              |
             | use/equip biome <nm>  Pindah biome             |
             | sell all              Jual semua ikan          |
             | sell <fish> [size]    Jual ikan tertentu       |
             | store rod|bait|biome  Buka toko                |
             | prev / next           Ganti halaman store      |
             | help                  Buka panduan             |
             | save                  Simpan progress          |
             | close                 Tutup toko / help        |
             | q / quit / exit       Keluar program           |
             +------------------------------------------------+
```

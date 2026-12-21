# Clish — Layout Wireframe (Fixed Width: 88 Kolom)

## 1. Layout Utama

```text
+-----------------------+--------------------------------------------------------------+
| ROD                   | INVENTORY                         Coins: 1,250  | Total: 42  |
|   |  Bamboo Rod       |--------------------------------------------------------------|
|   |/ Luck : x1        |  Carp      (Normal)  x3   |   Trout    (Small)   x1          |
|   |  Delay: 8.0s      |  Carp      (Giant)   x1   |   Perch    (Normal)  x2          |
|   |                   |  Crab      (Small)   x2   |   Catfish  (Large)   x1          |
|   |                   |  Eel       (Tiny)    x1   |   Koi      (Normal)  x1          |
|  /|\                  |                           |                                  |
|  '''                  |                           |                                  |
+-----------------------+                           |                                  |
| BAIT                  |                           |                                  |
|  (@)  Worm            |                           |                                  |
|  |||  Stock: 12       |                           |                                  |
|  ' '  Size : x2       |                           |                                  |
+-----------------------+---------------------------+------+---------------------------+
| BIOME: River                      Next: Lake (42/50)     | LOGS (last 10)            |
|----------------------------------------------------------|  Tiny Carp                |
|      .  *   .          SKY / DOME         .   *  .       |  Giant Crab               |
|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|  Normal Catfish           |
|  ~   ~    ~      ┌─┐      ~       ~      ~     ~    ~    |  Small Trout              |
|     ~   ~   ~            ~    ~     <><     ~    ~       |  Normal Carp              |
|  ~   ~    ~       ~       ~       ~      ~     ~    ~    |  Large Eel                |
|     ~   ~   ~       ~     ~    ~     ~     ~    ~        |  Normal Carp              |
|  ~   ~    ~       ~       ~       ~      ~     ~    ~    |  Small Crab               |
|     ~   ~   ~       ~     ~    ~     ~     ~    ~        |  Normal Perch             |
|  ~   ~    ~       ~       ~       ~      ~     ~    ~    |  Tiny Carp                |
+----------------------------------------------------------+---------------------------+
| Commands: buy | equip | sell | store | help | save | quit                            |
| > _                                                                                  |
+--------------------------------------------------------------------------------------+
```

- **Lebar total:** `88` kolom
- **Baris atas (flex row):** `ROD` (sprite `5×7`) flex col dengan `BAIT` (sprite `3×3`) di kiri (`25` kolom) + `INVENTORY` (berisi `Coins` & `Total`) di kanan (`63` kolom)
- **Baris bawah (flex row):** `BIOME` di kiri (`59` kolom) + `LOGS` (10 tangkapan terakhir) di kanan (`29` kolom)

## 2. Modal Store — Rod

```text
            +--------------------- STORE: RODS ---------------------+
            |  Coins: 1,250                                         |
            |-------------------------------------------------------|
            |  Rod Name          Price     Luck    Delay   Status   |
            |  Bamboo Rod        0         x1      8.0s    [OWNED]  |
            |  Fiberglass Rod    12,500    x2      6.8s             |
            |  Carbon Rod        23,000    x4      5.6s             |
            |  Steel Rod         50,000    x6      4.4s             |
            |  Ice Rod           100,000   x10     3.2s             |
            |  Lava Rod          240,000   x14     2.2s             |
            |  Abyssal Rod       510,000   x24     1.3s             |
            |-------------------------------------------------------|
            |  buy rod "<name>" | store bait | close                |
            +-------------------------------------------------------+
```

## 3. Modal Store — Bait

```text
            +-------------------- STORE: BAITS ---------------------+
            |  Coins: 1,250                                         |
            |-------------------------------------------------------|
            |  Bait Name         Price     Size Luck     Stock      |
            |  Worm              15        x2            12         |
            |  Shrimp            45        x4            0          |
            |  Squid             130       x8            0          |
            |  Octopus           360       x15           0          |
            |  Leviathan         950       x30           0          |
            |-------------------------------------------------------|
            |  buy bait <name> <qty> | store rod | close            |
            +-------------------------------------------------------+
```

## 4. Modal Help / Command

```text
              +----------------- COMMANDS ------------------+
              |  buy rod "<name>"    Beli rod               |
              |  buy bait <name> n   Beli n umpan           |
              |  equip rod "<name>"  Pakai rod              |
              |  equip bait <name>   Pakai umpan            |
              |  equip biome "<nm>"  Pindah biome           |
              |  sell all            Jual semua ikan        |
              |  sell <fish>         Jual 1 jenis ikan      |
              |  store [rod|bait]    Buka/tutup toko        |
              |  help                Buka/tutup panduan     |
              |  save                Simpan progress        |
              |  close / q           Tutup modal / keluar   |
              +---------------------------------------------+
```


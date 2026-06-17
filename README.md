# 🤖 Line Follower Robot — Pure PID
**Platform:** ESP32 | **Motor Driver:** DRV8833 | **Sensor:** 5-Channel IR

---

## 👤 Identitas

| | |
|---|---|
| **Nama** | Farhan Maulana |
| **NIM** | 225443008 |
| **Mata Kuliah** | Elektronika |
| **Jurusan** | Teknik Otomasi Manufaktur & Mekatronika |
| **Program Studi** | Teknologi Rekayasa Informatika Industri |
| **Institusi** | Politeknik Manufaktur Bandung |
| **Tahun Ajaran** | 2025/2026 (Semester Genap) |

---

## 📖 Deskripsi

Robot line follower menggunakan algoritma **Pure PID (Proportional-Integral-Derivative)** berbasis mikrokontroler **ESP32**. Robot membaca posisi garis menggunakan 5 sensor IR analog, menghitung error posisi, lalu mengatur kecepatan kedua motor secara otomatis agar robot tetap mengikuti garis.

---

## ⚙️ Hardware yang Digunakan

| Komponen       | Keterangan                      |
|----------------|---------------------------------|
| ESP32          | Mikrokontroler utama            |
| DRV8833        | Motor driver dual H-bridge      |
| Sensor IR x5   | Sensor garis analog (5 channel) |
| Motor DC x2    | Penggerak roda kiri & kanan     |

---

## 🔌 Wiring / Konfigurasi Pin

### Motor Driver DRV8833
| Pin ESP32 | Pin DRV8833 | Fungsi         |
|-----------|-------------|----------------|
| GPIO 18   | AIN1        | Motor Kiri     |
| GPIO 5    | AIN2        | Motor Kiri     |
| GPIO 2    | BIN1        | Motor Kanan    |
| GPIO 4    | BIN2        | Motor Kanan    |
| GPIO 15   | STBY        | Standby Enable |

### Sensor Garis (5 Channel)
| Pin ESP32 | Posisi Sensor    |
|-----------|------------------|
| GPIO 33   | S1 — Paling Kiri |
| GPIO 25   | S2 — Kiri Tengah |
| GPIO 26   | S3 — Tengah      |
| GPIO 27   | S4 — Kanan Tengah|
| GPIO 14   | S5 — Paling Kanan|

---

## 🧠 Cara Kerja Algoritma

1. **Baca Sensor** — 5 sensor IR dibaca secara analog dan dikonversi ke digital (0/1) menggunakan threshold `1500`
2. **Hitung Error** — Menggunakan metode *weighted average* dengan bobot `{-200, -100, 0, 100, 200}`
3. **Hitung PID** — Error diproses menggunakan rumus PID:
   ```
   PIDvalue = (Kp × P) + (Ki × I) + (Kd × D)
   ```
4. **Atur Motor** — Kecepatan motor kiri dan kanan disesuaikan berdasarkan nilai PID

### Penanganan Kondisi Khusus
- **Crossover (≥4 sensor aktif)** → error = 0, jalan lurus
- **Garis hilang** → robot mengikuti arah error terakhir (fallback)

---

## 📐 Parameter PID (Default)

| Parameter   | Nilai | Keterangan                  |
|-------------|-------|-----------------------------|
| `Kp`        | 0.45  | Koreksi proporsional        |
| `Ki`        | 0.0   | Koreksi integral (nonaktif) |
| `Kd`        | 0.23  | Koreksi derivatif           |
| `baseSpeed` | 90    | Kecepatan dasar motor (0-255)|

> 💡 **Tuning Tip:** Mulai dengan hanya `Kp`, tambahkan `Kd` untuk mengurangi osilasi, gunakan `Ki` jika ada steady-state error.

---

## 🛠️ Setup & Upload

### Prasyarat
- [Arduino IDE](https://www.arduino.cc/en/software) dengan board package **ESP32**
- Library: tidak ada library eksternal yang dibutuhkan

### Langkah Upload
1. Clone repository ini:
   ```bash
   git clone https://github.com/Dragon-Asce/Projek-Elektronika-Line-Follower.git
   ```
2. Buka file `Program_Line_Follower.ino` di Arduino IDE
3. Pilih board: **ESP32 Dev Module**
4. Pilih port COM yang sesuai
5. Upload ke ESP32

---

## 📊 Serial Monitor

Buka Serial Monitor di baud rate **115200** untuk melihat data real-time:

```
S:0 0 1 0 0 | Err:   0 | L:  90 R:  90
S:0 0 1 1 0 | Err:  50 | L: 113 R:  67
S:0 0 0 1 0 | Err: 100 | L: 135 R:  45
```

Format: `Status Sensor | Error | Kecepatan Motor Kiri & Kanan`

---

## 📁 Struktur File

```
├── Program_Line_Follower/
│   └── Program_Line_Follower.ino   # Program utama
├── .gitignore                      # File yang diabaikan Git
└── README.md                       # Dokumentasi ini
```

---

## 📝 Lisensi

Project ini dibuat untuk keperluan projek mata kuliah Elektronika. Bebas digunakan sebagai referensi edukasi.

---

*© 2025 Farhan Maulana — Politeknik Manufaktur Bandung*
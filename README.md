# 🏗️ Smart Conveyor System V5.0
> **Projek Mandiri: Otomasi Industri Berbasis ESP32**

---

### 📋 Deskripsi
Sistem ini dirancang untuk mensimulasikan jalur produksi pintar. Dilengkapi dengan fitur timbangan otomatis dan penyortiran menggunakan servo.

### 🛠️ Fitur Utama
*   **Automatic Counting**: Menghitung barang via sensor IR.
*   **Digital Weighing**: Monitoring berat barang secara presisi.
*   **Auto Sorter**: Servo akan memisahkan barang saat target tercapai.
*   **Safety First**: Fitur Emergency Stop instan.

### 🔌 Skema Wiring (Pinout)
| Komponen | Pin ESP32 | Fungsi |
| :--- | :---: | :--- |
| **LCD 16x2 I2C** | 21 (SDA), 22 (SCL) | Antarmuka Pengguna |
| **Load Cell (HX711)** | 32 (DT), 33 (SCK) | Sensor Berat |
| **Servo Motor** | 26 (PWM) | Mekanisme Sortir |
| **Sensor IR** | 18 (Input) | Counter Barang |
| **Potensiometer** | 34 (Analog) | Pengatur Target |

### 📸 Dokumentasi Simulasi
![Tampilan Sistem](docs/schematicV5.0.png)

### 📦 Library yang Digunakan
Pastikan library ini terpasang di `platformio.ini`:
```ini
lib_deps =
    marcoschwartz/LiquidCrystal_I2C
    bogde/HX711
    madhephaestus/ESP32Servo


# Tugas IoT Week 3 – Lampu Otomatis (ESP32 → Firebase → Blynk)

**Nama:** Yafi Alifudin Pranaja

## Deskripsi

Lampu otomatis berbasis sensor gerak **PIR**. Saat ada orang bergerak di ruangan, lampu (LED) menyala. Lampu tetap menyala 5 detik setelah gerakan terakhir, lalu mati sendiri.
Setiap kali lampu berubah ON/OFF, statusnya dikirim ke **Firebase Realtime Database** di path `lampu_otomatis` dan ditampilkan di dashboard **Blynk**.

## Sensor dan Pin

| Komponen | Pin ESP32 |
|---|---|
| PIR Motion Sensor (OUT) | GPIO 12 |
| LED merah + resistor 1 kΩ (lampu) | GPIO 15 |

## Datastream Blynk

| Virtual Pin | Data |
|---|---|
| V0 | Status lampu (0 = OFF, 1 = ON) |
| V1 | Keterangan (`Lampu ON` / `Lampu OFF`) |

## Simulasi Wokwi

Link Wokwi: **https://wokwi.com/projects/481949806653721601**

## Cara Menjalankan

1. Salin `include/secrets.example.h` jadi `include/secrets.h`, lalu isi kredensial Blynk dan Firebase.
2. Jalankan `pio run`, lalu start simulasi Wokwi.

> `src/main.cpp` hanya berisi placeholder. `include/secrets.h` tidak ikut ter-upload karena ada di `.gitignore`.

## Screenshot

### Rangkaian (Wokwi)
![Rangkaian](docs/rangkaian.png)

### Data di Firebase
Setiap perubahan lampu tersimpan sebagai record baru di `lampu_otomatis`.

![Firebase](docs/firebase.jpg)

### Dashboard Blynk
V0 = widget **Lampu**, V1 = widget **Status**.

![Blynk Lampu OFF](docs/blynk_off.png)

![Blynk Lampu ON](docs/blynk_on.png)

## Bukti Pengujian

Picu sensor PIR di Wokwi, lalu cocokkan field `lampu` pada record terbaru Firebase dengan **V0** di Blynk.

| Kondisi | PIR di Wokwi | Lampu (LED) | Firebase (`lampu` / `status`) | Blynk (V0 / V1) |
|---|---|---|---|---|
| 1 | Tidak ada gerakan | OFF | 0 / Lampu OFF | 0 / Lampu OFF |
| 2 | Ada gerakan | ON | 1 / Lampu ON | 1 / Lampu ON |

**Hasil aktual:** kedua kondisi tercatat di Firebase (record `lampu: 0 / Lampu OFF` dan `lampu: 1 / Lampu ON` pada screenshot Firebase di atas), dan nilainya sama dengan yang tampil di Blynk.

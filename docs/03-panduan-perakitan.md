# 03. Panduan perakitan

Rakit dalam 7 tahap sisi tegangan rendah. Tes setiap tahap sebelum lanjut. **Jangan menyambung listrik PLN** di dokumen ini.

## Tahap 1. Arduino, daya, dan library

1. Sambungkan Arduino ke laptop lewat USB.
2. Pasang kabel dari pin `5V` ke rel `+` dan dari pin `GND` ke rel `−`.
3. Instal library yang tercantum di [README](../README.md).

**Tes:** lampu `ON` di Arduino menyala.

## Tahap 2. LCD I2C dan RTC DS3231

Sambungkan sesuai tabel "LCD I2C dan RTC" di [pinout](02-pinout-dan-wiring.md). Pasang baterai CR2032 di RTC.

**Tes:** dilakukan di tahap 8 (Serial Monitor harus menemukan alamat `0x27` dan `0x68`). Kalau LCD menyala tapi kosong, putar trimmer biru di belakang modul I2C dengan obeng kecil. Kalau masih kosong, ganti alamat `0x27` menjadi `0x3F` di kode.

## Tahap 3. Modul MicroSD (opsional)

Sambungkan enam kabel ke D10 sampai D13, 5V, dan GND. Masukkan kartu FAT32.

**Tes:** dilakukan di tahap 8. Serial Monitor harus menampilkan `SD: OK`.

## Tahap 4. LED dan buzzer

Sambungkan sesuai tabel "LED dan buzzer" di pinout. Kaki panjang LED dan buzzer adalah positif.

**Tes:** dilakukan di tahap 8. LED yang tidak menyala biasanya terbalik kakinya. Buzzer yang diam biasanya terbalik polaritasnya.

## Tahap 5. Sensor suhu DS18B20

1. Kabel merah ke 5V, hitam ke GND, data ke **D2**.
2. Pasang resistor 4,7 kΩ antara kabel data dan 5V.

**Tes:** suhu di LCD sesuai suhu ruangan dan naik pelan saat sensor digenggam. Nilai `-127` berarti kabel data atau resistor lepas.

## Tahap 6. Modul relay

1. `VCC` ke 5V, `GND` ke GND, `IN` ke D7.
2. Beban uji: rel `+` ke `COM`, `NC` ke resistor 220 Ω lalu kaki panjang LED, kaki pendek LED ke rel `−`.

**Tes:** relay berbunyi klik saat gilirannya. Kalau perilakunya terbalik (LED mati saat status AMAN), ubah `RELAY_AKTIF_LOW` menjadi `false` di kode.

## Tahap 7. Sensor tegangan ZMPT101B (sisi rendah)

Sambungkan `VCC`, `GND`, dan `OUT` ke 5V, GND, dan A0. Sisi tinggi (terminal sekrup) belum disambung ke apa pun.

**Tes:** tanpa listrik PLN, nilai RMS mentah di Serial Monitor kecil (di bawah sekitar 10).

## Tahap 8. Tes semua komponen

Upload `firmware/ComponentTest/ComponentTest.ino` dan buka Serial Monitor 9600 baud. Hasil yang diharapkan:

- Scan I2C menemukan `0x27` dan `0x68`.
- `DS18B20 terdeteksi: 1`, `RTC: OK`, `SD: OK`.
- LED hijau, LED merah, buzzer, dan relay aktif bergantian setiap 1,5 detik.
- LCD menampilkan suhu, nilai RMS ZMPT, dan waktu.

Kalau satu komponen gagal, kembali ke tahap komponen itu.

## Tahap 9. Firmware utama

Upload `firmware/PowerGuard/PowerGuard.ino`. Lanjutkan ke [pengujian dan kalibrasi](04-pengujian-dan-kalibrasi.md).

## Tips merakit

- Urai kabel yang kusut. Kabel kusut menyebabkan kontak putus-nyambung dan gangguan ke sensor.
- Jauhkan kabel data DS18B20 dari kabel SPI (D10 sampai D13) dan kabel relay.
- Pakai kabel pendek untuk jalur daya.

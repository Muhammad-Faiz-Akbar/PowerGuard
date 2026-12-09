# 06. Troubleshooting

## Sensor suhu: ERR, -127, 85, atau angka ngawur

| Gejala | Kemungkinan penyebab dan solusi |
|---|---|
| `ERR` di LCD, `-127` di Serial | Sensor tidak terbaca. Cek kabel data di **D2**, resistor pull-up antara data dan 5V, dan kontak semua kabel sensor |
| `85` | Sensor baru menyala atau daya tidak stabil. Cabut dan colok USB lagi. Kalau berulang, daya 5V kemungkinan turun |
| Suhu loncat sangat besar (2000 °C, -20 °C) | Kode masih membaca pin analog. DS18B20 itu sensor digital di D2, bukan analog. Pastikan memakai library OneWire dan DallasTemperature |
| Tidak terbaca setelah kabel dipindah ke D1 | D1 adalah pin TX untuk USB. Jangan dipakai. Pindahkan kabel data ke D2 |

### Suhu tampil sebentar lalu ERR (masalah yang diketahui)

Gejala: suhu terbaca normal beberapa detik setelah menyala, lalu berubah ERR.

Dugaan penyebab, dari yang paling mungkin:

1. **Relay, LED merah, dan buzzer menyala bersamaan saat TRIP.** Tanpa listrik PLN, ZMPT101B membaca sekitar 0 V sehingga firmware mengira bahaya dan memasuki status TRIP sekitar satu detik setelah start. Lonjakan arus dan gangguan saat relay menyala dapat mengganggu jalur data sensor.
2. **Resistor pull-up 10 kΩ terlalu lemah.** Ganti dengan 4,7 kΩ.
3. **Kabel kusut atau berdekatan.** Kabel data D2 yang dekat dengan kabel SPI (D10 sampai D13) atau kabel relay bisa terganggu. Urai dan jauhkan.
4. **Daya 5V dari USB kurang kuat** saat banyak modul menyala. Coba adaptor 5V 1 A atau kapasitor 100 µF di rel 5V dekat sensor.

Cara membuktikan:

1. Upload `PowerGuard.ino` dan buka Serial Monitor.
2. Ketik `220` lalu Enter. Status AMAN, relay diam. Amati suhu selama 1 menit.
3. Ketik `250` lalu Enter. Status TRIP, relay dan buzzer menyala. Amati apakah suhu menjadi ERR.

Kalau stabil di 220 tapi ERR di 250, penyebabnya adalah relay dan buzzer. Kalau ERR di keduanya, periksa kontak kabel sensor.

Untuk memisahkan penyebab lain, matikan modul opsional di `PowerGuard.ino`:

```cpp
#define PAKAI_RTC 0
#define PAKAI_SD  0
```

Firmware sudah mencoba membaca suhu sampai 3 kali dan menginisialisasi ulang bus sensor, tetapi itu hanya mengatasi gangguan sesaat.

## LCD

| Gejala | Solusi |
|---|---|
| Layar menyala tapi hanya baris kotak atau kosong | Putar trimmer biru di belakang modul I2C. Cek alamat di kode (`0x27` atau `0x3F`). Cek SDA ke A4 dan SCL ke A5 |
| Tulisan acak | Kabel I2C kendur. Pastikan solder pin modul I2C rapi |
| Sketch tes menampilkan "Halo" tapi firmware utama tidak | Alamat LCD di kode berbeda dari alamat asli. Samakan |

Cara mengecek alamat: upload `ComponentTest.ino`, lihat hasil "Scan I2C" di Serial Monitor.

## Relay

| Gejala | Solusi |
|---|---|
| Tidak ada bunyi klik | Cek VCC, GND, dan IN (D7) modul |
| Beban menyala saat TRIP dan mati saat AMAN | Modul aktif HIGH. Ubah `RELAY_AKTIF_LOW` menjadi `false` |
| Klik tapi beban tidak pernah menyala | Cek `COM` dan `NC`. Pastikan kabel di `NC`, bukan `NO` |

## LED dan buzzer

| Gejala | Solusi |
|---|---|
| LED tidak menyala | Polaritas terbalik. Kaki panjang (anoda) ke sisi resistor |
| Buzzer diam | Polaritas terbalik. Pastikan buzzer **aktif** (yang pasif butuh `tone()`) |

## Upload kode

| Gejala | Solusi |
|---|---|
| Upload gagal atau program tidak berjalan | Pastikan tidak ada kabel di pin D0 dan D1. Pilih board dan port yang benar |
| Upload gagal saat HLK-PM01 tersambung | Lepas 5V dari HLK, pakai USB saja saat upload |

## MicroSD dan RTC

| Gejala | Solusi |
|---|---|
| `SD: GAGAL` | Format kartu FAT32. Cek kabel CS ke D10, MOSI D11, MISO D12, SCK D13. Cek VCC 5V |
| `RTC: GAGAL` | Cek SDA dan SCL. Cek baterai CR2032 |
| Waktu di log salah | Waktu RTC diatur dari waktu kompilasi saat RTC kehilangan daya. Upload ulang di komputer dengan jam yang benar |

Kalau RTC dan SD tidak dipakai, matikan dengan `PAKAI_RTC` dan `PAKAI_SD` bernilai `0`, dan cabut kabel VCC modulnya.

## Tegangan

| Gejala | Solusi |
|---|---|
| Tegangan terbaca sekitar 0 V dan status TRIP | Wajar tanpa listrik PLN. Pakai mode uji (ketik angka di Serial Monitor) |
| Angka tegangan tidak sesuai alat ukur | Nilai `KALIBRASI` belum diatur. Lihat [kalibrasi](04-pengujian-dan-kalibrasi.md) |
| Tegangan terbaca acak | Pastikan A0 tersambung ke OUT modul ZMPT101B. Pin analog yang menggantung membaca angka acak |

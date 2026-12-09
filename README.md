# PowerGuard

| Nama | NPM |
|---|---|
| Muhammad Faiz akbar | 2404111010059 |
| Salsa Meizira | ## |
| Rafid Muyassar | ## |


Alat proteksi listrik berbasis Arduino Uno. PowerGuard memantau **tegangan listrik PLN** dan **suhu**, lalu memutus beban lewat relay dan membunyikan alarm kalau nilainya keluar dari batas aman.

> **Peringatan keselamatan.** Proyek ini menyentuh listrik 220V yang bisa menyebabkan sengatan dan kebakaran. PowerGuard adalah **proyek belajar** dan **bukan pengganti** MCB, RCD, atau perangkat proteksi bersertifikat. Baca [docs/05-listrik-220v.md](docs/05-listrik-220v.md) sebelum menyentuh bagian 220V, dan minta orang yang paham listrik memeriksanya sebelum dicolok.

## Fitur

- Pengukuran tegangan AC (nilai RMS) dengan sensor **ZMPT101B**.
- Pengukuran suhu dengan **DS18B20**.
- **Relay** memutus beban lewat kontak NC saat kondisi berbahaya.
- Indikator **LED hijau** (aman) dan **LED merah** (bahaya), serta **buzzer**.
- Tampilan nilai dan status di **LCD 16x2 I2C**.
- Pencatatan kejadian TRIP, PULIH, dan data berkala ke **MicroSD** dengan waktu dari **RTC DS3231** (opsional, bisa dimatikan).
- **Mode uji tanpa listrik PLN:** ketik angka tegangan di Serial Monitor untuk menguji logika proteksi.
- Perlindungan salah trip: relay baru memutus setelah 3 pembacaan buruk berturut-turut, dan sensor suhu yang lepas dianggap bahaya.

## Batas bawaan

| Parameter | Batas aman |
|---|---|
| Tegangan | 200 V sampai 235 V |
| Suhu | di bawah 45 °C |
| Sensor suhu lepas | dianggap bahaya |

Semua batas ada di bagian pengaturan `PowerGuard.ino` dan bisa diubah.

## Struktur repo

```
powerguard/
├── README.md
├── LICENSE
├── firmware/
│   ├── PowerGuard/PowerGuard.ino         firmware utama
│   └── ComponentTest/ComponentTest.ino   sketch tes semua komponen
├── simulation/
│   └── tinkercad/powerguard_tinkercad.ino  kode simulasi Tinkercad
└── docs/
    ├── 01-komponen.md
    ├── 02-pinout-dan-wiring.md
    ├── 03-panduan-perakitan.md
    ├── 04-pengujian-dan-kalibrasi.md
    ├── 05-listrik-220v.md
    ├── 06-troubleshooting.md
    └── 07-simulasi-tinkercad.md
```

## Mulai cepat

1. Siapkan komponen dari [daftar komponen](docs/01-komponen.md).
2. Instal library di Arduino IDE (**Sketch > Include Library > Manage Libraries**):
   - LiquidCrystal I2C (Frank de Brabander)
   - OneWire
   - DallasTemperature
   - RTClib (Adafruit)
   - SD (bawaan Arduino IDE)
3. Rakit rangkaian tegangan rendah mengikuti [panduan perakitan](docs/03-panduan-perakitan.md) dan [pinout](docs/02-pinout-dan-wiring.md). **Jangan menyambung listrik PLN dulu.**
4. Upload `firmware/ComponentTest/ComponentTest.ino` dan cek semua komponen lewat Serial Monitor (9600 baud).
5. Upload `firmware/PowerGuard/PowerGuard.ino`. Uji logika proteksi dengan mengetik `220` (aman) dan `250` (trip) di Serial Monitor.
6. Bagian listrik PLN dan kalibrasi hanya dikerjakan setelah semua langkah di atas lolos, mengikuti [docs/05-listrik-220v.md](docs/05-listrik-220v.md).

Ingin mencoba tanpa perangkat keras? Pakai [simulasi Tinkercad](docs/07-simulasi-tinkercad.md).

## Ringkasan pin

| Fungsi | Pin Arduino |
|---|---|
| ZMPT101B (keluaran sinyal) | A0 |
| LCD I2C dan RTC (SDA, SCL) | A4, A5 |
| DS18B20 (data) | D2 |
| LED hijau | D4 |
| LED merah | D5 |
| Buzzer aktif | D6 |
| Relay (IN) | D7 |
| MicroSD (CS, MOSI, MISO, SCK) | D10, D11, D12, D13 |

Detail lengkap ada di [docs/02-pinout-dan-wiring.md](docs/02-pinout-dan-wiring.md).

## Status proyek

- Logika proteksi, relay, LED, buzzer, LCD, dan sensor suhu sudah diuji dengan tegangan yang diketik lewat Serial Monitor.
- Kalibrasi ZMPT101B dengan listrik PLN asli **belum dikerjakan**. Nilai `KALIBRASI` masih 1.0, jadi angka tegangan belum akurat.
- RTC dan MicroSD bersifat opsional. Keduanya bisa dimatikan lewat `#define PAKAI_RTC 0` dan `#define PAKAI_SD 0`.
- Ada masalah yang diketahui pada pembacaan suhu. Lihat [troubleshooting](docs/06-troubleshooting.md).

## Lisensi

MIT. Lihat [LICENSE](LICENSE).

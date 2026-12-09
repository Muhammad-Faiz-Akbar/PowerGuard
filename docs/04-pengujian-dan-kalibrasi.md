# 04. Pengujian dan kalibrasi

## 1. Uji logika proteksi tanpa listrik PLN

Firmware punya mode uji: angka yang diketik di Serial Monitor dipakai sebagai tegangan.

1. Upload `firmware/PowerGuard/PowerGuard.ino`.
2. Buka Serial Monitor (9600 baud, line ending boleh `Newline` atau `No line ending`).
3. Ketik angka tegangan lalu Enter.

| Ketikan | Hasil yang diharapkan |
|---|---|
| `220` | Status AMAN, LED hijau menyala, relay diam |
| `250` | Status TRIP: TEGANGAN, LED merah menyala, buzzer berbunyi, relay klik |
| `150` | Status TRIP: TEGANGAN |
| `0` | Kembali membaca ZMPT101B asli |

Tanpa listrik PLN, ZMPT101B membaca sekitar 0 V sehingga status TRIP itu wajar. Karena itu mode uji ini perlu.

Uji suhu: panaskan sensor DS18B20 (genggam erat atau dekatkan ke sumber hangat yang aman) sampai di atas 45 °C. Status harus berubah menjadi TRIP: SUHU. Cabut kabel data sensor untuk menguji TRIP: SENSOR.

## 2. Alternatif uji ZMPT101B yang lebih aman

Kalau tidak ingin menyentuh listrik PLN, pakai adaptor tertutup berkeluaran **AC** 9V atau 12V (bukan DC) ke terminal sisi tinggi ZMPT101B. Nilai RMS mentah di Serial Monitor akan naik dan tidak nol. Hasil ini hanya membuktikan sensor bekerja, bukan untuk kalibrasi 220V.

## 3. Kalibrasi dengan listrik PLN

Kerjakan hanya setelah sisi 220V dirakit dan diperiksa mengikuti [docs/05-listrik-220v.md](05-listrik-220v.md).

Rumus: `tegangan asli = RMS mentah x KALIBRASI`.

1. Biarkan `KALIBRASI = 1.0`, upload, dan buka Serial Monitor. Catat nilai **RMS mentah**.
2. Ukur tegangan sebenarnya. Cara paling aman: alat ukur colok (plug-in volt atau watt meter) yang menampilkan tegangan di layarnya. Jangan menusuk stop kontak dengan probe multimeter.
3. Hitung: `KALIBRASI = tegangan terukur / RMS mentah`.
   Contoh: tegangan 220 V dan RMS mentah 440, maka `KALIBRASI = 0.5`.
4. Isi nilainya di `PowerGuard.ino`, upload ulang.
5. Kalau angka masih meleset, putar trimmer biru di modul ZMPT101B sedikit demi sedikit lalu ulangi langkah 1 sampai 4.

## 4. Tes kartu SD

Setelah beberapa kali TRIP dan PULIH, keluarkan kartu SD dan buka `LOG.CSV` di komputer. Format kolom:

```
waktu,peristiwa,tegangan_V,suhu_C
2026-12-01 10:15:03,TRIP,250,27.5
2026-12-01 10:15:20,PULIH,220,27.5
2026-12-01 10:16:00,DATA,220,27.4
```

Catatan: kalau RTC dimatikan, kolom waktu berisi `ms:<milidetik sejak menyala>`.

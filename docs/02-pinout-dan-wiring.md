# 02. Pinout dan wiring (sisi tegangan rendah)

Semua sambungan di dokumen ini memakai 5V dari Arduino. Tidak ada listrik PLN.

## Ringkasan pin Arduino

| Pin | Terhubung ke |
|---|---|
| 5V | Rel `+` breadboard |
| GND | Rel `−` breadboard |
| A0 | ZMPT101B OUT |
| A4 (SDA) | LCD SDA dan RTC SDA |
| A5 (SCL) | LCD SCL dan RTC SCL |
| D2 | DS18B20 data |
| D4 | LED hijau (lewat resistor 220 Ω) |
| D5 | LED merah (lewat resistor 220 Ω) |
| D6 | Buzzer aktif + |
| D7 | Relay IN |
| D10 | MicroSD CS |
| D11 | MicroSD MOSI |
| D12 | MicroSD MISO |
| D13 | MicroSD SCK |

Jangan memakai D0 dan D1: keduanya dipakai komunikasi USB.

## LCD I2C dan RTC (satu jalur I2C)

LCD dan RTC berbagi A4 dan A5. Keduanya aman karena alamatnya berbeda (LCD `0x27`, RTC `0x68`).

Cara menyambung: pakai satu kolom kosong di breadboard sebagai titik temu.

| Titik temu | Tersambung ke |
|---|---|
| Kolom SDA | A4, SDA LCD, SDA RTC |
| Kolom SCL | A5, SCL LCD, SCL RTC |
| Rel `+` | 5V, VCC LCD, VCC RTC |
| Rel `−` | GND, GND LCD, GND RTC |

Pin `32K` dan `SQW` pada modul RTC dibiarkan kosong.

## MicroSD

| Pin modul | Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| CS | D10 |
| MOSI | D11 |
| MISO | D12 |
| SCK | D13 |

Kartu harus diformat FAT32.

## LED dan buzzer

| Komponen | Sambungan |
|---|---|
| LED hijau | D4 ke resistor 220 Ω ke kaki panjang LED. Kaki pendek ke GND |
| LED merah | D5 ke resistor 220 Ω ke kaki panjang LED. Kaki pendek ke GND |
| Buzzer aktif | Kaki `+` (panjang) ke D6. Kaki `−` ke GND |

## DS18B20

| Kabel | Sambungan |
|---|---|
| Merah | 5V |
| Hitam | GND |
| Kuning atau putih (data) | **D2** |

Pasang resistor **4,7 kΩ** antara kabel data dan 5V. Komponen ini terpisah dari sensor, bukan kabel jumper. Satu kaki satu kolom dengan kabel data, kaki satunya satu kolom dengan kabel merah.

## Modul relay

| Pin modul | Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| IN | D7 |

Sisi kontak: `COM` ke jalur sumber, `NC` ke beban. Dengan kontak NC, beban menyala normal dan terputus saat relay aktif (TRIP). Untuk uji awal, pakai LED kecil lewat resistor 220 Ω, bukan listrik PLN.

## ZMPT101B (sisi rendah)

| Pin modul | Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| OUT | A0 |

Sisi tinggi modul (terminal sekrup) dihubungkan ke jalur 220V mengikuti [docs/05-listrik-220v.md](05-listrik-220v.md). Jangan disentuh sebelum itu.

## Catatan pasokan daya

- Saat upload kode, pakai USB.
- Kalau Arduino dihidupkan dari HLK-PM01, **jangan sambungkan USB dan HLK ke Arduino sekaligus**.
- Total arus rangkaian sekitar 0,3 A (lebih ringan tanpa RTC dan SD). HLK-PM01 maksimal 0,6 A.

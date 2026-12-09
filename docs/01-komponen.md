# 01. Daftar komponen

## Komponen utama

| Jumlah | Komponen | Catatan |
|---|---|---|
| 1 | Arduino Uno R3 | Papan utama |
| 1 | Breadboard | Untuk sisi tegangan rendah |
| 1 | LCD 16x2 dengan modul I2C | Alamat umumnya `0x27`, kadang `0x3F` |
| 1 | Sensor suhu DS18B20 | Versi probe tahan air dengan 3 kabel juga bisa |
| 1 | Resistor 4,7 kΩ | Pull-up jalur data DS18B20 (10 kΩ kadang cukup, tapi 4,7 kΩ lebih andal) |
| 1 | Modul sensor tegangan ZMPT101B | Keluaran sinyal AC, perlu kalibrasi |
| 1 | Modul relay 5V (1 kanal) | Umumnya aktif saat sinyal LOW |
| 1 | LED hijau | Status aman |
| 1 | LED merah | Status bahaya |
| 2 | Resistor 220 Ω | Untuk kedua LED |
| 1 | Buzzer aktif 5V | Cukup `digitalWrite`, tidak perlu `tone()` |
| - | Kabel jumper | Male-male dan male-female |

## Komponen opsional

| Jumlah | Komponen | Catatan |
|---|---|---|
| 1 | RTC DS3231 dengan baterai CR2032 | Waktu untuk log. Berbagi jalur I2C dengan LCD |
| 1 | Modul MicroSD dan kartu FAT32 | Menyimpan `LOG.CSV` |
| 1 | Kapasitor elektrolit 100 µF | Di rel 5V dekat sensor suhu untuk meredam gangguan |

## Komponen sisi 220V

| Jumlah | Komponen | Catatan |
|---|---|---|
| 1 | Inlet IEC C14 dengan sekring dan saklar | Pintu masuk listrik |
| 1 | Sekring kaca 1 A | Untuk laci sekring inlet |
| 1 | Modul HLK-PM01 (AC 100-240V ke 5V 0,6A) | Menghidupkan Arduino tanpa USB |
| 1 | Terminal block 6 posisi | Membagi jalur fase dan netral. Setiap posisi terpisah, perlu kabel penghubung |
| 1 | Kotak proyek tertutup (ABS) | Bukan kotak bening yang terbuka |
| 1 | Kabel power dengan steker dan konektor C13 | Harus utuh |
| - | Kabel 220V berinsulasi tebal (mis. NYAF 0,75 mm²) | Jangan memakai kabel jumper untuk jalur 220V |
| - | Konektor spade atau ferrule, heat shrink | Menutup semua logam telanjang |

## Alat

Multimeter, obeng kecil, solder (untuk pin HLK-PM01), pengupas kabel, dan laptop dengan Arduino IDE.

## Beban uji

Untuk demonstrasi relay tanpa listrik PLN, cukup LED kecil lewat resistor 220 Ω. Untuk sisi 220V, mulai tanpa beban, lalu bohlam 5 sampai 10 W dengan fitting lampu. Jangan memakai kipas, pemanas, atau charger sebagai beban uji.

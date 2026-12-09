# 07. Simulasi di Tinkercad Circuits

Tinkercad Circuits tidak punya sensor ZMPT101B, DS18B20, RTC, atau MicroSD, dan tidak menyediakan format impor rangkaian. Rangkaian dirakit manual dengan komponen pengganti, dengan nomor pin yang sama seperti alat asli.

Kode simulasi ada di [`simulation/tinkercad/powerguard_tinkercad.ino`](../simulation/tinkercad/powerguard_tinkercad.ino). Di Tinkercad: **Code > mode Text**, lalu tempel kodenya.

## Komponen pengganti

| Alat asli | Di Tinkercad |
|---|---|
| ZMPT101B | Potensiometer (tengah ke A0) |
| DS18B20 | Temperature Sensor TMP36 (Vout ke A1) |
| LCD I2C | LCD 16 x 2 (I2C) |
| Modul relay | Relay SPDT + transistor NPN 2N2222 + dioda 1N4007 + resistor 1 kΩ |
| Buzzer aktif | Piezo |
| LED hijau dan merah | LED + resistor 220 Ω |
| Listrik PLN dan beban | Power Supply (set 5 sampai 9 V) + Light Bulb |

## Wiring

| Bagian | Sambungan |
|---|---|
| Potensiometer | Kiri ke GND, tengah ke A0, kanan ke 5V |
| TMP36 (sisi datar menghadap Anda) | Kiri ke 5V, tengah ke A1, kanan ke GND |
| LCD I2C | GND, VCC (5V), SDA ke A4, SCL ke A5 |
| LED hijau | D4 ke resistor 220 Ω ke kaki panjang, kaki pendek ke GND |
| LED merah | D5 ke resistor 220 Ω ke kaki panjang, kaki pendek ke GND |
| Piezo | + ke D6, − ke GND |

### Driver relay

1. D7 ke resistor 1 kΩ ke kaki **Base** transistor NPN.
2. **Emitter** transistor ke GND.
3. **Collector** transistor ke salah satu pin koil relay.
4. Pin koil lainnya ke 5V.
5. Dioda 1N4007 paralel dengan koil, garis putih ke sisi 5V.
6. Beban: Power Supply `+` ke `COM`, `NC` ke bohlam, bohlam ke Power Supply `−`.

Dengan kontak NC, bohlam menyala saat aman dan mati saat TRIP.

### Pin relay di Tinkercad

Relay bawaan Tinkercad (misalnya LU-5-R) memakai pin bernomor, bukan nama COM/NC/NO. Dari simbol di badan relay: dua pin koil di kolom tengah, pin `COM` di kolom kanan (dua pin kanan terhubung), `NC` di kiri bawah, `NO` di kiri atas. Cek dengan simulasi: bohlam harus menyala saat status AMAN. Kalau terbalik, pindahkan kabel ke pin kiri satunya.

## Pengujian

| Aksi | Hasil |
|---|---|
| Potensiometer di tengah | Status AMAN, LED hijau menyala, bohlam menyala |
| Potensiometer penuh ke kiri (180 V) atau kanan (250 V) | TRIP, LED merah, piezo berbunyi, bohlam mati |
| Klik TMP36 dan geser suhu di atas 45 °C | TRIP |

## Tips

- LCD kosong: samakan alamat `0x20` atau `0x27` di kode dengan properti Address pada LCD.
- Piezo di Tinkercad hanya berbunyi dengan `tone()`, bukan `digitalWrite`.
- Warna kabel hanya untuk memudahkan, boleh diganti.

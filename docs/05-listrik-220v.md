# 05. Listrik 220V: perakitan dan keselamatan

> **Baca dulu.** Bagian ini berbahaya. Kesalahan kecil bisa menyebabkan sengatan listrik atau kebakaran. Kerjakan hanya kalau Anda memahami risikonya, dan **minta orang yang paham listrik** (guru, dosen, teknisi) **memeriksa rangkaian sebelum dicolok**. PowerGuard adalah proyek belajar, bukan pengganti MCB atau RCD.

Sisi tegangan rendah (5V) harus sudah lolos semua tes di [panduan perakitan](03-panduan-perakitan.md) sebelum bagian ini dikerjakan.

## Aturan dasar

- Kerjakan **hanya saat steker tercabut**.
- Stop kontak di Indonesia tidak berpolaritas pasti, jadi fase dan netral bisa tertukar. **Anggap kedua kabel 220V sama-sama berbahaya.**
- Pakai **kabel 220V berinsulasi tebal** (mis. NYAF 0,75 mm²). Jangan pakai kabel jumper.
- Tutup semua logam telanjang dengan konektor berinsulasi atau heat shrink.
- Pasang **sekring** di jalur masuk (1 A untuk modul-modul kecil).
- Semua sambungan 220V berada di **kotak tertutup** dari plastik ABS yang disekrup. Bukan kotak bening yang terbuka.
- Pisahkan fisik bagian 220V dari bagian 5V. Paling aman: satu kotak untuk sisi 220V, dan hanya kabel tegangan rendah yang keluar dari kotak itu.
- Colok dan cabut dengan tangan kering. Jangan menyentuh rangkaian saat tercolok.
- Gunakan stop kontak yang terhubung ke pengaman (MCB).
- Mulai **tanpa beban**. Beban pertama: bohlam 5 sampai 10 W.

## Alur listrik

```
Steker ke stop kontak
        |
Inlet IEC (sekring + saklar)
        |
Terminal block (bus L dan bus N)
   |            |             |
HLK-PM01     ZMPT101B       Relay
(AC -> 5V)   (sisi tinggi)  (COM dari bus L, NC ke beban)
   |            |
Arduino 5V   Pin A0 (sinyal tegangan rendah)
```

## Langkah merakit

1. **Pasang sekring 1 A** di laci sekring inlet.
2. **Identifikasi pin inlet dengan multimeter** (mode beep, steker tercabut). Lepas sekring, ukur dari tiap bilah di dalam inlet ke tab di belakang. Cari tab yang tersambung lewat sekring dan saklar, tab yang langsung, dan tab ground (E). Jangan menebak dari foto atau gambar.
3. **Sambungkan ke terminal block.** Dari tab keluaran sekring dan saklar ke terminal **1**. Dari tab bilah satunya ke terminal **4**.
4. **Buat bus L dan N.** Setiap posisi terminal block terpisah satu sama lain. Hubungkan terminal 1, 2, 3 dengan kabel penghubung (bus L), dan terminal 4, 5, 6 (bus N).
5. **HLK-PM01.** Pin `AC` pertama ke terminal 2 (L), pin `AC` kedua ke terminal 5 (N). Dari `+Vo` dan `−Vo` tarik kabel tegangan rendah ke Arduino. Pin modul ini berupa pin tembus papan, jadi kabel perlu disolder. Pasang kapasitor 100 µF di keluaran 5V.
6. **ZMPT101B sisi tinggi** ke terminal 2 (L) dan terminal 5 (N), paralel dengan HLK. Sisi rendah tetap ke 5V, GND, A0.
7. **Relay:** `COM` ke terminal 3 (L). Kabel `NC` dan keluaran netral untuk beban dibiarkan terbuka dan ditutup isolasi sampai ada beban.
8. **Ground (E) inlet.** Kalau kotak seluruhnya plastik, jangan disambung dan tutup rapat tab-nya. Kalau ada bagian logam yang tersentuh, hubungkan ke bagian logam itu.
9. **Cek tanpa listrik.** Ukur antara bus L dan bus N: tidak boleh berbunyi beep atau mendekati 0 Ω (artinya tidak ada korsleting).
10. Pasang semua ke dalam kotak, pasang penahan kabel, tutup dan sekrup kotaknya.

## Daya Arduino dari HLK-PM01

- HLK-PM01 menghasilkan 5V maksimal 0,6 A. Rangkaian ini membutuhkan sekitar 0,3 A.
- Sambungkan `+Vo` ke pin `5V` Arduino dan `−Vo` ke GND.
- **Jangan sambungkan USB dan HLK ke Arduino pada saat yang sama.** Upload kode dengan USB, lalu cabut USB sebelum menyambung HLK.

## Tes pertama dengan listrik PLN

1. Semua tertutup, diperiksa orang yang paham listrik.
2. Tanpa beban. Colok dengan tangan kering dan jangan menyentuh apa pun di dalam kotak.
3. LCD harus hidup. Nilai tegangan belum akurat sebelum kalibrasi.
4. Cabut steker sebelum menyentuh apa pun.
5. Kalibrasi mengikuti [docs/04-pengujian-dan-kalibrasi.md](04-pengujian-dan-kalibrasi.md).

## Alternatif tanpa listrik PLN

Kalau belum siap, bagian ini bisa dilewati. Logika proteksi, relay, alarm, dan log sudah bisa didemonstrasikan dengan mode uji Serial Monitor, dengan LED sebagai beban relay, atau dengan adaptor DC 12V tertutup dan lampu 12V. Lihat [pengujian](04-pengujian-dan-kalibrasi.md).

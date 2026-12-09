// PowerGuard - firmware utama
// Proteksi tegangan dan suhu dengan relay, alarm, tampilan LCD, dan log opsional ke MicroSD.
// Fitur:
//   - RTC DS3231 dan log ke kartu MicroSD (bisa dimatikan lewat saklar)
//   - pembacaan suhu dengan percobaan ulang supaya gangguan sesaat tidak langsung jadi ERR
//   - mode uji tegangan lewat Serial Monitor (ketik angka, mis. 250, lalu Enter; 0 = kembali normal)
//
// Library yang perlu diinstal:
//   - LiquidCrystal I2C (Frank de Brabander)
//   - OneWire
//   - DallasTemperature
//   - RTClib (Adafruit)
//   - SD (bawaan Arduino IDE)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ===================== SAKLAR FITUR =====================
// 1 = aktif, 0 = mati. Kalau suhu error, set keduanya 0 untuk membuktikan penyebabnya.
#define PAKAI_RTC 1
#define PAKAI_SD  1

// 1 = pakai sensor ZMPT101B, 0 = pakai potensiometer di A0 (untuk uji tanpa listrik PLN)
#define PAKAI_ZMPT 1

#if PAKAI_RTC
#include <RTClib.h>
#endif
#if PAKAI_SD
#include <SPI.h>
#include <SD.h>
#endif

// ===================== PENGATURAN =====================

// Alamat LCD I2C: umumnya 0x27, kadang 0x3F
const uint8_t ALAMAT_LCD = 0x27;

// Kebanyakan modul relay aktif saat sinyal LOW. Ganti ke false kalau modul Anda aktif HIGH.
const bool RELAY_AKTIF_LOW = true;

// Faktor kalibrasi ZMPT101B: tegangan asli (V) = RMS mentah x KALIBRASI.
const float KALIBRASI = 1.0;

// Batas aman
const float TEGANGAN_MIN = 200.0;
const float TEGANGAN_MAX = 235.0;
const float SUHU_MAX     = 45.0;

// Berapa kali pembacaan buruk berturut-turut sebelum relay memutus (menghindari salah trip)
const int BATAS_HITUNG = 3;

// Catat data berkala ke kartu SD tiap 60 detik
const unsigned long INTERVAL_LOG_MS = 60000UL;

// ======================== PIN =========================
const int pinTegangan = A0;
const int pinSuhuData = 2;
const int pinLedHijau = 4;
const int pinLedMerah = 5;
const int pinBuzzer   = 6;
const int pinRelay    = 7;
const int pinSD_CS    = 10;
// LCD dan RTC memakai A4 (SDA) dan A5 (SCL); SD memakai D11, D12, D13

// ===================== OBJEK & STATE ==================
LiquidCrystal_I2C lcd(ALAMAT_LCD, 16, 2);
OneWire oneWire(pinSuhuData);
DallasTemperature sensors(&oneWire);

#if PAKAI_RTC
RTC_DS3231 rtc;
#endif

int hitungBahaya = 0;
float rmsMentah = 0;
int teganganUji = -1;          // -1 = pakai sensor asli
bool sdSiap = false;
bool rtcSiap = false;
bool tripSebelumnya = false;
unsigned long logTerakhir = 0;

// ===================== FUNGSI BANTU ===================

// Menulis teks ke satu baris LCD dan menghapus sisa karakter lama
void tulisBaris(int baris, const char* teks) {
  lcd.setCursor(0, baris);
  int n = 0;
  while (teks[n] != '\0' && n < 16) {
    lcd.print(teks[n]);
    n++;
  }
  while (n < 16) {
    lcd.print(' ');
    n++;
  }
}

// putus = true: relay aktif sehingga kontak NC terbuka dan beban mati
void setRelayPutus(bool putus) {
  bool tulisLow = (putus == RELAY_AKTIF_LOW);
  digitalWrite(pinRelay, tulisLow ? LOW : HIGH);
}

// Mengembalikan tegangan AC (V, nilai RMS)
float bacaTegangan() {
#if PAKAI_ZMPT
  long jumlah = 0;
  long jumlahKuadrat = 0;
  long n = 0;
  unsigned long mulai = millis();

  // 100 ms = 5 siklus listrik 50 Hz
  while (millis() - mulai < 100) {
    int d = analogRead(pinTegangan) - 512;  // buang offset DC sekitar 2,5V
    jumlah += d;
    jumlahKuadrat += (long)d * d;
    n++;
  }

  double rata = (double)jumlah / n;
  double varians = (double)jumlahKuadrat / n - rata * rata;
  if (varians < 0) varians = 0;

  rmsMentah = sqrt(varians);
  return rmsMentah * KALIBRASI;
#else
  rmsMentah = analogRead(pinTegangan);
  return map(analogRead(pinTegangan), 0, 1023, 180, 250);
#endif
}

// Suhu dengan percobaan ulang. Hasil DEVICE_DISCONNECTED_C berarti sensor tidak terbaca.
float bacaSuhu() {
  float t = DEVICE_DISCONNECTED_C;
  for (int percobaan = 0; percobaan < 3; percobaan++) {
    sensors.requestTemperatures();
    t = sensors.getTempCByIndex(0);
    if (t != DEVICE_DISCONNECTED_C) return t;
    delay(100);
    if (percobaan == 1) {
      sensors.begin();                // inisialisasi ulang bus sensor
      sensors.setResolution(10);
    }
  }
  return t;
}

void catatLog(const char* jenis, float teg, float suhu, bool sensorError) {
#if PAKAI_SD
  if (!sdSiap) return;
  File f = SD.open("LOG.CSV", FILE_WRITE);
  if (!f) return;

  char waktu[22];
  bool adaWaktu = false;
#if PAKAI_RTC
  if (rtcSiap) {
    DateTime t = rtc.now();
    snprintf(waktu, sizeof(waktu), "%04d-%02d-%02d %02d:%02d:%02d",
             t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second());
    adaWaktu = true;
  }
#endif
  if (!adaWaktu) snprintf(waktu, sizeof(waktu), "ms:%lu", millis());

  f.print(waktu);
  f.print(',');
  f.print(jenis);
  f.print(',');
  f.print(teg, 0);
  f.print(',');
  if (sensorError) f.print("ERR");
  else f.print(suhu, 1);
  f.println();
  f.close();
#endif
}

void cekPerintahSerial() {
  if (Serial.available()) {
    int v = Serial.parseInt();
    while (Serial.available()) Serial.read();
    if (v > 0) {
      teganganUji = v;
      Serial.print("[UJI] Tegangan dipaksa ke ");
      Serial.println(v);
    } else {
      teganganUji = -1;
      Serial.println("[UJI] Kembali membaca ZMPT101B");
    }
  }
}

// ======================== SETUP =======================
void setup() {
  Serial.begin(9600);
  Serial.setTimeout(30);

  // Pastikan relay dalam keadaan "tidak memutus" sebelum pin dijadikan output
  setRelayPutus(false);
  pinMode(pinRelay, OUTPUT);
  setRelayPutus(false);

  pinMode(pinLedHijau, OUTPUT);
  pinMode(pinLedMerah, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);
  digitalWrite(pinBuzzer, LOW);

  lcd.init();
  lcd.backlight();
  tulisBaris(0, "PowerGuard");
  tulisBaris(1, "Memulai...");

  sensors.begin();
  sensors.setResolution(10);  // lebih cepat, cukup akurat (sekitar 0,25 C)

#if PAKAI_RTC
  rtcSiap = rtc.begin();
  if (rtcSiap && rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
#endif

#if PAKAI_SD
  sdSiap = SD.begin(pinSD_CS);
  if (sdSiap && !SD.exists("LOG.CSV")) {
    File f = SD.open("LOG.CSV", FILE_WRITE);
    if (f) {
      f.println("waktu,peristiwa,tegangan_V,suhu_C");
      f.close();
    }
  }
#endif

  // Inisialisasi ulang sensor suhu setelah RTC dan SD siap
  sensors.begin();
  sensors.setResolution(10);

  Serial.print("DS18B20 terdeteksi: ");
  Serial.println(sensors.getDeviceCount());
  Serial.print("RTC: ");
  Serial.print(rtcSiap ? "OK" : "tidak aktif");
  Serial.print(" | SD: ");
  Serial.println(sdSiap ? "OK" : "tidak aktif");

  char info[20];
  snprintf(info, sizeof(info), "SD:%c RTC:%c", sdSiap ? '1' : '0', rtcSiap ? '1' : '0');
  tulisBaris(1, info);

  delay(1500);
  lcd.clear();
}

// ======================== LOOP ========================
void loop() {
  cekPerintahSerial();

  float tegangan = (teganganUji >= 0) ? teganganUji : bacaTegangan();
  if (teganganUji >= 0) rmsMentah = 0;

  float suhu = bacaSuhu();
  bool sensorError = (suhu == DEVICE_DISCONNECTED_C);

  bool teganganBahaya = (tegangan < TEGANGAN_MIN || tegangan > TEGANGAN_MAX);
  bool suhuBahaya = (!sensorError && suhu > SUHU_MAX);
  bool bahayaSekarang = (teganganBahaya || suhuBahaya || sensorError);

  if (bahayaSekarang) {
    if (hitungBahaya < BATAS_HITUNG) hitungBahaya++;
  } else {
    hitungBahaya = 0;
  }
  bool trip = (hitungBahaya >= BATAS_HITUNG);

  // Baris 1: nilai pengukuran
  char suhuStr[10];
  if (sensorError) {
    strcpy(suhuStr, "ERR");
  } else {
    dtostrf(suhu, 4, 1, suhuStr);
    strcat(suhuStr, "C");
  }
  char baris0[24];
  snprintf(baris0, sizeof(baris0), "V:%dV T:%s", (int)tegangan, suhuStr);
  tulisBaris(0, baris0);

  // Baris 2: status
  if (trip) {
    if (sensorError)         tulisBaris(1, "TRIP: SENSOR");
    else if (suhuBahaya)     tulisBaris(1, "TRIP: SUHU");
    else                     tulisBaris(1, "TRIP: TEGANGAN");
  } else if (bahayaSekarang) {
    tulisBaris(1, "MEMERIKSA...");
  } else {
    tulisBaris(1, "STATUS: AMAN");
  }

  // Aksi
  setRelayPutus(trip);
  digitalWrite(pinLedHijau, trip ? LOW : HIGH);
  digitalWrite(pinLedMerah, trip ? HIGH : LOW);
  digitalWrite(pinBuzzer, trip ? HIGH : LOW);

  // Pencatatan ke kartu SD
  if (trip && !tripSebelumnya) catatLog("TRIP", tegangan, suhu, sensorError);
  if (!trip && tripSebelumnya) catatLog("PULIH", tegangan, suhu, sensorError);
  if (millis() - logTerakhir >= INTERVAL_LOG_MS) {
    catatLog("DATA", tegangan, suhu, sensorError);
    logTerakhir = millis();
  }
  tripSebelumnya = trip;

  // Log ke Serial Monitor (9600 baud)
  Serial.print("[DATA] RMS mentah: ");
  Serial.print(rmsMentah, 1);
  Serial.print(" | Tegangan: ");
  Serial.print(tegangan, 0);
  Serial.print("V | Suhu: ");
  if (sensorError) Serial.print("ERR");
  else Serial.print(suhu, 1);
  Serial.print(" | Status: ");
  Serial.println(trip ? "TRIP" : "AMAN");

  delay(200);
}

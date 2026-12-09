// PowerGuard - sketch tes komponen (TANPA listrik PLN)
//
// Library yang diperlukan:
//   - LiquidCrystal I2C (Frank de Brabander)
//   - OneWire
//   - DallasTemperature
//   - RTClib (Adafruit)
//   - SD (sudah bawaan Arduino IDE)
//
// Buka Serial Monitor di 9600 baud. Saat start akan muncul hasil pengecekan:
//   - alamat I2C yang ditemukan (harus ada 0x27 untuk LCD dan 0x68 untuk RTC)
//   - jumlah sensor DS18B20
//   - status RTC dan kartu SD
// Lalu setiap 1,5 detik satu output menyala bergantian:
//   LED hijau -> LED merah -> buzzer -> relay

#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

const uint8_t ALAMAT_LCD = 0x27;        // ganti ke 0x3F kalau LCD tidak merespons
const bool RELAY_AKTIF_LOW = true;      // ganti ke false kalau modul relay aktif HIGH

const int pinTegangan = A0;
const int pinSuhuData = 2;
const int pinLedHijau = 4;
const int pinLedMerah = 5;
const int pinBuzzer   = 6;
const int pinRelay    = 7;
const int pinSD_CS    = 10;

LiquidCrystal_I2C lcd(ALAMAT_LCD, 16, 2);
RTC_DS3231 rtc;
OneWire oneWire(pinSuhuData);
DallasTemperature sensors(&oneWire);

int langkah = 0;

void setRelayPutus(bool putus) {
  bool tulisLow = (putus == RELAY_AKTIF_LOW);
  digitalWrite(pinRelay, tulisLow ? LOW : HIGH);
}

void scanI2C() {
  Serial.println("Scan I2C:");
  byte jumlah = 0;
  for (byte alamat = 1; alamat < 127; alamat++) {
    Wire.beginTransmission(alamat);
    if (Wire.endTransmission() == 0) {
      Serial.print("  ditemukan 0x");
      Serial.println(alamat, HEX);
      jumlah++;
    }
  }
  if (jumlah == 0) Serial.println("  tidak ada perangkat I2C");
}

// Nilai RMS mentah dari ZMPT101B (belum dikalibrasi)
float rmsZMPT() {
  long jumlah = 0;
  long jumlahKuadrat = 0;
  long n = 0;
  unsigned long mulai = millis();
  while (millis() - mulai < 100) {
    int d = analogRead(pinTegangan) - 512;
    jumlah += d;
    jumlahKuadrat += (long)d * d;
    n++;
  }
  double rata = (double)jumlah / n;
  double varians = (double)jumlahKuadrat / n - rata * rata;
  if (varians < 0) varians = 0;
  return sqrt(varians);
}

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

void setup() {
  Serial.begin(9600);

  setRelayPutus(false);
  pinMode(pinRelay, OUTPUT);
  setRelayPutus(false);
  pinMode(pinLedHijau, OUTPUT);
  pinMode(pinLedMerah, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);
  digitalWrite(pinBuzzer, LOW);

  Wire.begin();
  Serial.println("=== Tes komponen PowerGuard ===");
  scanI2C();

  lcd.init();
  lcd.backlight();
  tulisBaris(0, "Tes komponen");

  sensors.begin();
  sensors.setResolution(10);
  Serial.print("DS18B20 terdeteksi: ");
  Serial.println(sensors.getDeviceCount());

  if (rtc.begin()) {
    Serial.println("RTC: OK");
    if (rtc.lostPower()) {
      Serial.println("RTC kehilangan daya, waktu diatur dari waktu kompilasi");
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
  } else {
    Serial.println("RTC: GAGAL (cek kabel SDA/SCL dan baterai)");
  }

  if (SD.begin(pinSD_CS)) {
    Serial.println("SD: OK");
  } else {
    Serial.println("SD: GAGAL (cek kartu FAT32 dan kabel CS ke D10)");
  }

  delay(1500);
}

void loop() {
  langkah = (langkah + 1) % 4;

  digitalWrite(pinLedHijau, langkah == 0 ? HIGH : LOW);
  digitalWrite(pinLedMerah, langkah == 1 ? HIGH : LOW);
  digitalWrite(pinBuzzer,   langkah == 2 ? HIGH : LOW);
  setRelayPutus(langkah == 3);

  const char* namaAktif[] = {"LED hijau", "LED merah", "Buzzer", "Relay"};

  sensors.requestTemperatures();
  float suhu = sensors.getTempCByIndex(0);
  bool sensorError = (suhu == DEVICE_DISCONNECTED_C);

  DateTime sekarang = rtc.now();
  float rms = rmsZMPT();

  char suhuStr[10];
  if (sensorError) {
    strcpy(suhuStr, "ERR");
  } else {
    dtostrf(suhu, 4, 1, suhuStr);
    strcat(suhuStr, "C");
  }

  char baris0[24];
  snprintf(baris0, sizeof(baris0), "T:%s R:%d", suhuStr, (int)rms);
  tulisBaris(0, baris0);

  char baris1[24];
  snprintf(baris1, sizeof(baris1), "%02d:%02d:%02d %s",
           sekarang.hour(), sekarang.minute(), sekarang.second(), namaAktif[langkah]);
  tulisBaris(1, baris1);

  Serial.print("Aktif: ");
  Serial.print(namaAktif[langkah]);
  Serial.print(" | Suhu: ");
  Serial.print(suhuStr);
  Serial.print(" | RMS ZMPT mentah: ");
  Serial.print(rms, 1);
  Serial.print(" | Waktu: ");
  Serial.print(baris1);
  Serial.println();

  delay(1500);
}

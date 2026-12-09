// PowerGuard - kode simulasi untuk Tinkercad Circuits
// Pengganti komponen: potensiometer = ZMPT101B, TMP36 = DS18B20, piezo = buzzer,
// LCD 16x2 (I2C), relay SPDT + transistor NPN + dioda.
// Tempel di Code -> mode Text.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Samakan dengan properti Address pada LCD di kanvas (biasanya 0x20 atau 0x27)
LiquidCrystal_I2C lcd(0x20, 16, 2);

const int pinTegangan = A0;  // potensiometer (pengganti ZMPT101B)
const int pinSuhu     = A1;  // TMP36 (pengganti DS18B20)
const int pinLedHijau = 4;
const int pinLedMerah = 5;
const int pinBuzzer   = 6;   // piezo
const int pinRelay    = 7;   // lewat resistor 1k ke basis transistor NPN

void setup() {
  Serial.begin(9600);

  pinMode(pinLedHijau, OUTPUT);
  pinMode(pinLedMerah, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);
  pinMode(pinRelay, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("PowerGuard Init");
  delay(1500);
  lcd.clear();
}

void loop() {
  // Simulasi tegangan: putaran potensiometer dipetakan ke 180-250 V
  int rawVolt = analogRead(pinTegangan);
  float tegangan = map(rawVolt, 0, 1023, 180, 250);

  // Simulasi suhu: rumus standar TMP36
  int rawTemp = analogRead(pinSuhu);
  float voltageTemp = rawTemp * (5.0 / 1023.0);
  float suhu = (voltageTemp - 0.5) * 100.0;

  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(tegangan, 0);
  lcd.print("V  T:");
  lcd.print(suhu, 1);
  lcd.print("C ");

  bool bahaya = (tegangan < 200 || tegangan > 235 || suhu > 45.0);

  if (bahaya) {
    digitalWrite(pinRelay, HIGH);   // relay aktif: kontak NC terbuka, lampu mati
    digitalWrite(pinLedHijau, LOW);
    digitalWrite(pinLedMerah, HIGH);
    tone(pinBuzzer, 1000);          // piezo di Tinkercad butuh tone()

    lcd.setCursor(0, 1);
    lcd.print("STATUS: TRIP!   ");

    Serial.print("[LOG ALARM] Waktu(ms): ");
    Serial.print(millis());
    Serial.print(" | Tegangan: ");
    Serial.print(tegangan);
    Serial.print("V | Suhu: ");
    Serial.println(suhu);
  } else {
    digitalWrite(pinRelay, LOW);
    digitalWrite(pinLedHijau, HIGH);
    digitalWrite(pinLedMerah, LOW);
    noTone(pinBuzzer);

    lcd.setCursor(0, 1);
    lcd.print("STATUS: AMAN    ");
  }

  delay(300);
}

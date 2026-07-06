#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int pirPin = 2; //Pin sensor PIR
int ledPins[] = {8, 9, 10};

int pirState = LOW;
int val = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(pirPin, INPUT);

  //Mengatur ketiga pin LED sebagai Output
  for (int i = 0; i < 3; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  //M<enyalakan LCD
  lcd.begin();
  lcd.backlight();

  //Hitung mundur pemanasan sensor PIR
  lcd.setCursor(0,0);
  lcd.print("Memanaskan PIR...");

  //Looping hitung mundur detik
  for(int i = 0; i < 30; i++) {
    lcd.setCursor(0,1);
    lcd.print("Tunggu : ");
    lcd.print(i);
    lcd.print(" dtk  ");
    delay(1000); //1 detik
  }

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Sistem Aktif!");
  delay(2000);
  lcd.clear(); //Bersihkan layar untuk masuk ke void loop
}

void loop() {
  // put your main code here, to run repeatedly:
  val = digitalRead(pirPin);

  if (val == HIGH) { //kalo ada gerakan
    if (pirState == LOW) {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Ada gerakan terdeteksi!");
      lcd.setCursor(0,1);
      lcd.print("Alarm dinyalakan!");
      pirState = HIGH;
    }

    //LED menyala bergantian
    for (int i = 0; i < 3; i++) {
      digitalWrite(ledPins[i], HIGH);
      delay(50);
      digitalWrite(ledPins[i], LOW);
    }
  } else {
    if (pirState == HIGH) {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Tidak terdeteksi gerakan");
      lcd.setCursor(0,1);
      lcd.print("Alarm mati");
      pirState = LOW;
    }

    //LED mati saat tidak ada gerakan terdeteksi
    for (int i = 0; i < 3; i++) {
      digitalWrite(ledPins[i], LOW);
    }
  }
}

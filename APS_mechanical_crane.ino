// Including Lybraries:
#include <HX711.h>
#include <LiquidCrystal.h>

// Seting pins:
#define  vo_pin 12
#define rw_pin 11
#define sck_pin 2
#define data_pin 3
#define lcd_rs 5
#define lcd_en 6
#define lcd_d4 7
#define lcd_d5 8
#define lcd_d6 9
#define lcd_d7 10

// Setting objects:
HX711 crane; // Load cell amplyfier object.
LiquidCrystal lcd(lcd_rs, lcd_en, lcd_d4, lcd_d5, lcd_d6, lcd_d7); // Liquid Crystal display object.


// Global Variables:
float set_scale = -450444.0;

void setup() {
  crane.begin(data_pin, sck_pin);
  crane.set_scale(240.957);
  crane.tare();

  pinMode(rw_pin, OUTPUT);
  pinMode(vo_pin, OUTPUT);

  delay(50);
  digitalWrite(rw_pin, LOW);
  digitalWrite(vo_pin, HIGH);

  lcd.begin(2, 16);
  lcd.print("Iniciando...");
  delay(1000);
  lcd.clear();

  Serial.begin(19200);
}

void loop() {
  float read_val = crane.get_units(15);
  lcd.clear();
  lcd.print("Carga: ");
  lcd.print(read_val,1);
  lcd.print("g");
  Serial.println(read_val);
  delay(1000);

}

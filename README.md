#include <Arduino.h>
#include <HX711.h>
#include <U8g2lib.h>
#include <Wire.h>

==========================================
==========================================
const int LOADCELL_DOUT_PIN = 4; // Pino DT do HX711 no Digital 4
const int LOADCELL_SCK_PIN = 5;  // Pino SCK do HX711 no Digital 5

HX711 scale;

float calibration_factor = 200000.0; 

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

void setup() {
  Serial.begin(115200);
  u8g2.begin();
  
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  
    u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_helvB10_tr); // Helvetica Bold tamanho 10
  u8g2.drawStr(10, 30, "INICIANDO GRUA...");
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(10, 48, "Aguarde a tara...");
  u8g2.sendBuffer();

  delay(2000);
  
  scale.tare();
  scale.set_scale(calibration_factor); 
}

void loop() {
 
  float peso = scale.get_units(5); 
  
   if (peso < 0.00) {
    peso = 0.00;
  }

   Serial.print("Força: ");
  Serial.print(peso, 2);
  Serial.println(" kgf");

 
  u8g2.clearBuffer();
  
  u8g2.setFont(u8g2_font_helvB10_tr); 
  u8g2.drawStr(0, 14, "APS - GRUA");
  
  
  u8g2.drawHLine(0, 18, 128); 
  
    u8g2.setFont(u8g2_font_logisoso24_tf); 
  u8g2.setCursor(0, 56);
  u8g2.print(peso, 2); 
  
    u8g2.setFont(u8g2_font_helvB12_tr);
  u8g2.drawStr(88, 52, "kgf");
  
  u8g2.sendBuffer(); 
  
  delay(150); 
}

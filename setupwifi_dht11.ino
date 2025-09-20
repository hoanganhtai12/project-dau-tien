#include "wifiConfig.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);
  wifiConfig.begin();

  lcd.init();           // Khởi tạo LCD
  lcd.backlight();      // Bật đèn nền
  
  lcd.setCursor(0,0);
  lcd.print("ESP32 DHT11");
  delay(2000);
  lcd.clear();
}
void loop() {

  // Kiểm tra lỗi đọc
  if (isnan(h) || isnan(t)) {
    lcd.setCursor(0,0);
    lcd.print("Loi doc DHT11 ");
    lcd.setCursor(0,1);
    lcd.print("Thu lai...");
    delay(2000);
    return;
  }

  // Hiển thị lên LCD
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Nhiet: ");
  lcd.print(t);
  lcd.print((char)223); // Ký tự °
  lcd.print("C");

  lcd.setCursor(0,1);
  lcd.print("Do am: ");
  lcd.print(h);
  lcd.print("%");

  delay(2000); // Đọc và cập nhật mỗi 2 giây
  
  wifiConfig.run();
}
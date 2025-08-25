#include "declairations.h"
#include <TFT_eSPI.h>
#include "colors.h"

void home_page(TFT_eSPI &tft, double amp, double min_amp, double max_amp, int volt, int min_volt, int max_volt, int power, int min_power, int max_power, int unit, int tempI, int tempO, String wifi, String sd){
  tft.setCursor(35, 10);
  tft.setTextColor(title_color);
  tft.setTextSize(2);
  tft.println("Smart Energy Monitor");
  
  tft.setTextSize(2);
  tft.drawRoundRect(5, 40, 100, 95, 10, box_background);
  tft.fillRoundRect(5, 40, 100, 95, 10, box_background);
  tft.setTextColor(box_main_title_color);
  tft.setCursor(25, 45);
  tft.println("Volt");
  
  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(40, 65);
  tft.println(volt);
  //
  tft.setTextSize(2);
  tft.setTextColor(box_title_color);
  tft.setCursor(10, 90);
  tft.print("Min:");
  
  tft.setTextColor(box_value_color);
  tft.setCursor(60, 90);
  tft.println(min_volt);
  //
  tft.setTextColor(box_title_color);
  tft.setCursor(10, 110);
  tft.print("Max:");

  tft.setTextColor(box_value_color);
  tft.setCursor(60, 110);
  tft.println(max_volt);
//--------------------

  tft.setTextSize(2);
  
  tft.drawRoundRect(110, 40, 100, 95, 10, box_background);
  tft.fillRoundRect(110, 40, 100, 95, 10, box_background);
  tft.setCursor(140, 44);
  tft.setTextColor(box_main_title_color);
  tft.println("Amp");

  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(140, 65);
  tft.println(amp,1);
  //
  tft.setTextSize(2);
  tft.setTextColor(box_title_color);
  tft.setCursor(115, 90);
  tft.print("Min:");
  
  tft.setTextColor(box_value_color);
  tft.setCursor(160, 90);
  tft.println(min_amp,1);
  //
  tft.setTextColor(box_title_color);
  tft.setCursor(115, 110);
  tft.print("Max:");

  tft.setTextColor(box_value_color);
  tft.setCursor(160, 110);
  tft.println(max_amp,1);
//
  tft.setTextSize(2);
  tft.drawRoundRect(215, 40, 100, 95, 10, box_background);
  tft.fillRoundRect(215, 40, 100, 95, 10, box_background);
  tft.setCursor(235, 44);
  tft.setTextColor(box_main_title_color);
  tft.println("Units");

  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(260, 80);
  tft.println(unit);
  //
//  tft.setTextColor(box_title_color);
//  tft.setCursor(220, 90);
//  tft.print("Min:");
//  
//  tft.setTextColor(box_value_color);
//  tft.setCursor(270, 90);
//  tft.println("3kw/h");
//  //
//  tft.setTextColor(box_title_color);
//  tft.setCursor(220, 110);
//  tft.print("Max:");
//
//  tft.setTextColor(box_value_color);
//  tft.setCursor(270, 110);
//  tft.println("0.5kw/h");
//

  tft.drawRoundRect(7, 140, 150, 95, 10, box_background);
  tft.fillRoundRect(7, 140, 150, 95, 10, box_background);
  tft.setCursor(20, 144);
  tft.setTextColor(box_main_title_color);
  tft.println("Power (kw)");

  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(60, 165);
  tft.println(power);
  //
  tft.setTextColor(box_title_color);
  tft.setCursor(12, 190);
  tft.print("Min:");
  
  tft.setTextColor(box_value_color);
  tft.setCursor(65, 190);
  tft.println(min_power+"kw");
  //
  tft.setTextColor(box_title_color);
  tft.setCursor(12, 210);
  tft.print("Max:");

  tft.setTextColor(box_value_color);
  tft.setCursor(65, 210);
  tft.println(max_power+"kw");

  tft.drawRoundRect(161, 140, 150, 95, 10, box_background);
  tft.fillRoundRect(161, 140, 150, 95, 10, box_background);
  tft.setCursor(167, 150);
  tft.setTextColor(TFT_RED);
  tft.println(String("Temp.O:C") + String(tempO));

  tft.setTextColor(TFT_GREEN);
  tft.setCursor(167, 171);
  tft.println(String("Temp.I:C") + String(tempI));
  //
  tft.setTextColor(TFT_YELLOW);
  tft.setCursor(167, 192);
  tft.print("WiFi:"+wifi+"");
  
  tft.setTextColor(TFT_BROWN);
  tft.setCursor(167, 213);
  tft.println("SD:"+sd);

}

void home_refresh(TFT_eSPI &tft){
  tft.fillRoundRect(5, 40, 100, 95, 10, box_background);

  tft.fillRoundRect(110, 40, 100, 95, 10, box_background);

  tft.fillRoundRect(215, 40, 100, 95, 10, box_background);

  tft.fillRoundRect(7, 140, 150, 95, 10, box_background);

  tft.fillRoundRect(161, 140, 150, 95, 10, box_background);
}

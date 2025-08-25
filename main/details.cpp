#include "declairations.h"
#include <TFT_eSPI.h>
#include "colors.h"

void details_page(TFT_eSPI &tft){
  int x = 0;
  tft.setTextSize(2);
  
  tft.setCursor(35, 10);
  tft.setTextColor(title_color);
  tft.println("Power Monitor System");
  
  tft.drawRoundRect(10, 40+x, 100, 55, 7, box_background);
  tft.fillRoundRect(10, 40+x, 100, 55, 7, box_background);
  
  tft.setTextColor(box_main_title_color);
  tft.setCursor(40, 45+x);
  tft.println("Now");

  tft.drawRoundRect(120, 40+x, 190, 55, 7, box_background);
  tft.fillRoundRect(120, 40+x, 190, 55, 7, box_background);

  tft.setTextColor(box_main_title_color);
  tft.setCursor(140, 45);
  tft.println("High");

  tft.setTextColor(box_main_title_color);
  tft.setCursor(240, 45);
  tft.println("Low");
  
  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(35, 70);
  tft.println("220V");

  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(140, 70);
  tft.println("220V");

  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(240, 70);
  tft.println("220V");

  //
  x = 65;

  tft.drawRoundRect(20, 40+x, 130, 55, 7, box_background);
  tft.fillRoundRect(20, 40+x, 130, 55, 7, box_background);

  tft.drawRoundRect(170, 40+x, 130, 55, 7, box_background);
  tft.fillRoundRect(170, 40+x, 130, 55, 7, box_background);
  
  tft.setTextColor(box_main_title_color);
  tft.setCursor(35, 45+x);
  tft.println("Max Ever");

  tft.setTextColor(box_main_title_color);
  tft.setCursor(185, 45+x);
  tft.println("Min Ever");
  
  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(50, 70+x);
  tft.println("220V");

  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(200, 70+x);
  tft.println("220V");

  //

  x = 130;

  tft.drawRoundRect(10, 40+x, 145, 55, 7, box_background);
  tft.fillRoundRect(10, 40+x, 145, 55, 7, box_background);

  tft.drawRoundRect(165, 40+x, 145, 55, 7, box_background);
  tft.fillRoundRect(165, 40+x, 145, 55, 7, box_background);
  
  tft.setTextColor(box_main_title_color);
  tft.setCursor(15, 45+x);
  tft.println("Upper limit");

  tft.setTextColor(box_main_title_color);
  tft.setCursor(175, 45+x);
  tft.println("Lower limit");
  
  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(55, 70+x);
  tft.println("220V");

  tft.setTextColor(box_main_title_value_color);
  tft.setCursor(210, 70+x);
  tft.println("220V");
}

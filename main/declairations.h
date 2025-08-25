#ifndef HOME_PAGE
#define HOME_PAGE

// Include the TFT_eSPI library (only declare, no implementation)
class TFT_eSPI;
class String;

void home_page(TFT_eSPI &tft, double amp, double min_amp, double max_amp, int volt, int min_volt, int max_volt, int power, int min_power, int max_power, int unit, int tempI, int tempO, String wifi, String sd); // Declare your function
void home_refresh(TFT_eSPI &tft);
#endif

#ifndef DETAILS_PAGE
#define DETAILS_PAGE

// Include the TFT_eSPI library (only declare, no implementation)
class TFT_eSPI;

void details_page(TFT_eSPI &tft); // Declare your function

#endif

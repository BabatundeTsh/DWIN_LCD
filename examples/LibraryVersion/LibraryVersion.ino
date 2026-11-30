
// this sketch prints out the library version on serail monitor

#include <DWIN_LCD.h>

void setup() {
  Serial.begin(115200);
  Serial.print("DWIN_LCD v");
  Serial.print(DWIN_LCD::version());
  Serial.print("  by ");
  Serial.println(DWIN_LCD::author());
  // ...
}
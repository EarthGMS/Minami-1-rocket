#include <Arduino.h>

void debug_init(){
    Serial.begin(115200);
    Serial.println("Debug enabled");
}

void debug_display(float pressure, float altitude, bool on_pad, float time){

}
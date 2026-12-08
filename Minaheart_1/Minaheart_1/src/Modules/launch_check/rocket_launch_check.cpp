#include <Arduino.h>

void launch_init(){
    pinMode(PA0, INPUT_PULLUP);
}

bool isOnPad(){
    return digitalRead(PA0);
}
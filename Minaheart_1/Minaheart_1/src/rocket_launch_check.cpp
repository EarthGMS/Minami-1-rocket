#include <Arduino.h>
#include "rocket_launch_check.h"

launch_check::launch_check(){

}

void launch_check::launch_init(){
    pinMode(PA0, INPUT_PULLUP);
}

bool launch_check::isOnPad(){
    return digitalRead(PA0);
}
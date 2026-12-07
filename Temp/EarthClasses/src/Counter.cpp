// Allways include these two files, and any others you need
#include <Arduino.h>
#include "Counter.h"

Counter::Counter()
{
}

void Counter::init()
{
  _value = 0;
}

void Counter::increment()
{
  int temp = _value + 1;
  if (!valueIsInRange(temp)) return;
  _value = temp;
}

void Counter::decrement()
{
  int temp = _value - 1;
  if (!valueIsInRange(temp)) return;
  _value = temp;
}

void Counter::set(int value)
{
  if (!valueIsInRange(value)) return;
  _value = value;
}

int Counter::get()
{
  return _value;
}

bool Counter::valueIsInRange(int value)
{
  if((value > _upperLimit) || (value < _lowerLimit))
  {
    Serial.println("Counter:: value=" +String(value) + " out of range");
    return false;
  }
  return true;
}


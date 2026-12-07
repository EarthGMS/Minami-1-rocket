#ifndef Counter_h
#define Counter_h
#include <Arduino.h>

class Counter
{
  public:
    Counter();
    void init();
    void increment();     // Add 1 to hidden counter
    void decrement();     // Subtract 1 from hidden counter
    void set(int value);  // Set value of counter
    int get();            // Get value of counter

  private:
    bool valueIsInRange(int value);
    void forceValueToBeInRange();
    const int _lowerLimit = 0;
    const int _upperLimit = 100;
    int _value = 0;
};

#endif
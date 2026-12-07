#ifndef Average_h
#define Average_h
#include <Arduino.h>

class Average
{
  public:
    Average();
    void init();
    void clear(); // Set average to 0. init() also does that, but init() should (by convention) only be called once
    void addSample(float sample); // Add a sample to be averaged
    float get(); // Get the current average

  private:
    float _average = 0;
    int _numSamples = 0;  
};

#endif
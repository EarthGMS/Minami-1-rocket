// Allways include these two files, and any others you need
#include <Arduino.h>
#include "Average.h"

Average::Average()
{
}

void Average::init()
{
  _average = 0;
  _numSamples = 0;
}

void Average::clear()
{
  _average = 0;
  _numSamples = 0;
}

void Average::addSample(float sample)
{
  _numSamples++;
  float previousAverage = _average;
  float aveMultiplier = float (_numSamples-1) / float(_numSamples);
  float sampleMultiplier = 1 / float(_numSamples);
  float newValueFromPreviousAverage = (previousAverage * aveMultiplier);
  float newValueFromSample = (sample * sampleMultiplier);
  _average = newValueFromPreviousAverage + newValueFromSample;
}

float Average::get()
{
  return _average;
}
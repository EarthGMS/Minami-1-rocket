#include <Arduino.h>
// Include header files for all your classes here
#include "Counter.h"
#include "Average.h"
// Declare one instance of all your classes here.
// My convention is to have first letter of class name upper case,
// and instance is the same name except first letter is lower case.
// Please keep to this convention, it may seem strange, but it makes it easier to read the code.
Counter counter;
Average average;

void setup() 
{
  Serial.begin(115200);
  Serial.println("Class example running");
  // Call init() or begin() method of all your classes here
  counter.init();
  average.init();

  // Tests / exaamples

  // Counter class limits values to >=0 and <=100
  Serial.println("\nDoing tests / examples for Counter class");
  counter.set(200); // Try to set an out of range value (error will be printed to serial monitor)
  counter.set(99);  // This will work
  Serial.println("Value is good " + String(counter.get()));
  counter.increment(); // This will work
  Serial.println("Value is good " + String(counter.get()));
  counter.decrement(); // This will work
  Serial.println("Value is good " + String(counter.get()));
  counter.increment(); // This will work (100)
  counter.increment(); // This will fail (error will be printed to serial monitor) 

  // Average class just works out the average of the samples it has been passed
  Serial.println("\nDoing tests / examples for Average class");
  Serial.println("Because of using floating point and averaging method, answers may not be exact");
  average.clear();
  average.addSample(5);
  Serial.println("Average of (5) should be 5, value =" + String(average.get()));
  average.addSample(6);
  Serial.println("Average of (5,6) should be ~5.5, value =" + String(average.get()));
  average.addSample(7);
  Serial.println("Average of (5,6,7) should be ~6, value =" + String(average.get()));

  Serial.println("\nAll done, entering while(1) loop");
  while(1);
}

void loop() 
{
}

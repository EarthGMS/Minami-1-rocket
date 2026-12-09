#ifndef altitude_h
#define altitude_h

class Altitude
{
    public:
      Altitude();
      float check(float pressure, bool isOnLaunch);
    private:
      float readAltitude(float pressure);
};

#endif
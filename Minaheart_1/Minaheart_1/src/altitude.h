#ifndef Altitude_h
#define Altitude_h

class Altitude
{
    public:
      Altitude();
      float check(float pressure, bool isOnLaunch);
    private:
      float convert(float pressure);
      float _launchSitePressure = 101325.0f;
};

#endif
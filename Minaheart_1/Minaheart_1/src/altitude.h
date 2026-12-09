#ifndef altitude_h
#define altitude_h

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
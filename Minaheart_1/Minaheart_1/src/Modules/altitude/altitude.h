#ifndef altitude_h
#define altitude_h

class altitude
{
    public:
      altitude();
      float altitudeCheck(float pressure, bool isOnLaunch);
    private:
      float readAltitude(float pressure);
      float calibrateZeroAlittude(float pressure);
};

#endif
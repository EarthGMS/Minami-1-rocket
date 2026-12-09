#ifndef altitude_h
#define altitude_h

class altitude
{
    public:
      altitude();
      float altitudeCheck(float pressure);
    private:
      float readAltitude(float pressure);
};

#endif
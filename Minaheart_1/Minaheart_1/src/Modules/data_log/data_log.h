#ifndef data_log_h
#define data_log_h

class data_log
{
    public:
        data_log();
        void log_init();
        bool writeLogEntry(float pressure, float altitude, bool on_pad, float time);

    private:
        SPIClass sdSPI{PB15, PB14, PB13};
        SdFat SD;
};

#endif
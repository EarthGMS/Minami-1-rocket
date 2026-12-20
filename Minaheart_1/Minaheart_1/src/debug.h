#ifndef debug_h
#define debug_h

#define RUNNING_ON_BATTERY // Comment out this line to use serial console
extern void debugInit();
extern void debugDisplay(float pressure, float altitude, bool on_pad, float time, float temperature);
#endif

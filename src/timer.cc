#include "timer.h"
#include <sys/time.h>

struct timezone tz;
struct timeval t1,t2;

// Starts the timer
void StartTimer() {
  tz.tz_minuteswest = 0; tz.tz_dsttime = 0;  
  gettimeofday( &t1, &tz );
}

// Stops the timer and returns the microsecond count since the last call to StartTimer
unsigned int long StopTimer() {
  gettimeofday( &t2, &tz );  
  unsigned int long ut1 = t1.tv_usec + t1.tv_sec * 1000000;
  unsigned int long ut2 = t2.tv_usec + t2.tv_sec * 1000000;
  return ut2 - ut1;
}

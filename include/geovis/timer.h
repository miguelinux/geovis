#ifndef TIMER_H
#define TIMER_H

// Starts the timer
void StartTimer();
// Stops the timer and returns the microsecond count since the last call to StartTimer
unsigned int long StopTimer();

#endif


#ifndef TIME_H
#define TIME_H

// The C library's time types, which libc++'s <ctime> and <chrono> name (the Switch 2 build's libc++ 19); the module
// calls none of its functions.
#include <stddef.h>

typedef long time_t;
typedef long clock_t;

struct timespec {
    time_t tv_sec;
    long tv_nsec;
};

struct tm {
    int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst;
    long tm_gmtoff;
    const char* tm_zone;
};

#endif

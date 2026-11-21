#ifndef UCHAR_H
#define UCHAR_H

// The C library's multibyte conversion state, which libc++'s streams and char_traits name (the Switch 2 build's
// libc++ 19, built without wide characters, takes it from here); the module calls none of its functions.
typedef struct {
    unsigned int __opaque1, __opaque2;
} mbstate_t;

#endif

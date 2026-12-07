#ifndef STDLIB_H
#define STDLIB_H

// The C library's stdlib functions, as the module imports them from NintendoSDK.
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void* malloc(size_t size);
void free(void* pointer);
void* calloc(size_t count, size_t size);
void* realloc(void* pointer, size_t size);
void* aligned_alloc(size_t alignment, size_t size);
int atoi(const char* text);
double atof(const char* text);
__attribute__((noreturn)) void abort(void);
int rand(void);

// the rest of the C library's stdlib interface that libc++'s <stdlib.h> builds on (the Switch 2 build's libc++ 19)
typedef struct { int quot, rem; } div_t;
typedef struct { long quot, rem; } ldiv_t;
typedef struct { long long quot, rem; } lldiv_t;
int abs(int value);
long labs(long value);
long long llabs(long long value);
div_t div(int numerator, int denominator);
ldiv_t ldiv(long numerator, long denominator);
lldiv_t lldiv(long long numerator, long long denominator);

#ifdef __cplusplus
}
#endif

#endif

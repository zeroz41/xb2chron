#ifndef UNIT_7100B7BDA0_H
#define UNIT_7100B7BDA0_H

#include "nn/os.h"

// The pages under the Switch 2 allocator (unit_7100B6F0E0's TUnk_MallocHeap): address regions, a probe of how much
// memory can be backed, and a 64 MB reserve region (made when a callback is installed) that freed pages refill.
// No symbols survive; every name is a placeholder or inferred (and then not the original's).

// Reserves an address region of in_size bytes into *io_pAddress; the first time, probes how many 1 MB pages it can
// back (fn_7100B7BE90 returns that size)
bool fn_7100B7BDA0(unsigned long* out_pAddress, unsigned long in_size);
void fn_7100B7BE80(unsigned long in_base);  // frees an address region
unsigned long fn_7100B7BE90();               // the probed size (0 until a probe failed after some pages)
void fn_7100B7BEA0(unsigned long in_a, bool in_b);  // empty in Switch 2 (fn_7100B791E0 passes 0, true)
bool fn_7100B7C4D0(unsigned long in_address, unsigned long in_size);  // returns pages, refilling the reserve
// backs in_size bytes of pages at in_address (the small arena's page map and pages: fn_7100B7A520, fn_7100B7AEC0)
bool fn_7100B7BEC0(unsigned long in_address, unsigned long in_size);
void fn_7100B7C620(void (*in_pCallback)());  // installs the callback and makes the reserve region
void fn_7100B7C760();  // clears the callback and releases the reserve region

// What the first probe reached (lbl_71011D0A08) and the size fn_7100B7BE90 reports (lbl_71011D0A10; the names are
// not the original's)
extern unsigned long g_mallocProbedBytes;
extern unsigned long g_mallocBackableBytes;
// Bytes of pages backed through these functions (lbl_71011D0A18; the name is not the original's)
extern unsigned long g_mallocCommittedBytes;
// The reserve region's base (lbl_71011D0A40) and its backed bytes (lbl_7100E95450: ~0 while there is none; the
// names are not the original's)
extern unsigned long g_mallocReserveBase;
extern unsigned long g_mallocReserveCommitted;
// The lock over the reserve (lbl_71011D0A20) and the installed callback (lbl_71011D0A48; names not the original's)
extern nn::os::Mutex g_mallocReserveMutex;
extern void (*g_pMallocReserveCallback)();

#endif

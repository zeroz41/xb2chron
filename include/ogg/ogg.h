#ifndef OGG_OGG_H
#define OGG_OGG_H

// The Ogg framing library the Opus decoder links (C code, unit_7100993CA0). Its code is libogg 1.3.3's framing.c
// (byte-identical bodies; the 0x400-byte CRC table lbl_7100C376C4 is the single-table form libogg used before
// 1.3.4). The structures keep libogg's layout and names; the functions are stripped, so their symbols keep fn_
// placeholders and libogg's names are given as inferred names in the comments.
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef long long ogg_int64_t;
typedef unsigned int ogg_uint32_t;

// one Ogg page: its header and its body
typedef struct {
    unsigned char* header;
    long header_len;
    unsigned char* body;
    long body_len;
} ogg_page;

// the decode state of one logical Ogg bitstream (0x198 bytes)
typedef struct {
    unsigned char* body_data;   // bytes from packet bodies
    long body_storage;          // storage elements allocated
    long body_fill;             // elements stored; fill mark
    long body_returned;         // elements of fill returned
    int* lacing_vals;           // the values that go to the segment table
    ogg_int64_t* granule_vals;  // granulepos values for headers
    long lacing_storage;
    long lacing_fill;
    long lacing_packet;
    long lacing_returned;
    unsigned char header[282];  // working space for header encode
    int header_fill;
    int e_o_s;                  // set when the last packet of the stream is buffered
    int b_o_s;                  // set after the initial page is written
    long serialno;
    long pageno;
    ogg_int64_t packetno;       // sequence number for decode
    ogg_int64_t granulepos;
} ogg_stream_state;

// one raw packet
typedef struct {
    unsigned char* packet;
    long bytes;
    long b_o_s;
    long e_o_s;
    ogg_int64_t granulepos;
    ogg_int64_t packetno;
} ogg_packet;

// the sync state of a physical stream (0x20 bytes); storage < 0 marks it unusable
typedef struct {
    unsigned char* data;
    int storage;
    int fill;
    int returned;
    int unsynced;
    int headerbytes;
    int bodybytes;
} ogg_sync_state;

// The library's allocator hooks, defined by the Opus decoder unit (unit_710098CF00) over memory pool 5
// (inferred _ogg_malloc, _ogg_realloc, _ogg_free; the free hook ignores null).
void* fn_7100990970(size_t size);
void* fn_7100990980(void* ptr, size_t size);
void fn_7100990990(void* ptr);

int fn_7100993F40(const ogg_page* og);                       // inferred ogg_page_bos
ogg_int64_t fn_7100993F50(const ogg_page* og);               // inferred ogg_page_granulepos
int fn_7100993F60(const ogg_page* og);                       // inferred ogg_page_serialno
int fn_7100993F80(const ogg_page* og);                       // inferred ogg_page_packets

int fn_7100994060(ogg_stream_state* os, int serialno);      // inferred ogg_stream_init
int fn_7100994140(ogg_stream_state* os);                    // inferred ogg_stream_clear
// The storage growers (static in libogg; inferred _os_body_expand, _os_lacing_expand).
int fn_71009941A0(ogg_stream_state* os, long needed);
int fn_7100994260(ogg_stream_state* os, long needed);
int fn_7100994800(ogg_stream_state* os, ogg_page* og);      // inferred ogg_stream_pagein
int fn_7100994D40(ogg_stream_state* os);                    // inferred ogg_stream_reset
int fn_7100994D90(ogg_stream_state* os, int serialno);      // inferred ogg_stream_reset_serialno
int fn_7100994DE0(ogg_stream_state* os, ogg_packet* op);    // inferred ogg_stream_packetout

int fn_7100994330(ogg_sync_state* oy);                      // inferred ogg_sync_init
int fn_7100994350(ogg_sync_state* oy);                      // inferred ogg_sync_clear
char* fn_7100994390(ogg_sync_state* oy, long size);         // inferred ogg_sync_buffer
int fn_7100994470(ogg_sync_state* oy, long bytes);          // inferred ogg_sync_wrote
long fn_71009944A0(ogg_sync_state* oy, ogg_page* og);       // inferred ogg_sync_pageseek
int fn_7100994D10(ogg_sync_state* oy);                      // inferred ogg_sync_reset

#ifdef __cplusplus
}
#endif

#endif

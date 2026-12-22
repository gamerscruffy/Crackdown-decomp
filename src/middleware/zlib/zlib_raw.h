// Raw view of zlib 1.2.3 z_stream (size 0x38)
#ifndef ZLIB_RAW_H
#define ZLIB_RAW_H

typedef void* (*alloc_func)(void* opaque, unsigned items, unsigned size);
typedef void (*free_func)(void* opaque, void* address);

struct z_stream_s
{
    const unsigned char* next_in;   // +0x00
    unsigned avail_in;              // +0x04
    unsigned long total_in;         // +0x08
    unsigned char* next_out;        // +0x0C
    unsigned avail_out;             // +0x10
    unsigned long total_out;        // +0x14
    char* msg;                      // +0x18
    void* state;                    // +0x1C (struct inflate_state / deflate_state)
    alloc_func zalloc;              // +0x20
    free_func zfree;                // +0x24
    void* opaque;                   // +0x28
    int data_type;                  // +0x2C
    unsigned long adler;            // +0x30
    unsigned long reserved;         // +0x34
};

#endif

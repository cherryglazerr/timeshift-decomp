#ifndef TYPES_RANGEPAGE_H
#define TYPES_RANGEPAGE_H

// The read buffer of a buffered Range (Range::page, 00933680): the stream bytes from base,
// len of them valid, room for cap. A refill keeps the 16 bytes before the read position.
struct RangePage {
    unsigned int cap;                           // +0x00
    int unk_04;                                 // +0x04
    unsigned int base;                          // +0x08 (stream position of buf[0])
    unsigned int len;                           // +0x0c
    unsigned char buf[16];                      // +0x10 (cap bytes; allocated with the page)
};

#endif

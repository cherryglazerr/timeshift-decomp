#ifndef TYPES_RANGECHUNK_H
#define TYPES_RANGECHUNK_H

// A tagged chunk in a Range stream: Range::BeginChunk (004035b0) writes the tag and a size
// placeholder and records the start; the inline Range::EndChunk patches the entry and resets
// start/index (cl drops the resets when the chunk is dead, 00989ca0).
struct RangeChunk {
    unsigned short tag;                         // +0x00
    int size;                                   // +0x04 (written as a placeholder)
    int start;                                  // +0x08 (stream position at BeginChunk)
    int index;                                  // +0x0c (entry in Range::entries)
    RangeChunk() : tag(0), size(-1), start(-1), index(-1) {}
};

#endif

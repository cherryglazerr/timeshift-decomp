#ifndef TYPES_ODQSKINSTREAM_H
#define TYPES_ODQSKINSTREAM_H

// What OdqMeshData::streams[ODQ_STREAM_SKIN] points to (vidODQ_SKIN_INDICES 007ace70).
struct OdqSkinStream {
    int unk_00[7];
    void *unk_1c;                               // +0x1c
    int unk_20[2];
    void *unk_28;                               // +0x28 (used when not null)
};

#endif

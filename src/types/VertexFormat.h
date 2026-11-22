#ifndef TYPES_VERTEXFORMAT_H
#define TYPES_VERTEXFORMAT_H

// Vertex stream layout (00971280). Each stream pointer is non-null when the stream
// is present; the flag bits select the packed (4-byte) form of a stream.
struct VertexFormat {
    int unk_00;
    int unk_04;
    void *uv[5];                                // +0x08, 8 bytes or packed 4
    void *extra[3];                             // +0x1c, always 4 bytes
    int unk_28;
    int unk_2c;
    void *vec4[5];                              // +0x30, 16 bytes or packed 4
    int unk_44[10];
    unsigned short unk_6c_0 : 1;                // +0x6c, bit 0
    unsigned short packedNormal : 1;            // bit 1: 4-byte instead of 12-byte normals
    unsigned short packedUv0 : 1;               // bits 2-6: uv[0..4] packed
    unsigned short packedUv1 : 1;
    unsigned short packedUv2 : 1;
    unsigned short packedUv3 : 1;
    unsigned short packedUv4 : 1;
    unsigned short packedVec40 : 1;             // bits 7-11: vec4[0..4] packed
    unsigned short packedVec41 : 1;
    unsigned short packedVec42 : 1;
    unsigned short packedVec43 : 1;
    unsigned short packedVec44 : 1;
    bool IsPackedNormal() const { return packedNormal; }
};

#endif

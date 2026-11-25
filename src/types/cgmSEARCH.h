#ifndef TYPES_CGMSEARCH_H
#define TYPES_CGMSEARCH_H

// cgmSEARCH (RTTI .?AVcgmSEARCH@@, vtable 00dc8bbc): a sorted index over `count`
// records of `stride` bytes at `data`; `order` holds the record numbers in key order
// and `offset` is the key's offset inside a record. Derived classes compare keys.
struct cgmSEARCH {
    virtual ~cgmSEARCH();                                         // slot 0: 006e4d30 (deleting)
    virtual int Init(int count, int stride, char *data, int *order); // 008eee70
    virtual void Reset();                                         // 008ef060
    virtual int Find(const void *key, int mode);                  // 008eef70
    virtual int Compare(const void *rec, const void *key, float eps) = 0;  // slot 4

    // Frees the order table when this object allocated it (flags bit 0).
    void FreeOrder()
    {
        if (flags & 1) {
            delete[] order;
            order = 0;
            flags &= ~1;
        }
    }
    const void *Key(int i) const { return data + order[i] * stride + offset; }

    int count;                                  // +0x04
    int *order;                                 // +0x08
    int stride;                                 // +0x0c
    int offset;                                 // +0x10
    char *data;                                 // +0x14
    unsigned int flags;                         // +0x18: bit 0 = order allocated here
};

#endif

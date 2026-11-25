#ifndef TYPES_PARAM_TYPE_ID_H
#define TYPES_PARAM_TYPE_ID_H

// Type ids returned by PARAM_TYPE_ID::GetTypeId (slot 7).
enum PARAM_TYPE_KIND {
    PARAM_BOOL = 1,
    PARAM_INT = 2,
    PARAM_ULONG = 3,
    PARAM_FLOAT = 4,
    PARAM_CSTR = 5,                             // const char * (string Get target)
    PARAM_STRING = 7
};

// PARAM_TYPE_ID (RTTI .?AVPARAM_TYPE_ID@@, no base classes), vtable 00d2094c: the type
// descriptor of a script/setting parameter. Values are passed as untyped pointers; the
// PARAM_TYPE<T> templates implement the slots for each value type T.
class PARAM_TYPE_ID {
public:
    virtual void Construct(void *p) = 0;                                  // slot 0
    virtual void Destruct(void *p) = 0;                                   // slot 1
    // Convert the value at v into dst, of type dstType; nonzero on success.
    virtual int Get(const void *v, void *dst, const PARAM_TYPE_ID *dstType, int flags) = 0;
    // Convert src, of type srcType, into the value at v.
    virtual int Set(const void *src, const PARAM_TYPE_ID *srcType, void *v, int flags) = 0;
    virtual void Copy(const void *src, void *dst) = 0;                    // slot 4
    virtual int Equals(const void *a, const void *b, const PARAM_TYPE_ID *bType) = 0;
    virtual void *GetPtr(void *v) = 0;                                    // slot 6
    virtual int GetTypeId() const = 0;                                    // slot 7
    virtual ~PARAM_TYPE_ID() {}                                           // slot 8: 004011c0
};

#endif

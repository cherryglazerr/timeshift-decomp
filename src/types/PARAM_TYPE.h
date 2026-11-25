#ifndef TYPES_PARAM_TYPE_H
#define TYPES_PARAM_TYPE_H
#include "PARAM_TYPE_ID.h"
#include "SETTING_TYPE.h"

// PARAM_TYPE<T> (RTTI .?AV?$PARAM_TYPE@...@@, bases PARAM_TYPE_ID, SETTING_TYPE<T>).
// Vtables: bool 00d20974, int 00d2099c, unsigned long 00d209c4, float 00d209ec,
// dsTSTRING<char> 00d20a14 (SharedRef here). Each value type has its own bodies, so the
// members are only declared here and defined as explicit specialisations
// (src/batch10.cpp, src/ltcg/batch10_gl.cpp, src/ltcg/nogl/batch10_stubs.cpp).
template <class T> class PARAM_TYPE : public PARAM_TYPE_ID, public SETTING_TYPE<T> {
public:
    virtual void Construct(void *p);
    virtual void Destruct(void *p);
    virtual int Get(const void *v, void *dst, const PARAM_TYPE_ID *dstType, int flags);
    virtual int Set(const void *src, const PARAM_TYPE_ID *srcType, void *v, int flags);
    virtual void Copy(const void *src, void *dst);
    virtual int Equals(const void *a, const void *b, const PARAM_TYPE_ID *bType);
    virtual void *GetPtr(void *v);
    virtual int GetTypeId() const;
};

#endif

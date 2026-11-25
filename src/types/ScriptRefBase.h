#ifndef TYPES_SCRIPTREFBASE_H
#define TYPES_SCRIPTREFBASE_H

// Second (non-polymorphic) base of several script objects, at +0x50 behind ScriptObj.
// Its constructor runs before the derived vptr store, which is why the game stores
// +0x50 before the vtable pointer (0048b780, 00477bf0, 004830d0, 00483c30).
struct ScriptRefBase {
    int ref;                                    // +0x00 (object +0x50)
    ScriptRefBase() : ref(0) {}
};

#endif

#ifndef TYPES_SCRIPTOBJ_H
#define TYPES_SCRIPTOBJ_H

// Script-object base (0087f7f0).
struct ScriptObj {
    int unk_04;                                 // +0x04
    int id;                                     // +0x08
    char name[64];                              // +0x0c
    unsigned int flags;                         // +0x4c
    ScriptObj();
    virtual void Run();
};

#endif

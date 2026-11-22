#ifndef TYPES_SESSION_H
#define TYPES_SESSION_H

// The object at g_session (00fcab34).
struct Session {
    int unk_00[15];
    int mode;                                   // +0x3c: 2 and 4 = remote, 3 = another mode
    bool IsRemote() const { return mode == 2 || mode == 4; }
};

#endif

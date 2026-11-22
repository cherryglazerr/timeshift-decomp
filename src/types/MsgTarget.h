#ifndef TYPES_MSGTARGET_H
#define TYPES_MSGTARGET_H

struct Child;

struct MsgTarget {
    int unk_00[26];
    Child **children;                           // +0x68
    int numChildren;                            // +0x6c
    int IndexOf(const Child *c) const
    {
        for (int i = 0; i < numChildren; i++)
            if (children[i] == c)
                return i;
        return 0;
    }
};

#endif

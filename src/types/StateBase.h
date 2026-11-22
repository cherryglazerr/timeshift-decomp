#ifndef TYPES_STATEBASE_H
#define TYPES_STATEBASE_H

struct StateBase {
    int unk_00[145];
    void Assign(const StateBase &o);            // 004b8460 (this in eax, o in edi)
};

#endif

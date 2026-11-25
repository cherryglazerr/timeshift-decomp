#ifndef TYPES_CFG_USER_H
#define TYPES_CFG_USER_H

namespace cfg {

// cfg::USER (RTTI .?AVUSER@cfg@@, no base classes), vtable 00dbc830; cfg::USER_PC
// (vtable 00dbc854) derives from it. Names unknown.
class USER {
public:
    virtual int vf00();                         // 007ed920
    virtual int vf01() = 0;                     // slot 1
    virtual int vf02();                         // 007ed930
    virtual int vf03();                         // 007ed940
    virtual int vf04();                         // 007ed950
    virtual int vf05();                         // 007ed960
    virtual int vf06();                         // 007ed970
    virtual ~USER();                            // slot 7: 007eda10 (deleting), 007ed980
};

}

#endif

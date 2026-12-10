#ifndef TYPES_SMALLNODELIST_H
#define TYPES_SMALLNODELIST_H
#include "SmallNode.h"

// PLACEHOLDER: an intrusive list of SmallNode with NodeList's layout and Insert (009477c0 has
// NodeList::Insert's body, 009b86d0). Probably the same list template as NodeList.
struct SmallNodeList {
    SmallNode *last;                            // +0x00
    SmallNode *first;                           // +0x04
    int count;                                  // +0x08
    SmallNodeIter Insert(SmallNode *node, SmallNodeIter before);    // 009477c0
    SmallNode *Remove(SmallNodeIter it);        // 00947850 (NodeList::Remove's body, 009b8760)
};

#endif

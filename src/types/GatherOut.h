#ifndef TYPES_GATHEROUT_H
#define TYPES_GATHEROUT_H

// Output of AdjGraph::Gather (009ae070): accepted node ids, and for each its run of
// items in one shared item list.
struct GatherOut {
    int count;                                  // +0x00
    unsigned short *ids;                        // +0x04
    short *itemCounts;                          // +0x08
    int *itemStarts;                            // +0x0c
    int total;                                  // +0x10
    unsigned short *items;                      // +0x14
    int maxCount;                               // +0x18
    int maxItems;                               // +0x1c
};

#endif

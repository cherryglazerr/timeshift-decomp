#ifndef TYPES_IDGRAPH_H
#define TYPES_IDGRAPH_H

// PLACEHOLDER: a link of an IdGraph bucket chain.
struct IdChainNode {
    int unk_00;                                 // +0x00
    IdChainNode *next;                          // +0x04
    int id;                                     // +0x08
};

// PLACEHOLDER: one 12-byte bucket of IdGraph.
struct IdBucket {
    IdChainNode *head;                          // +0x00
    int unk_04;
    int unk_08;
};

// PLACEHOLDER: the output of IdGraph::Collect: a bounded list of 16-bit ids.
struct IdCollector {
    int count;                                  // +0x00
    unsigned short *ids;                        // +0x04
    int unk_08[4];
    int max;                                    // +0x18
};

// PLACEHOLDER: an unknown class (no vtable reference) with id buckets (+0x40) and a visited
// bitset (+0x4c).
struct IdGraph {
    int unk_00[16];
    IdBucket *buckets;                          // +0x40
    int unk_44[2];
    unsigned int *visited;                      // +0x4c

    int IsVisited(int id) const { return visited[id >> 5] & (1 << (id & 31)); }
    void SetVisited(int id) { visited[id >> 5] |= 1 << (id & 31); }
    int Collect(int bucket, IdCollector *out);  // 009b93c0 (placeholder name)
};

#endif

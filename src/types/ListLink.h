#ifndef TYPES_LISTLINK_H
#define TYPES_LISTLINK_H

// Intrusive list link; a non-primary base at +0x1c of ListNode (009b86d0).
struct ListLink {
    ListLink *next;                             // +0x00
    ListLink *prev;                             // +0x04
};

#endif

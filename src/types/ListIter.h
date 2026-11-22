#ifndef TYPES_LISTITER_H
#define TYPES_LISTITER_H
#include "ListNode.h"


struct ListIter {
    ListNode *p;
    ListIter(ListNode *n) : p(n) {}
};

#endif

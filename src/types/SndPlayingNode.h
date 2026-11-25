#ifndef TYPES_SNDPLAYINGNODE_H
#define TYPES_SNDPLAYINGNODE_H
#include "SndPlaying.h"

// Singly linked list node walked by snd::PLAYING_ITERATOR_IMPL (00787ef0).
struct SndPlayingNode {
    SndPlaying *data;                           // +0x00
    SndPlayingNode *next;                       // +0x04
};

#endif

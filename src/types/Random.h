#ifndef TYPES_RANDOM_H
#define TYPES_RANDOM_H

// Linear congruential generator (00623280); the global one is at 01096c68.
struct Random {
    unsigned int seed;
    double Next();
    void NextBarycentric(float *a, float *b);   // 006233b0
};

#endif

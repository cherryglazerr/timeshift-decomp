#ifndef TYPES_FD_SET_H
#define TYPES_FD_SET_H

// winsock fd_set (FD_SETSIZE 64).
struct fd_set {
    unsigned int fd_count;
    unsigned int fd_array[64];
};

#endif

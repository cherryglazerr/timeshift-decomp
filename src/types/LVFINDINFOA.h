#ifndef TYPES_LVFINDINFOA_H
#define TYPES_LVFINDINFOA_H

// commctrl LVFINDINFOA (24 bytes).
struct LVFINDINFOA {
    unsigned int flags;
    const char *psz;
    long lParam;
    long ptX;
    long ptY;
    unsigned int vkDirection;
};

#endif

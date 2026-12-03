#ifndef TYPES_SSLCT_NAME_SOURCE_H
#define TYPES_SSLCT_NAME_SOURCE_H

// What sslCT_FUNC holds at +0x70: slot 0 gives the name (sslCT_FUNC::vf03). Placeholder name.
struct sslCT_NAME_SOURCE {
    virtual const char *GetName();              // slot 0
};

#endif

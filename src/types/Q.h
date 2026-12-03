#ifndef TYPES_Q_H
#define TYPES_Q_H

// Row table reached from P (00463880).
struct Q {
    int unk_00[7];
    int *rows[20];                              // +0x1c (rows[3] freed by L::ReleaseData)
};

#endif

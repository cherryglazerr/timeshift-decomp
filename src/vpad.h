// Placeholder virtual slots, to put a known virtual at a known vtable offset.
// VPAD1(a) declares one slot; VPAD10(a) ten slots (a0..a9); VPAD100(a) a hundred.
// Each use inside one class needs a distinct prefix.
#ifndef VPAD_H
#define VPAD_H

#define VPAD1(p) virtual void p();
#define VPAD10(p) VPAD1(p##0) VPAD1(p##1) VPAD1(p##2) VPAD1(p##3) VPAD1(p##4) \
                  VPAD1(p##5) VPAD1(p##6) VPAD1(p##7) VPAD1(p##8) VPAD1(p##9)
#define VPAD100(p) VPAD10(p##0) VPAD10(p##1) VPAD10(p##2) VPAD10(p##3) VPAD10(p##4) \
                   VPAD10(p##5) VPAD10(p##6) VPAD10(p##7) VPAD10(p##8) VPAD10(p##9)

#endif

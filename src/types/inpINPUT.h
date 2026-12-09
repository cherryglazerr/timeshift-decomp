#ifndef TYPES_INPINPUT_H
#define TYPES_INPINPUT_H

// inpINPUT (RTTI .?AVinpINPUT@@, no base classes), vtable 00db6df4, 35 slots.
// Abstract input interface; _inpINPUT (vtable 00db7034) implements it (the keyboard
// side with the DIK remap table is src/types/InputDevice.h). Most slots are default
// stubs; names unknown (vfNN = slot number).
class inpINPUT {
public:
    virtual ~inpINPUT() {}                      // slot 0: 00785870 (deleting)
    virtual int vf01(unsigned int *caps);       // 00785920
    virtual void vf02();                        // 007859a0
    virtual void vf03(int a);                   // 00785680
    virtual int vf04(int a, int b);             // 00785690
    virtual void vf05(int a);                   // 007856a0
    virtual void vf06(int a);                   // 007856b0
    virtual void vf07(float a, int b);          // 007856c0
    virtual void vf08(float deadzone);          // 007856d0 (_inpINPUT 007bcbb0: joystick dead zone)
    virtual float vf09();                       // 007856e0
    virtual int vf10();                         // 007856f0
    virtual int vf11(float a, float b, int c) = 0;  // slot 11 (_inpINPUT 007bc6d0; vf15 calls (0, 0, 1))
    virtual void vf12(int a);                   // 00785700
    virtual int vf13();                         // 00785710
    virtual int vf14(int a);                    // 00785720
    virtual int vf15(int a);                    // 00785730
    virtual int vf16();                         // 00785740
    virtual int vf17(int a);                    // 00785750
    virtual int vf18(int a);                    // 00785760
    virtual int vf19(int a);                    // 00785770
    virtual int vf20(int a);                    // 00785780
    virtual int vf21(int a, int b);             // 00785790
    virtual int vf22();                         // 007857a0
    virtual void vf23();                        // 007857b0
    virtual void vf24();                        // 007857c0
    virtual void vf25(int a);                   // 007857d0
    virtual void vf26();                        // 007857e0
    virtual int vf27();                         // 007857f0
    virtual void vf28();                        // 00785800
    virtual void vf29();                        // 00785810
    virtual int vf30();                         // 00785820
    virtual void vf31();                        // 00785830
    virtual void vf32();                        // 00785840
    virtual int vf33();                         // 00785850
    virtual void vf34();                        // 00785860

    unsigned int caps;                          // +0x04, set by vf01
};

#endif

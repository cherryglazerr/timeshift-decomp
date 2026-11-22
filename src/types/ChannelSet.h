#ifndef TYPES_CHANNELSET_H
#define TYPES_CHANNELSET_H

// 0046a0b0 (index in eax). Length of the channel array is not known.
struct ChannelSet {
    int unk_00[32];
    int channels[8];                            // +0x80, -1 = none
    void Send(int i, int a, int b);
};

#endif

#ifndef GUARD_SILICON_SWAP_SCREEN_H
#define GUARD_SILICON_SWAP_SCREEN_H

struct SiliconSwapState
{
    void* savedCallback;
    u8 position;
    u8 spriteId[SILICONSWAP_SPRITEIDS_COUNT];
    enum SiliconSwapStates currentState;
};

#endif //GUARD_SILICON_SWAP_SCREEN_H

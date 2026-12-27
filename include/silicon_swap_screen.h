#ifndef GUARD_SILICON_SWAP_SCREEN_H
#define GUARD_SILICON_SWAP_SCREEN_H

struct SiliconSwapState
{
  void* savedCallback;
  u8 position;
  u8 spriteId[SILICONSWAP_SPRITEID_COUNT];
  enum SiliconSwapStates currentState;
  struct Pokemon actualMons[SILICONSWAP_RESET_MON_COUNT];
};

struct SiliconSwapSpriteSheet
{
  const struct SpriteSheet spriteSheet;
  const struct SpritePalette palette;
};

#endif //GUARD_SILICON_SWAP_SCREEN_H

#ifndef GUARD_SILICON_BATTLE_FRONTIER_H
#define GUARD_SILICON_BATTLE_FRONTIER_H

#include "constants/silicon_battle_frontier.h"
#include "constants/trainers.h"
#include "constants/battle.h"
#include "constants/battle_partner.h"
#include "constants/nameplate.h"
u16 SiliconFrontier_GetTrainerClass(enum SiliconFrontierTrainerIds trainerId);
const u8* SiliconFrontier_GetTrainerName(enum SiliconFrontierTrainerIds trainerId);
const u8* SiliconFrontier_GetBattleText(enum SiliconFrontierSpeechStrings stringId, enum SiliconFrontierTrainerIds trainerId);

bool32 SiliconFrontier_ShouldSpeciesBeBlockedFromFrontier(enum Species species);
u32 SiliconFroniter_CountCaughtBlockedSpecies(void);
void SiliconFroniter_HealUpdateDamage(void);

struct SiliconFrontierStreaks
{
    u16 currentStreak;
    u16 longestStreak;
};

struct SiliconFrontierTrainers
{
    u16 unlockFlag;
    u8 trainerClass;
    u16 objectGfxId;
    const u8 *trainerName;
    const u8* text[SILICON_FRONTIER_TEXT_PLAYER_COUNT];
    const u16 monSet[SILICON_FRONTIER_MON_ID_BATTLE_COUNT][SILICON_FRONTIER_MON_SET_SIZE];
    const u16 partnerMonSet[SPARRING_TYPE_COUNT+1][FRONTIER_MULTI_PARTY_SIZE];
    enum NameplateSpeaker speaker;
    enum NameplateTail tail;
    enum NameplateEmotes emote;
    u8 partner;
};

struct SiliconFrontierData
{
    u8 milestone[SILICON_FRONTIER_BOSS_PHASE_COUNT];
    u16 badge[SILICON_FRONTIER_BOSS_PHASE_COUNT];
    const u8 *badgeName[SILICON_FRONTIER_BOSS_PHASE_COUNT];
    enum SiliconFrontierTrainerIds boss[SILICON_FRONTIER_BOSS_PHASE_COUNT];
    const u8 *originalName;
    const u8 *name;
    mapsec_s16_t mapsec;
};

bool8 SiliconFroniter_IsCurrentChallengeTypeMulti(void);
void SiliconFrontier_ResetSketchedMoves(void);
u32 SiliconFroniter_GetPartySizeFromCurrentChallenge(void);
void SiliconFrontier_ResetArcadeData(void);
u8 SiliconFrontier_GetBattleIndexValue(void);
enum BattleSide ConvertBattleTrainerToBattleSide(enum BattleTrainer battleTrainer);
enum SiliconFrontierTrainerIds SiliconFrontier_GenerateOpponent(enum BattlerPosition position);
enum SiliconFrontierTrainerIds GetRandomSiliconFrontierTrainer(void);

#endif // GUARD_SILICON_BATTLE_FRONTIER_H

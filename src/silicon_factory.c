#include "global.h"
#include "silicon_factory.h"
#include "event_data.h"
#include "string_util.h"
#include "move.h"
#include "constants/battle_move_effects.h"
#include "constants/battle.h"
#include "frontier_util.h"
#include "battle_frontier.h"
#include "constants/battle_frontier.h"
#include "constants/battle_factory.h"
#include "constants/silicon_factory.h"
#include "silicon_battle_frontier.h"
#include "silicon_frontier_accessors.h"

void SiliconFrontier_SetFactoryNext(void)
{
    u32 opponentA = 0, opponentB = 0;
    SiliconFrontier_SetAllOpponents(&opponentA,&opponentB);

    VarSet(VAR_BATTLE_CONVENTION_NEXT_OPPONENT_A,opponentA);
    VarSet(VAR_BATTLE_CONVENTION_NEXT_OPPONENT_B,opponentB);
}

void SiliconFrontier_BufferFactoryNextNames(void)
{
    u32 opponentA = VarGet(VAR_BATTLE_CONVENTION_NEXT_OPPONENT_A);
    u32 opponentB = VarGet(VAR_BATTLE_CONVENTION_NEXT_OPPONENT_B);

    StringCopy(gStringVar1,SiliconFrontier_GetTrainerName(opponentA));
    StringCopy(gStringVar2,SiliconFrontier_GetTrainerName(opponentB));
}

void SiliconFrontier_ResetSavedFactoryMonIds(enum SiliconFrontierChallengeType challengeType)
{
    for (enum BattleSide battleSide = 0; battleSide < NUM_BATTLE_SIDES; battleSide++)
      for (u32 slot = 0; slot < MAX_FRONTIER_PARTY_SIZE; slot++)
        SiliconFrontier_SetFactoryRentalMon(battleSide,challengeType,slot,SILICON_FRONTIER_MON_NULL);
}

bool32 SiliconFrontier_ShouldFactoryResetParty(void)
{
    enum SiliconFrontierFacility facility = SiliconFrontier_GetFacilityFromCurrentChallenge();

    if (facility != SILICON_FACILITY_FACTORY)
        return FALSE;

    enum SiliconFrontierChallengeType challengeType = SiliconFrontier_GetTypeFromCurrentChallenge();
    enum SiliconFrontierSparringTypes sparringType = SiliconFrontier_GetCurrentChallengeSparringType();

    u32 currentStreak = SiliconFrontier_GetCurrentStreak(facility,challengeType, sparringType);

    if (currentStreak == 0)
        return TRUE;

    return ((currentStreak % SILICON_FRONTIER_CONVENTION_RESET_POINT) == 0);
}

void Script_SiliconFrontier_ShouldFactoryResetParty(void)
{
    gSpecialVar_Result = SiliconFrontier_ShouldFactoryResetParty();
}

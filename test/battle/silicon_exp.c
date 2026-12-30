#include "global.h"
#include "test/battle.h"
#include "silicon_test_exp.h"
#include "siliconStarter.h"
#include "daycare.h"
#include "ui_pokedex.h"
#include "constants/teaching_types.h"
#include "gba/isagbprint.h"

#define SiliconExpTest(data, benchPercent) _SiliconExpTest(data, player, benchPercent)
#define SILICON_MINIMUM_BENCH_LEVEL_PERCENT 75

void _SiliconExpTest(const struct SiliconExpTestData *data, struct BattlePokemon *player, u32 benchPercent)
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP);

    u32 startLevel = max(GetLowestLevelStarter(),data->startLevel);
    u32 numTrainers = ExpTest_CountTrainers(data);
    gSiliconExpTestState.data = data;
    gSiliconExpTestState.isExpTest = TRUE;
    u32 species = ExpTest_GetSlowestMonForBracket(startLevel, data->targetLevel);
    for (u32 i = 0; i < numTrainers; i++) {
        PARAMETRIZE { }
    }

    GIVEN {
        PLAYER(species) { Level(startLevel); Speed(100); Moves(MOVE_CELEBRATE, MOVE_EXP_TEST_SETUP, MOVE_EXP_TEST_FINISH); }
        PLAYER(species) { Level(startLevel); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_EXP_TEST); Speed(1); }
        OPPONENT(SPECIES_WYNAUT) { Moves(MOVE_EXP_TEST); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_EXP_TEST_SETUP); }
        for (u32 i = 0; i < PARTY_SIZE; i++) {
            TURN { }
        }
        TURN { MOVE(player, MOVE_EXP_TEST_FINISH); }
    } FINALLY {
        gSiliconExpTestState.isExpTest = FALSE;
        u32 finalExp = gSiliconExpTestState.expTestExp;
        u32 targetFrontExp = ExpTest_GetTargetExp(species, data->targetLevel);
        u32 finalExpBack = gSiliconExpTestState.backExp;
        u32 targetBackExp = ExpTest_GetTargetExp(species, startLevel) + benchPercent * (ExpTest_GetTargetExp(species, data->targetLevel) - ExpTest_GetTargetExp(species, startLevel)) / 100;

        if (finalExp < targetFrontExp)
        {
            u32 missingExp = targetFrontExp - finalExp;
            u32 expToGet = targetFrontExp - ExpTest_GetTargetExp(species, startLevel);
            u32 fracProgress = 100 * (finalExp - ExpTest_GetTargetExp(species, startLevel)) / expToGet;
            Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__, "%s:%d: Active Pokemon need %d more exp (0.%d to goal)", gTestRunnerState.test->filename, __LINE__, missingExp, fracProgress);
        }

        if (finalExpBack < targetBackExp)
        {
            u32 missingExp = targetBackExp - finalExpBack;
            u32 expToGet = targetBackExp - ExpTest_GetTargetExp(species, startLevel);
            u32 fracProgress = 100 * (finalExpBack - ExpTest_GetTargetExp(species, startLevel)) / expToGet;
            Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__, "%s:%d: Benched Pokemon need %d more exp (0.%d to goal of 0.%d of level %d to %d)", gTestRunnerState.test->filename, __LINE__, missingExp, fracProgress, benchPercent, startLevel, data->targetLevel);
        }
        ExpTest_ZeroData();
    }
}

//  Test parameters defined here

static const struct SiliconExpTestData sBelenTrainers =
{
    .startLevel = MIN_LEVEL,
    .targetLevel = LEVEL_CAP_VALUE_0,
    .trainerIds =
    {
        TRAINER_00317DFA,
        TRAINER_0049EFE8,
        TRAINER_023957DE,
        TRAINER_006E7EFD,
        TRAINER_007F06A5,
        TRAINER_01103D48,
        TRAINER_0272920D,
        TRAINER_022A53A0,
        TRAINER_012ED80D,
        TRAINER_01E6E96E,
        TRAINER_0092D526,
        TRAINER_00C593A8,
        TRAINER_01E7C79B,
        TRAINER_01C7AF3F,
        TRAINER_02EEB783,
        TRAINER_026E91A6,
        TRAINER_029E0EF0,
        TRAINER_00E46F7D,
        TRAINER_032E8AC9,
        TRAINER_0389363C,
        TRAINER_040CEA33,
        TRAINER_NONE
    },
};

static const struct SiliconExpTestData sBaiya_NewassholeappearsTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_0,
    .targetLevel = LEVEL_CAP_VALUE_1,
    .trainerIds =
    {
        TRAINER_0465BF77,
        TRAINER_0467DF00,
        TRAINER_04687C53,
        TRAINER_048D5D99,
        TRAINER_04E334E9,
        TRAINER_04A59E40,
        TRAINER_05BDEABF,
        TRAINER_06400A0C,
        TRAINER_070F6125,
        TRAINER_NONE
    },
};

static const struct SiliconExpTestData sShinzo_GymTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_1,
    .targetLevel = LEVEL_CAP_VALUE_2,
    .trainerIds =
    {
        TRAINER_031A849F,
        TRAINER_041FD20E,
        TRAINER_045FDD44,
        TRAINER_068B06CE,
        TRAINER_06BE2D1B,
        TRAINER_06C68007,
        TRAINER_06D2BD08,
        TRAINER_07D063A5,
        TRAINER_09AEC824,
        TRAINER_09B7B6C8,
        TRAINER_0A542D33,
        TRAINER_NONE
    },
};
/*
static const struct SiliconExpTestData sCharlotte_OldassholeappearsTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_2,
    .targetLevel = LEVEL_CAP_VALUE_3,
    .trainerIds =
    {
        TRAINER_NONE
    },
};*/

static const struct SiliconExpTestData sEmrys_GymTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_3,
    .targetLevel = LEVEL_CAP_VALUE_4,
    .trainerIds =
    {
        TRAINER_0AF40D0B,
        TRAINER_0B48C7D0,
        TRAINER_0C95C833,
        TRAINER_0AAB38A6,
        TRAINER_0C543C80,
        TRAINER_0A8B9F88,
        TRAINER_0A8FC005,
        TRAINER_0C0A9B2F,
        TRAINER_NONE
    },
};

static const struct SiliconExpTestData sBaiya_AssholeshomeTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_4,
    .targetLevel = LEVEL_CAP_VALUE_5,
    .trainerIds =
    {
        TRAINER_1BC45966,
        TRAINER_1C2B088C,
        TRAINER_1C6CA7F6,
        TRAINER_1CBE4FB1,
        TRAINER_DON_AND_MEL,
        TRAINER_1CC4D5D6,
        TRAINER_1D63E5A1,
        TRAINER_1D7A6DED,
        TRAINER_1D93B10D,
        TRAINER_OLLY,
        TRAINER_NONE
    },
};
/*
static const struct SiliconExpTestData sPua_GymTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_5,
    .targetLevel = LEVEL_CAP_VALUE_6,
    .trainerIds =
    {
        TRAINER_NONE
    },
};*/
static const struct SiliconExpTestData sTalaTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_6,
    .targetLevel = LEVEL_CAP_VALUE_7,
    .trainerIds =
    {
        TRAINER_0D416B2C,
        TRAINER_0D4BA0F1,
        TRAINER_0DA021EF,
        TRAINER_0E19F1A8,
        TRAINER_0E42221A,
        TRAINER_0ED24EF1,
        TRAINER_0F03CF8D,
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sNeriene_GymTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_7,
    .targetLevel = LEVEL_CAP_VALUE_8,
    .trainerIds =
    {
        TRAINER_0F3D8011,
        TRAINER_0F3DB5D8,
        TRAINER_0F5F82C3,
        TRAINER_0FFBCCB9,
        TRAINER_1075163A,
        TRAINER_10751EAA,
        TRAINER_10E3552B,
        TRAINER_1114BC23,
        TRAINER_NONE
    },
};
/*
static const struct SiliconExpTestData sCharlotte_BeachbattleTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_8,
    .targetLevel = LEVEL_CAP_VALUE_9,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sDimu_GymTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_9,
    .targetLevel = LEVEL_CAP_VALUE_10,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
*/
static const struct SiliconExpTestData sBd_GymTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_10,
    .targetLevel = LEVEL_CAP_VALUE_11,
    .trainerIds =
    {
        TRAINER_1508BB71,
        TRAINER_1510C80A,
        TRAINER_15598A38,
        TRAINER_15A66566,
        TRAINER_15C87858,
        TRAINER_1648CE6E,
        TRAINER_1710375D,
        TRAINER_17DCC938,
        TRAINER_114EB3AD,
        TRAINER_11EDE0DC,
        TRAINER_120A20F6,
        TRAINER_13113EC0,
        TRAINER_1387ABBC,
        TRAINER_148A3C6B,
        TRAINER_14C5EE6C,
        TRAINER_NONE,
    },
};
/*
static const struct SiliconExpTestData sBaiya_Battle8Trainers =
{
    .startLevel = LEVEL_CAP_VALUE_11,
    .targetLevel = LEVEL_CAP_VALUE_12,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sAmi_GymTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_12,
    .targetLevel = LEVEL_CAP_VALUE_13,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sBaiya_WhyareyouhelpingthemTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_13,
    .targetLevel = LEVEL_CAP_VALUE_15,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sLeagueopponent1Trainers =
{
    .startLevel = LEVEL_CAP_VALUE_15,
    .targetLevel = LEVEL_CAP_VALUE_16,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sLeagueopponent2Trainers =
{
    .startLevel = LEVEL_CAP_VALUE_15,
    .targetLevel = LEVEL_CAP_VALUE_16,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sLeagueopponent3Trainers =
{
    .startLevel = LEVEL_CAP_VALUE_15,
    .targetLevel = LEVEL_CAP_VALUE_16,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sLeagueopponent4Trainers =
{
    .startLevel = LEVEL_CAP_VALUE_16
        .targetLevel = LEVEL_CAP_VALUE_17
        .trainerIds =
        {
            TRAINER_NONE
        },
};
static const struct SiliconExpTestData sBaiya_FinalsTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_16,
    .targetLevel = LEVEL_CAP_VALUE_17,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sBaiya_LetsgrablunchTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_17,
    .targetLevel = LEVEL_CAP_VALUE_18,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sImelda_RestorationTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_18,
    .targetLevel = LEVEL_CAP_VALUE_19,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sBaiya_LetsburnthismotherdownTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_19,
    .targetLevel = LEVEL_CAP_VALUE_20,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sAdaora_HowdisappointingTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_19,
    .targetLevel = LEVEL_CAP_VALUE_20,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sVigrim_ManhuntTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_19,
    .targetLevel = LEVEL_CAP_VALUE_20,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sDianthaTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_20,
    .targetLevel = LEVEL_CAP_VALUE_21,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sKeiying_WarehouseriskTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_21,
    .targetLevel = LEVEL_CAP_VALUE_22,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sArriba_CeoTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_21,
    .targetLevel = LEVEL_CAP_VALUE_22,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sBuzzr_CeoTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_21,
    .targetLevel = LEVEL_CAP_VALUE_22,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sPresto_CeoTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_21,
    .targetLevel = LEVEL_CAP_VALUE_22,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sExcadrillTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_22,
    .targetLevel = LEVEL_CAP_VALUE_23,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sRamesh_IminTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_23,
    .targetLevel = LEVEL_CAP_VALUE_24,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sCharlotte_IminTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_24,
    .targetLevel = LEVEL_CAP_VALUE_25,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sLucrezia_YoucantstopmeTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_25,
    .targetLevel = LEVEL_CAP_VALUE_26,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
static const struct SiliconExpTestData sLucrezia_WecanstopyouactuallyTrainers =
{
    .startLevel = LEVEL_CAP_VALUE_25,
    .targetLevel = LEVEL_CAP_VALUE_26,
    .trainerIds =
    {
        TRAINER_NONE
    },
};
}*/

//  Actual tests here

WILD_BATTLE_TEST("Silicon Exp Test: Catch-up experience works", s32 exp)
{
    u32 selectedLevel = 10;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_PLAYER_LEVEL, BATTLE_OPTION_LEVEL_NO_CAP);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXP_MULTIPLIER, BATTLE_OPTION_MULTIPLIER_1);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXPERIENCE, BATTLE_OPTION_EXPERIENCE_ACTIVE);

    for (u32 j = 10; j <= 20; j++) {
        PARAMETRIZE { }
    }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(selectedLevel); }
        PLAYER(SPECIES_WYNAUT) { Level(selectedLevel + i); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Wobbuffet fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        for (u32 resultIndex = 0; resultIndex < 11; resultIndex++)
            EXPECT_MUL_EQ(results[0].exp, Q_4_12(1 + (resultIndex / 5)), results[resultIndex].exp);
    }
}

WILD_BATTLE_TEST("Silicon Exp Test: Catch-up experience multiplies EV gains")
{
    u32 selectedLevel = 10;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_PLAYER_LEVEL, BATTLE_OPTION_LEVEL_NO_CAP);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXP_MULTIPLIER, BATTLE_OPTION_MULTIPLIER_1);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXPERIENCE, BATTLE_OPTION_EXPERIENCE_ACTIVE);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_POINTS_MESSAGES, BATTLE_OPTION_POINTS_MESSAGES_OFF);

    for (u32 j = 10; j <= 20; j++) {
        PARAMETRIZE { }
    }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(selectedLevel); Moves(MOVE_SCRATCH); }
        PLAYER(SPECIES_WYNAUT) { Level(selectedLevel + i); }
        OPPONENT(SPECIES_CATERPIE) { Level(1); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonEVCount(&gParties[B_TRAINER_PLAYER][0]), gSpeciesInfo[SPECIES_CATERPIE].evYield_HP * (1 + (i / 5)));
    }
}

WILD_BATTLE_TEST("Silicon Exp Test: Catch-up EVs respect the per-stat cap and update the message")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_PLAYER_LEVEL, BATTLE_OPTION_LEVEL_NO_CAP);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXP_MULTIPLIER, BATTLE_OPTION_MULTIPLIER_0);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXPERIENCE, BATTLE_OPTION_EXPERIENCE_ACTIVE);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_POINTS_MESSAGES, BATTLE_OPTION_POINTS_MESSAGES_ON);

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(10); Moves(MOVE_SCRATCH); HPEV(MAX_PER_STAT_EVS - 1); }
        PLAYER(SPECIES_WYNAUT) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(1); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        MESSAGE("Wobbuffet gained 0 Exp. Points and 3 Effort Values!");
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), MAX_PER_STAT_EVS);
        EXPECT_EQ(GetMonEVCount(&gParties[B_TRAINER_PLAYER][0]), MAX_PER_STAT_EVS + 2);
    }
}

WILD_BATTLE_TEST("Silicon Exp Test: Catch-up EVs respect the total cap")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_PLAYER_LEVEL, BATTLE_OPTION_LEVEL_NO_CAP);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXP_MULTIPLIER, BATTLE_OPTION_MULTIPLIER_0);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXPERIENCE, BATTLE_OPTION_EXPERIENCE_ACTIVE);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_POINTS_MESSAGES, BATTLE_OPTION_POINTS_MESSAGES_ON);

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(10); Moves(MOVE_SCRATCH); HPEV(252); AttackEV(252); DefenseEV(4); }
        PLAYER(SPECIES_WYNAUT) { Level(20); }
        OPPONENT(SPECIES_MAGIKARP) { Level(1); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Magikarp fainted!");
        MESSAGE("Wobbuffet gained 0 Exp. Points and 2 Effort Values!");
    } THEN {
        EXPECT_EQ(GetMonEVCount(&gParties[B_TRAINER_PLAYER][0]), MAX_TOTAL_EVS);
    }
}

WILD_BATTLE_TEST("Silicon Exp Test: Catch-up EVs are doubled by Pokerus", u16 evs)
{
    u8 pokerus = 0;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_PLAYER_LEVEL, BATTLE_OPTION_LEVEL_NO_CAP);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXP_MULTIPLIER, BATTLE_OPTION_MULTIPLIER_0);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXPERIENCE, BATTLE_OPTION_EXPERIENCE_ACTIVE);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_POINTS_MESSAGES, BATTLE_OPTION_POINTS_MESSAGES_OFF);

    PARAMETRIZE { pokerus = 0; }
    PARAMETRIZE { pokerus = 1; }

    GIVEN {
        WITH_CONFIG(POKERUS_ENABLED, TRUE);
        PLAYER(SPECIES_WOBBUFFET) { Level(10); Moves(MOVE_SCRATCH); }
        PLAYER(SPECIES_WYNAUT) { Level(15); }
        SetMonData(&PLAYER_PARTY[0], MON_DATA_POKERUS, &pokerus);
        OPPONENT(SPECIES_CATERPIE) { Level(1); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        results[i].evs = GetMonEVCount(&gParties[B_TRAINER_PLAYER][0]);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].evs, Q_4_12(2), results[1].evs);
    }
}

WILD_BATTLE_TEST("Silicon Exp Test: Catch-up EVs apply Macho Brace to bonus EVs")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_PLAYER_LEVEL, BATTLE_OPTION_LEVEL_NO_CAP);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXP_MULTIPLIER, BATTLE_OPTION_MULTIPLIER_0);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXPERIENCE, BATTLE_OPTION_EXPERIENCE_ACTIVE);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_POINTS_MESSAGES, BATTLE_OPTION_POINTS_MESSAGES_OFF);

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(10); Moves(MOVE_SCRATCH); Item(ITEM_MACHO_BRACE); }
        PLAYER(SPECIES_WYNAUT) { Level(15); }
        OPPONENT(SPECIES_CATERPIE) { Level(1); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonEVCount(&gParties[B_TRAINER_PLAYER][0]), gSpeciesInfo[SPECIES_CATERPIE].evYield_HP * 4);
    }
}

WILD_BATTLE_TEST("Silicon Exp Test: Catch-up EVs do not multiply Power Item bonus")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_PLAYER_LEVEL, BATTLE_OPTION_LEVEL_NO_CAP);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXP_MULTIPLIER, BATTLE_OPTION_MULTIPLIER_0);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_EXPERIENCE, BATTLE_OPTION_EXPERIENCE_ACTIVE);
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS, BATTLE_OPTIONS_POINTS_MESSAGES, BATTLE_OPTION_POINTS_MESSAGES_OFF);

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(10); Moves(MOVE_SCRATCH); Item(ITEM_POWER_WEIGHT); }
        PLAYER(SPECIES_WYNAUT) { Level(15); }
        OPPONENT(SPECIES_BLISSEY) { Level(1); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        u32 powerItemBonus = GetItemHoldEffectParam(ITEM_POWER_WEIGHT);
        EXPECT_EQ(GetMonEVCount(&gParties[B_TRAINER_PLAYER][0]), gSpeciesInfo[SPECIES_BLISSEY].evYield_HP * 2 + powerItemBonus);
    }
}

#if TRAINERCHECK

AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Belen")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBelenTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Baiya Newassholeappears")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBaiya_NewassholeappearsTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}

AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Shinzo Gym")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sShinzo_GymTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}

/*
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Charlotte Oldassholeappears")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sCharlotte_OldassholeappearsTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);

    */

AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Emrys Gym")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sEmrys_GymTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}

AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Baiya Assholeshome")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBaiya_AssholeshomeTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
/*
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Pua Gym")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sPua_GymTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}*/
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Tala")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sTalaTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Neriene Gym")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sNeriene_GymTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
/*
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Charlotte Beachbattle")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sCharlotte_BeachbattleTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Dimu Gym")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sDimu_GymTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
*/
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: BD Gym")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBd_GymTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
/*
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Baiya Battle8")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBaiya_Battle8Trainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Ami Gym")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sAmi_GymTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Baiya Whyareyouhelpingthem")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBaiya_WhyareyouhelpingthemTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Leagueopponent1")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sLeagueopponent1Trainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Leagueopponent2")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sLeagueopponent2Trainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Leagueopponent3")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sLeagueopponent3Trainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Leagueopponent4")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sLeagueopponent4Trainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Baiya Finals")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBaiya_FinalsTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Baiya Letsgrablunch")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBaiya_LetsgrablunchTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Imelda Restoration")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sImelda_RestorationTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Baiya Letsburnthismotherdown")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBaiya_LetsburnthismotherdownTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Adaora Howdisappointing")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sAdaora_HowdisappointingTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Vigrim Manhunt")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sVigrim_ManhuntTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Diantha")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sDianthaTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Keiying Warehouserisk")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sKeiying_WarehouseriskTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Arriba Ceo")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sArriba_CeoTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Buzzr Ceo")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sBuzzr_CeoTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Presto Ceo")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sPresto_CeoTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Excadrill")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sExcadrillTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Ramesh Imin")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sRamesh_IminTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Charlotte Imin")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sCharlotte_IminTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Lucrezia Youcantstopme")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sLucrezia_YoucantstopmeTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
AI_SINGLE_BATTLE_TEST("Silicon Exp Test: Lucrezia Wecanstopyouactually")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1);

    SiliconExpTest(&sLucrezia_WecanstopyouactuallyTrainers, SILICON_MINIMUM_BENCH_LEVEL_PERCENT);
}
*/

bool8 ShouldReportNoPartyMons(u32 trainerId, enum DifficultyLevel difficulty)
{
    if (trainerId == TRAINER_NONE)
        return FALSE;

    if (difficulty != DIFFICULTY_NORMAL)
        return FALSE;

    return TRUE;
}

TEST("All Resido Mons have learnsets")
{
    for (u32 monIndex = 0; monIndex < NUM_SPECIES; monIndex++)
    {
        enum ResidoDexNumbers residoId = ConvertSpeciesIdToResidoDex(monIndex);
        if (residoId == RESIDO_DEX_NONE || residoId == RESIDO_DEX_COUNT)
            continue;

        if (gSpeciesInfo[monIndex].teachingType == TM_ILLITERATE)
            continue;

        const u16 *teachables = GetSpeciesTeachableLearnset(monIndex);
        if (teachables[0] == MOVE_UNAVAILABLE || teachables[0] == MOVE_NONE)
            Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__, "%s:%d: %d | %s has no teachables moves!",gTestRunnerState.test->filename, __LINE__,monIndex,GetSpeciesName(monIndex));
    }
}

TEST("All Resido Trainers have Pokemon in the Resido Dex")
{
    for (enum DifficultyLevel difficulty = 0; difficulty < DIFFICULTY_COUNT; difficulty++)
    {
        for (u32 trainerId = 0; trainerId < TRAINERS_COUNT; trainerId++)
        {
            const struct Trainer *trainer = GetTrainerFromGame(trainerId, difficulty);

            if (trainer == NULL)
                continue;

            u32 partySize = trainer->partySize;

            if (partySize == 0)
            {
                if (ShouldReportNoPartyMons(trainerId,difficulty))
                    Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__, "%s:%d: %S (%d) has no mons.", gTestRunnerState.test->filename, __LINE__, GetTrainerNameFromId(trainerId), trainerId);
                else
                    continue;
            }

            const struct TrainerMon *party = trainer->party;

            for (u32 monIndex = 0; monIndex < partySize; monIndex++)
            {
                u32 species = party[monIndex].species;

                if (species == SPECIES_NONE || species >= NUM_SPECIES)
                {
                    continue;
                }

                if ((species >= SPECIES_SHARPRISE_START) && (species <= SPECIES_SHARPRISE_END))
                    continue;

                enum ResidoDexNumbers residoId = ConvertSpeciesIdToResidoDex(species);

                if (residoId != RESIDO_DEX_NONE && residoId != RESIDO_DEX_COUNT)
                    continue;

                Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__, "%s:%d: %S %S is not in Resido.", gTestRunnerState.test->filename, __LINE__, GetTrainerNameFromId(trainerId), GetSpeciesName(species));

            }
        }
    }
}

static bool8 CanSpeciesLearnMove(u32 species, u32 move, u32 level, u32 *neededLevel)
{
    if ((move == MOVE_OVERHEAT   && species == SPECIES_ROTOM_HEAT)  ||
            (move == MOVE_AIR_SLASH  && species == SPECIES_ROTOM_FAN)   ||
            (move == MOVE_BLIZZARD   && species == SPECIES_ROTOM_FROST) ||
            (move == MOVE_LEAF_STORM && species == SPECIES_ROTOM_MOW)   ||
            (move == MOVE_HYDRO_PUMP && species == SPECIES_ROTOM_WASH))
        return TRUE;

    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move)
        {
            if (learnset[i].level <= level || !IsMonInUndiscoveredOrGenderless(species))
                return TRUE;

            *neededLevel = learnset[i].level;
        }
    }

    const u16 *teachables = GetSpeciesTeachableLearnset(species);
    for (u32 i = 0; teachables[i] != MOVE_UNAVAILABLE; i++)
        if (teachables[i] == move)
            return TRUE;

    const u16 *eggMoves = GetSpeciesEggMoves(species);
    for (u32 i = 0; eggMoves[i] != MOVE_UNAVAILABLE; i++)
        if (eggMoves[i] == move)
            return TRUE;

    return FALSE;
}

static u16 GetPreEvolution(u16 targetSpecies)
{
    for (u32 species = 1; species < NUM_SPECIES; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;

        const struct Evolution *evolutions = GetSpeciesEvolutions(species);

        if (!evolutions)
            continue;

        for (u32 evolutionIndex = 0; evolutions[evolutionIndex].method != EVOLUTIONS_END; evolutionIndex++)
            if (SanitizeSpeciesId(evolutions[evolutionIndex].targetSpecies) == targetSpecies)
                return species;
    }
    return SPECIES_NONE;
}

TEST("All Resido Trainers do not have Game Move / Ability Errors")
{
    for (enum DifficultyLevel difficulty = 0; difficulty < DIFFICULTY_COUNT; difficulty++)
    {
        for (enum ResidoTrainerIds trainerId = 0; trainerId < TRAINERS_COUNT; trainerId++)
        {
            const struct Trainer *trainer = GetTrainerFromGame(trainerId, difficulty);
            if (!trainer || trainer->partySize == 0)
                continue;

            for (u32 monIndex = 0; monIndex < trainer->partySize; monIndex++)
            {
                const struct TrainerMon *mon = &trainer->party[monIndex];
                enum Species species = mon->species;

                if (!IsSpeciesEnabled(species))
                    continue;

                u32 level = mon->lvl;
                enum Ability ability = mon->ability;

                const struct SpeciesInfo *speciesInfo = &gSpeciesInfo[species];
                u32 abilityNum = 0;
                u32 maxAbilityNum = ARRAY_COUNT(speciesInfo->abilities);
                for (abilityNum = 0; abilityNum < maxAbilityNum; ++abilityNum)
                {
                    if (ability == ABILITY_NONE)
                        break;

                    if (speciesInfo->abilities[abilityNum] == ability)
                        break;
                }

                if (abilityNum >= maxAbilityNum)
                    Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__,"%s:%d: %S's %S (#%d) has invalid ability %S.",gTestRunnerState.test->filename, __LINE__, GetTrainerNameFromId(trainerId),GetSpeciesName(species), monIndex, GetAbilityName(ability));

                if (species == SPECIES_SMEARGLE)
                    continue;

                for (u32 moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
                {
                    enum Move move = mon->moves[moveIndex];
                    if (move == MOVE_NONE)
                        continue;

                    u32 neededLevel = 0;
                    bool32 canLearn = FALSE;
                    enum Species currentSpecies = species;

                    for (u32 depth = 0; depth < 5; depth++)
                    {
                        if (CanSpeciesLearnMove(currentSpecies, move, level, &neededLevel))
                        {
                            canLearn = TRUE;
                            break;
                        }

                        currentSpecies = GetPreEvolution(currentSpecies);
                        if (currentSpecies == SPECIES_NONE)
                            break;
                    }

                    if (canLearn)
                        continue;

                    if (neededLevel > 0)
                    {
                        Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__,"%s:%d: %S's %S (#%d) has invalid move %S (Lvl %d < Req %d).",gTestRunnerState.test->filename, __LINE__, GetTrainerNameFromId(trainerId),GetSpeciesName(species), monIndex, GetMoveName(move), level, neededLevel);
                    }
                    else
                    {
                        Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__,"%s:%d: %S's %S (#%d) has invalid move %S.",gTestRunnerState.test->filename, __LINE__, GetTrainerNameFromId(trainerId),GetSpeciesName(species), monIndex, GetMoveName(move));
                    }
                }
            }
        }
    }
}

#endif // TRAINERCHECK

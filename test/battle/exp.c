#include "global.h"
#include "test/battle.h"

WILD_BATTLE_TEST("Pokemon gain experience after catching a Pokemon (Gen6+)")
{
    u8 level = 0;
    u32 config = 0;

    PARAMETRIZE { level = MAX_LEVEL; config = GEN_5; }
    PARAMETRIZE { level = 50;        config = GEN_5; }
    PARAMETRIZE { level = 50;        config = GEN_6; }

    GIVEN {
        WITH_CONFIG(B_EXP_CATCH, config);
        PLAYER(SPECIES_WOBBUFFET) { Level(level); }
        OPPONENT(SPECIES_CATERPIE) { HP(1); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_ULTRA_BALL, WITH_RNG(RNG_BALLTHROW_SHAKE, 0)); }
    } SCENE {
        MESSAGE("You used Ultra Ball!");
        ANIMATION(ANIM_TYPE_SPECIAL, B_ANIM_BALL_THROW, player);
        if (level != MAX_LEVEL && config >= GEN_6) {
            EXPERIENCE_BAR(player);
        } else {
            NOT EXPERIENCE_BAR(player);
        }
    }
}

WILD_BATTLE_TEST("Higher leveled Pokemon give more exp", s32 exp)
{
    u8 level = 0;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Level

    PARAMETRIZE { level = 5; }
    PARAMETRIZE { level = 10; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(level); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        EXPECT_GT(results[1].exp, results[0].exp);
    }
}

WILD_BATTLE_TEST("Lucky Egg boosts gained exp points by 50%", s32 exp)
{
    enum Item item = ITEM_NONE;

    PARAMETRIZE { item = ITEM_LUCKY_EGG; }
    PARAMETRIZE { item = ITEM_NONE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(20); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].exp, Q_4_12(1.5), results[0].exp);
    }
}

#if (B_SCALED_EXP == GEN_5 || B_SCALED_EXP >= GEN_7)

WILD_BATTLE_TEST("Exp is scaled to player and opponent's levels", s32 exp)
{
    u8 level = 0;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Level

    PARAMETRIZE { level = 5; }
    PARAMETRIZE { level = 10; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(level); }
        OPPONENT(SPECIES_CATERPIE) { Level(5); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        EXPECT_GT(results[0].exp, results[1].exp);
    }
}

#endif

WILD_BATTLE_TEST("Large exp gains are supported", s32 exp) // #1455
{
    u8 level = 0;

    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Experience

    PARAMETRIZE { level = 10; }
    PARAMETRIZE { level = 50; }
    PARAMETRIZE { level = MAX_LEVEL; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(1); Item(ITEM_LUCKY_EGG); OTName("Test"); } // OT Name is different so it gets more exp as a traded mon
        OPPONENT(SPECIES_BLISSEY) { Level(level); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Blissey fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } THEN {
        EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL) > 1);
        EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP) > 1);
    } FINALLY {
        EXPECT_GT(results[1].exp, results[0].exp);
        EXPECT_GT(results[2].exp, results[1].exp);
    }
}

// Start siliconMerge
/*
WILD_BATTLE_TEST("Transformed Pokemon gives the experience points of the copied species in Gen 3 and 4")
{
    u32 speciesExp = 0;
    u32 gen = 0;
    s32 gainedExp;

    for (u32 j = GEN_1; j <= GEN_LATEST; j++)
    {
        if (j == GEN_3 || j == GEN_4)
        {
            PARAMETRIZE(speciesExp = SPECIES_BLISSEY, gen = j);
        }
        else
        {
            PARAMETRIZE(speciesExp = SPECIES_DITTO, gen = j);
        }
    }

    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_TRANSFORM_BATTLE_REWARDS, gen);
        PLAYER(SPECIES_BLISSEY) { Level(1); Moves(MOVE_MEMENTO);}
        OPPONENT(SPECIES_DITTO) { Level(7); Ability(ABILITY_IMPOSTER); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_MEMENTO); }
    } SCENE {
        EXPERIENCE_BAR(player, captureGainedExp: &gainedExp);
    } THEN {
        EXPECT_EQ(gainedExp, gSpeciesInfo[speciesExp].expYield);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), 1 + gSpeciesInfo[speciesExp].expYield);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), gSpeciesInfo[speciesExp].evYield_HP);
    }
}
*/
// End siliconMerge

#if I_EXP_SHARE_ITEM < GEN_6

WILD_BATTLE_TEST("Exp Share(held) gives Experience to mons which did not participate in battle")
{
    enum Item item = ITEM_NONE;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXPERIENCE,BATTLE_OPTION_EXPERIENCE_PARTY); // Battle Settings: Experience

    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_EXP_SHARE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { Level(40); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        // This message should appear only for gen6> exp share.
        NOT MESSAGE("The rest of your team gained EXP. Points thanks to the Exp. Share!");
    } THEN {
        if (item == ITEM_EXP_SHARE)
            EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WYNAUT].growthRate][40]);
        else
            EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WYNAUT].growthRate][40]); // Battle Settings: Experience
            //EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WYNAUT].growthRate][40]); // Battle Settings: Experience
    }
}

#endif // I_EXP_SHARE_ITEM

WILD_BATTLE_TEST("Points Messages: Gains Exp With Party")
{
    u32 bigEV = 0, item = 0, option = 0;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXPERIENCE,BATTLE_OPTION_EXPERIENCE_PARTY); // Battle Settings: Experience

    for (u32 j = 0; j < BATTLE_OPTION_POINTS_MESSAGE_COUNT; j++)
    {
        PARAMETRIZE { bigEV = MAX_PER_STAT_EVS; item = ITEM_NONE; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_POWER_WEIGHT; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_NONE; option = j;}
    }
    GIVEN {
        OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_POINTS_MESSAGES,option);
        PLAYER(SPECIES_WOBBUFFET) { Level(99); HPEV(bigEV); AttackEV(bigEV); DefenseEV(6); Item(item); }
        PLAYER(SPECIES_WOBBUFFET) { Level(99); HPEV(bigEV); AttackEV(bigEV); DefenseEV(6); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");

        if (option == BATTLE_OPTION_POINTS_MESSAGES_ON)
        {
            if (bigEV == MAX_PER_STAT_EVS)
                MESSAGE("Wobbuffet gained 3 Exp. Points!");
            else if (item == ITEM_POWER_WEIGHT)
                MESSAGE("Wobbuffet gained 3 Exp. Points and 9 Effort Values!");
            else
                MESSAGE("Wobbuffet gained 3 Exp. Points and 1 Effort Value!");
            MESSAGE("The Pokémon in your party gained experience and effort values!");
        }
        else
        {
            NONE_OF{
                MESSAGE("Wobbuffet gained 3 Exp. Points!");
                MESSAGE("Wobbuffet gained 3 Exp. Points and 9 Effort Values!");
                MESSAGE("Wobbuffet gained 3 Exp. Points and 1 Effort Value!");
                MESSAGE("The Pokémon in your party gained experience and effort values!");
             }
        }
    } THEN {
        EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][99]);

        if (bigEV == MAX_PER_STAT_EVS)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV);
        else if (item == ITEM_POWER_WEIGHT)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP) + 8);
        else
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP));
    }

}

WILD_BATTLE_TEST("Points Messages: Gains Boosted Exp With Party")
{
    u32 bigEV = 0, item = 0, option = 0;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXPERIENCE,BATTLE_OPTION_EXPERIENCE_PARTY); // Battle Settings: Experience

    for (u32 j = 0; j < BATTLE_OPTION_POINTS_MESSAGE_COUNT; j++)
    {
        PARAMETRIZE { bigEV = MAX_PER_STAT_EVS; item = ITEM_NONE; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_POWER_WEIGHT; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_NONE; option = j;}
    }

    GIVEN {
        OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_POINTS_MESSAGES,option);
        PLAYER(SPECIES_WOBBUFFET) { Level(99); HPEV(bigEV); AttackEV(bigEV); DefenseEV(6); OTName("Test"); Item(item); }
        PLAYER(SPECIES_WOBBUFFET) { Level(99); HPEV(bigEV); AttackEV(bigEV); DefenseEV(6); OTName("Test"); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");

        if (option == BATTLE_OPTION_POINTS_MESSAGES_ON)
        {
            if (bigEV == MAX_PER_STAT_EVS)
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points!");
            else if (item == ITEM_POWER_WEIGHT)
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points and 9 Effort Values!");
            else
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points and 1 Effort Value!");
            MESSAGE("The Pokémon in your party gained experience and effort values!");
        }
        else
        {
            NONE_OF{
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points!");
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points and 9 Effort Values!");
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points and 1 Effort Value!");
                MESSAGE("The Pokémon in your party gained experience and effort values!");
             }
        }
    } THEN {
        EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][99]);

        if (bigEV == MAX_PER_STAT_EVS)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV);
        else if (item == ITEM_POWER_WEIGHT)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP) + 8);
        else
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP));
    }

}

WILD_BATTLE_TEST("Points Messages: Gains EVs With Party")
{
    u32 bigEV = 0, item = 0, option = 0;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXPERIENCE,BATTLE_OPTION_EXPERIENCE_PARTY); // Battle Settings: Experience

    for (u32 j = 0; j < BATTLE_OPTION_POINTS_MESSAGE_COUNT; j++)
    {
        PARAMETRIZE { bigEV = MAX_PER_STAT_EVS; item = ITEM_NONE; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_POWER_WEIGHT; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_NONE; option = j;}
    }

    GIVEN {
        OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_POINTS_MESSAGES,option);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); HPEV(bigEV); AttackEV(bigEV); DefenseEV(6); Item(item); }
        PLAYER(SPECIES_WYNAUT) { Level(100); HPEV(bigEV); AttackEV(bigEV); DefenseEV(6); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");

        if (option == BATTLE_OPTION_POINTS_MESSAGES_ON)
        {
            if (item == ITEM_POWER_WEIGHT)
                MESSAGE("Wobbuffet gained 9 Effort Values!");
            else if (bigEV != MAX_PER_STAT_EVS)
            {
                MESSAGE("Wobbuffet gained 1 Effort Value!");
                MESSAGE("The Pokémon in your party gained experience and effort values!");
            }
        }
        else
        {
            NONE_OF{
                MESSAGE("Wobbuffet gained 9 Effort Values!");
                MESSAGE("Wobbuffet gained 1 Effort Value!");
                MESSAGE("The Pokémon in your party gained experience and effort values!");
             }
        }
    } THEN {
        if (bigEV == MAX_PER_STAT_EVS)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV);
        else if (item == ITEM_POWER_WEIGHT)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP) + 8);
        else
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP));
    }

}

WILD_BATTLE_TEST("Points Messages: No message when winning through suicide attacks")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXPERIENCE,BATTLE_OPTION_EXPERIENCE_PARTY); // Battle Settings: Experience
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_POINTS_MESSAGES,BATTLE_OPTION_POINTS_MESSAGES_ON);

    GIVEN {
        PLAYER(SPECIES_LOPUNNY) { Level(40);}
        PLAYER(SPECIES_JYNX) { Level(100); HPEV(252); AttackEV(252); DefenseEV(6);}
        OPPONENT(SPECIES_MEW) { Level(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_FINAL_GAMBIT); }
    } SCENE {
        MESSAGE("Lopunny used Final Gambit!");
        MESSAGE("The wild Mew fainted!");

        NONE_OF{
            MESSAGE("The Pokémon in your party\ngained experience and effort values!");
        }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), 0);
    }

}

WILD_BATTLE_TEST("Points Messages: Gains Exp Without Party")
{
    u32 bigEV = 0, item = 0, option = 0;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXPERIENCE,BATTLE_OPTION_EXPERIENCE_PARTY); // Battle Settings: Experience

    for (u32 j = 0; j < BATTLE_OPTION_POINTS_MESSAGE_COUNT; j++)
    {
        PARAMETRIZE { bigEV = MAX_PER_STAT_EVS; item = ITEM_NONE; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_POWER_WEIGHT; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_NONE; option = j;}
    }
    GIVEN {
        OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_POINTS_MESSAGES,option);
        PLAYER(SPECIES_WOBBUFFET) { Level(99); HPEV(bigEV); AttackEV(bigEV); DefenseEV(6); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");

        if (option == BATTLE_OPTION_POINTS_MESSAGES_ON)
        {
            if (bigEV == MAX_PER_STAT_EVS)
                MESSAGE("Wobbuffet gained 3 Exp. Points!");
            else if (item == ITEM_POWER_WEIGHT)
                MESSAGE("Wobbuffet gained 3 Exp. Points and 9 Effort Values!");
            else
                MESSAGE("Wobbuffet gained 3 Exp. Points and 1 Effort Value!");
        }
        else
        {
            NONE_OF{
                MESSAGE("Wobbuffet gained 3 Exp. Points!");
                MESSAGE("Wobbuffet gained 3 Exp. Points and 9 Effort Values!");
                MESSAGE("Wobbuffet gained 3 Exp. Points and 1 Effort Value!");
             }
        }
    } THEN {
        EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][99]);

        if (bigEV == MAX_PER_STAT_EVS)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV);
        else if (item == ITEM_POWER_WEIGHT)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP) + 8);
        else
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP));
    }

}

WILD_BATTLE_TEST("Points Messages: Gains Boosted Exp Without Party")
{
    u32 bigEV = 0, item = 0, option = 0;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXPERIENCE,BATTLE_OPTION_EXPERIENCE_PARTY); // Battle Settings: Experience

    for (u32 j = 0; j < BATTLE_OPTION_POINTS_MESSAGE_COUNT; j++)
    {
        PARAMETRIZE { bigEV = MAX_PER_STAT_EVS; item = ITEM_NONE; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_POWER_WEIGHT; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_NONE; option = j;}
    }

    GIVEN {
        OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_POINTS_MESSAGES,option);
        PLAYER(SPECIES_WOBBUFFET) { Level(99); HPEV(bigEV); AttackEV(bigEV); DefenseEV(6); OTName("Test"); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");

        if (option == BATTLE_OPTION_POINTS_MESSAGES_ON)
        {
            if (bigEV == MAX_PER_STAT_EVS)
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points!");
            else if (item == ITEM_POWER_WEIGHT)
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points and 9 Effort Values!");
            else
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points and 1 Effort Value!");
        }
        else
        {
            NONE_OF{
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points!");
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points and 9 Effort Values!");
                MESSAGE("Wobbuffet gained a boosted 4 Exp. Points and 1 Effort Value!");
             }
        }
    } THEN {
        EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][99]);

        if (bigEV == MAX_PER_STAT_EVS)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV);
        else if (item == ITEM_POWER_WEIGHT)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP) + 8);
        else
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP));
    }

}

WILD_BATTLE_TEST("Points Messages: Gains EVs Without Party")
{
    u32 bigEV = 0, item = 0, option = 0;
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXPERIENCE,BATTLE_OPTION_EXPERIENCE_PARTY); // Battle Settings: Experience

    for (u32 j = 0; j < BATTLE_OPTION_POINTS_MESSAGE_COUNT; j++)
    {
        PARAMETRIZE { bigEV = MAX_PER_STAT_EVS; item = ITEM_NONE; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_POWER_WEIGHT; option = j;}
        PARAMETRIZE { bigEV = 25; item = ITEM_NONE; option = j;}
    }

    GIVEN {
        OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_POINTS_MESSAGES,option);
        PLAYER(SPECIES_WOBBUFFET) { Level(100); HPEV(bigEV); AttackEV(bigEV); DefenseEV(6); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");

        if (option == BATTLE_OPTION_POINTS_MESSAGES_ON)
        {
            if (item == ITEM_POWER_WEIGHT)
                MESSAGE("Wobbuffet gained 9 Effort Values!");
            else if (bigEV != MAX_PER_STAT_EVS)
                MESSAGE("Wobbuffet gained 1 Effort Value!");
        }
        else
        {
            NONE_OF{
                MESSAGE("Wobbuffet gained 9 Effort Values!");
                MESSAGE("Wobbuffet gained 1 Effort Value!");
             }
        }
    } THEN {
        if (bigEV == MAX_PER_STAT_EVS)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV);
        else if (item == ITEM_POWER_WEIGHT)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP) + 8);
        else
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), bigEV + (gSpeciesInfo[SPECIES_CATERPIE].evYield_HP));
    }
}

AI_DOUBLE_BATTLE_TEST("Both player Pokemon gain experience in double battles")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(99); }
        PLAYER(SPECIES_DITTO) { Level(1); }
        OPPONENT(SPECIES_BRELOOM) { Moves(MOVE_MEMENTO); }
        OPPONENT(SPECIES_BRELOOM) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { }
    } THEN {
        EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP) > gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][99]);
        EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_LEVEL) > 1);
    }
}

AI_TWO_VS_ONE_BATTLE_TEST("Partner Pokemon do not gain experience")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    GIVEN {
        PLAYER(SPECIES_METAPOD) { Level(1); }
        PARTNER(SPECIES_DITTO) { Level(1); }
        OPPONENT(SPECIES_BRELOOM) { Moves(MOVE_MEMENTO); }
        OPPONENT(SPECIES_BRELOOM) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { }
    } THEN {
        EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 1);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PARTNER][0], MON_DATA_LEVEL), 1);
    }
}

AI_ONE_VS_TWO_BATTLE_TEST("Both opponent's Pokemon give experience in battle against two opponents")
{
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_PLAYER_LEVEL,BATTLE_OPTION_LEVEL_NO_CAP); // Battle Settings: Level
    OptionsMenu_SetSavedOptions(BATTLE_SETTINGS,BATTLE_OPTIONS_EXP_MULTIPLIER,BATTLE_OPTION_MULTIPLIER_1); // Battle Settings: Exp Multiplier
    u32 expectedXp = 1; // level 1 xp
    expectedXp += gSpeciesInfo[SPECIES_WYNAUT].expYield * 100 / 7 * (1 + 99 / 5); // level (100) * scaling multipler (1 / 7) * (1 + leveldiff / 5)
    expectedXp += gSpeciesInfo[SPECIES_WOBBUFFET].expYield * 100 / 7 * (1 + 76 / 5); // Because the first experience levels up Metapod to lv24, the level difference is different here
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_UNEVOLVED_EXP_MULTIPLIER, GEN_3);
        PLAYER(SPECIES_METAPOD) { Level(1); Speed(3); }
        PLAYER(SPECIES_WOBBUFFET) { Level(100); Speed(3); }
        OPPONENT_B(SPECIES_WYNAUT) { Moves(MOVE_MEMENTO); Speed(2); }
        OPPONENT_B(SPECIES_WYNAUT) { Moves(MOVE_CELEBRATE); Speed(1); }
        OPPONENT_A(SPECIES_WOBBUFFET) { Moves(MOVE_MEMENTO); Speed(1); }
        OPPONENT_A(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); Speed(1); }
    } WHEN {
        TURN { }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), expectedXp);
    }
}

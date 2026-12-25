#include "global.h"
#include "battle.h"
#include "fake_rtc.h"
#include "fishing.h"
#include "pokevial.h"
#include "ui_pokedex.h"
#include "daycare.h"
#include "constants/trainers.h"
#include "constants/story_jump.h"
#include "battle_anim.h"
#include "tv.h"
#include "field_effect.h"
#include "gpu_regs.h"
#include "buzzr.h"
#include "script_menu.h"
#include "battle_setup.h"
#include "story_jump.h"
#include "constants/moves.h"
#include "constants/abilities.h"
#include "pokedex.h"
#include "event_object_movement.h"
#include "event_data.h"
#include "fieldmap.h"
#include "item.h"
#include "malloc.h"
#include "mazegen.h"
#include "quests.h"
#include "money.h"
#include "party_menu.h"
#include "string_util.h"
#include "quest_logic.h"
#include "hidden_grotto.h"
#include "overworld.h"
#include "random.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/party_menu.h"
#include "constants/map_groups.h"
#include "constants/sound.h"
#include "field_control_avatar.h"
#include "battle_main.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "strings.h"
#include "constants/region_map_sections.h"
#include "wild_encounter.h"
#include "region_map.h"
#include "battle_main.h"
#include "quest_strings.h"
#include "quest_logic.h"
#include "battle_util.h"
#include "pokemon.h"
#include "options_visual.h"
#include "field_specials.h"
#include "fly_encounter.h"
#include "battle_scripts.h"
#include "quests.h"
#include "options_battle.h"
#include "constants/trainer_types.h"
#include "constants/songs.h"
#include "constants/ui_map_system.h"
#include "pokemon_summary_screen.h"
#include "pokemon_storage_system.h"
#include "event_scripts.h"

const struct TrainerMon Quest_Generic_GetMonFromTrainer(enum ResidoTrainerIds trainer,u32 index, const struct Trainer *trainers, u32 rows)
{
    enum DifficultyLevel difficulty = GetCurrentDifficultyLevel();
    return trainers[difficulty * rows + trainer].party[index];
}

u32 Quest_Generic_GetIndexForMonTrainer(enum ResidoTrainerIds trainer, u32 index, const struct Trainer *trainers, u32 rows)
{
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainer,index,trainers,rows);
    enum Species species = mon.species;

    for (u32 partyIndex = 0; partyIndex < PARTY_SIZE; partyIndex++)
    {
        if (species != SPECIES_NONE)
            break;

        index = partyIndex;

        const struct TrainerMon mon2 = Quest_Generic_GetMonFromTrainer(trainer,partyIndex,trainers,rows);
        species = mon2.species;
    }
    return index;
}

void Quest_Generic_LoadTrainersMonToOWVar(enum ResidoTrainerIds trainer, u32 index, u32 var,const struct Trainer *trainers, u32 rows)
{
    index = Quest_Generic_GetIndexForMonTrainer(trainer,index,trainers,rows);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainer,index,trainers,rows);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    u32 female = (mon.gender == MON_FEMALE) ? OBJ_EVENT_MON_FEMALE : 0;
    u32 shiny = (mon.isShiny == TRUE) ? OBJ_EVENT_MON_SHINY: 0;

    VarSet(var,(OBJ_EVENT_MON + species + female + shiny));
}

void DebugQuest_EvolveMon(u32 old, u32 species)
{
    struct Pokemon *mon = NULL;
    u32 zero = 0;

    if (gSpecialVar_0x8004 == PC_MON_CHOSEN)
        BoxMonAtToMon(gSpecialVar_MonBoxId,gSpecialVar_MonBoxPos, mon);
    else
        mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];

    SetMonData(mon, MON_DATA_SPECIES, &species);
    SetMonData(mon, MON_DATA_EVOLUTION_TRACKER, &zero);
    CalculateMonStats(mon);
    EvolutionRenameMon(mon, old, species);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_SEEN);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
    IncrementGameStat(GAME_STAT_EVOLVED_POKEMON);
}

static bool8 DebugQuest_MarkSpeciesForDeletion(u32 species)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != species)
            continue;
        gSpecialVar_0x8004 = i;
        return TRUE;
    }

    for (u32 boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (u32 boxPosition = 0; boxPosition < IN_BOX_COUNT; boxPosition++)
        {
            if (GetBoxMonDataAt(boxId, boxPosition, MON_DATA_SPECIES) != species)
                continue;

            gSpecialVar_0x8004 = PC_MON_CHOSEN;
            gSpecialVar_MonBoxId = boxId;
            gSpecialVar_MonBoxPos = boxPosition;
            return TRUE;
        }
    }

    return FALSE;
}

enum Species GetHighestLevelMonFromNPC(enum ResidoTrainerIds trainer, const struct Trainer *trainers, u32 rows)
{
    u32 level = 0;
    enum Species species = SPECIES_NONE;

    for (u32 partyIndex = 0; partyIndex < PARTY_SIZE; partyIndex++)
    {
        const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainer,partyIndex,trainers,rows);

        enum Species newSpecies = mon.species;
        if (newSpecies == SPECIES_NONE)
            continue;

        u32 newLevel = mon.lvl;
        if (newLevel >= level)
        {
            level = newLevel;
            species = newSpecies;
        }
    }

    return species;
}

bool32 HasPlayerJoinedThe_Tide(void)
{
    return (FlagGet(FLAG_TIMELINE_TRUE));
}

void Script_HasPlayerJoinedThe_Tide(void)
{
    gSpecialVar_Result = HasPlayerJoinedThe_Tide();
}

u32 GetCurrentMap(void)
{
    u32 currentMapGroup = gSaveBlock1Ptr->location.mapGroup;
    u32 currentMapNum = gSaveBlock1Ptr->location.mapNum;

    return (currentMapNum | (currentMapGroup << 8));
}

u16 Quest_Generic_CountRemainingSubquests(u16 relevantQuest)
{
    u32 totalSubquests = sSideQuests[relevantQuest].numSubquests;
    u32 completed = 0;

    for (u32 currentSubQuest = 0; currentSubQuest < totalSubquests; currentSubQuest++)
        if (QuestMenu_GetSetSubquestState(relevantQuest, FLAG_GET_COMPLETED, currentSubQuest))
            completed++;

    return (totalSubquests - completed);
}

u32 Quest_Generic_CountAndBufferRemainingSubquests(u16 relevantQuest)
{
    u32 numRemainingQuests = Quest_Generic_CountRemainingSubquests(relevantQuest);

    gSpecialVar_Result = numRemainingQuests;
    ConvertIntToDecimalStringN(gStringVar1, numRemainingQuests, STR_CONV_MODE_LEFT_ALIGN, 2);
    return numRemainingQuests;
}

static void Quest_Generic_CountRemainingSubquestsTryProgressReward(enum QuestIdList questId)
{
    if (Quest_Generic_CountAndBufferRemainingSubquests(questId) != 0)
        return;

    QuestMenu_ScriptSetReward(questId);
}

void Quest_Generic_CompleteSubquests(u16 relevantQuest)
{
    u16 totalNumSubquests = sSideQuests[relevantQuest].numSubquests;
    u8 currentSubQuest;

    for (currentSubQuest = 0; currentSubQuest < totalNumSubquests; currentSubQuest++)
    {
        QuestMenu_GetSetSubquestState(relevantQuest, FLAG_SET_COMPLETED, currentSubQuest);
    }
}

void Quest_Generic_MakeQuestRewardIfSubquestsComplete(u32 relevantQuest)
{
    u32 totalNumSubquests = sSideQuests[relevantQuest].numSubquests;
    u32 currentSubQuest;

    for (currentSubQuest = 0; currentSubQuest < totalNumSubquests; currentSubQuest++)
        if (!QuestMenu_GetSetSubquestState(relevantQuest, FLAG_GET_COMPLETED, currentSubQuest))
            return;

    QuestMenu_ScriptSetReward(relevantQuest);
}

void SetVariableBit(u32 varConst, u32 bit, bool32 bitValue)
{
    u32 var = VarGet(varConst);

    if (bitValue)
        var |= (1 << bit);
    else
        var &= ~(1 << bit);

    VarSet(varConst,var);
}

bool8 GetVariableBit(u32 varConst, u32 bit)
{
    u32 var = VarGet(varConst);
    return (var >> bit) & 1;
}

// ***********************************************************************
// Quest: Kitchen Volunteering
// ***********************************************************************

void KitchenvolunteeringFunc_GeneratePantryItem(void);
static void KitchenvolunteeringFunc_CompleteSubquest(void);
void KitchenvolunteeringFunc_CheckProgressAndSetReward(void);
void KitchenvolunteeringFunc_ChooseRandomPantryItem(void);
static void KitchenvolunteeringFunc_RestoreChosenPantryItem(void);
static void KitchenvolunteeringFunc_HidePantryItems(void);

bool32 KitchenvolunteeringFunc_IsMapLayoutIdForPantryMaze(int mapLayoutId)
{
    return (mapLayoutId == Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_CAPHE_CITY_PANTRY_MAZE), MAP_NUM(MAP_CAPHE_CITY_PANTRY_MAZE))->mapLayoutId);
}

void Quest_Kitchenvolunteering_CreatePantryMaze(void)
{
    SeedRng(gSaveBlock3Ptr->mazeLayoutSeed);
    GenerateMazeMap(5, 5, &gMazeTemplates[CAVE_STAIRS_TEMPLATE_SET]);
    KitchenvolunteeringFunc_HidePantryItems();
    KitchenvolunteeringFunc_RestoreChosenPantryItem();
}

void KitchenvolunteeringFunc_GeneratePantryItem(void)
{
    gSpecialVar_0x8000 = ((ITEM_QUEST_KITCHENVOLUNTEERING_A - 1) + VarGet(VAR_LAST_TALKED));
    gSpecialVar_0x8001 = 1;

    KitchenvolunteeringFunc_CompleteSubquest();
}

static void KitchenvolunteeringFunc_CompleteSubquest(void)
{
    u32 item = VarGet(VAR_LAST_TALKED) - 1;

    QuestMenu_GetSetSubquestState(QUEST_KITCHENVOLUNTEERING,FLAG_SET_COMPLETED,(SUB_QUEST_1 + item));
}

void KitchenvolunteeringFunc_CheckProgressAndSetReward(void)
{

    if (!Quest_Kitchenvolunteering_CountRemainingItems())
    {
        QuestMenu_GetSetQuestState(QUEST_KITCHENVOLUNTEERING,FLAG_REMOVE_ACTIVE);
        QuestMenu_GetSetQuestState(QUEST_KITCHENVOLUNTEERING,FLAG_SET_REWARD);
    }
}

u8 Quest_Kitchenvolunteering_CountRemainingItems(void)
{
    u32 subquest;
    u32 numItems = 0;

    for (subquest = 0; subquest < QUEST_KITCHENVOLUNTEERING_SUB_COUNT; subquest++)
    {
        if (!QuestMenu_GetSetSubquestState(QUEST_KITCHENVOLUNTEERING,FLAG_GET_COMPLETED,(SUB_QUEST_1 + subquest)))
            continue;

        FlagSet(FLAG_TEMP_1 + subquest);
        numItems++;
    }
    return (QUEST_KITCHENVOLUNTEERING_SUB_COUNT - numItems);
}

void Quest_Kitchenvolunteering_BufferRandomPantryItemName(void)
{
    CopyItemName(VarGet(VAR_QUEST_KITCHEN_ASSIGNED_ITEMS), gStringVar1);
}

void KitchenvolunteeringFunc_ChooseRandomPantryItem(void)
{
    u32 randomItem = (Random() % (ITEM_QUEST_KITCHENVOLUNTEERING_END - ITEM_QUEST_KITCHENVOLUNTEERING_START) + ITEM_QUEST_KITCHENVOLUNTEERING_START);

    VarSet(VAR_QUEST_KITCHEN_ASSIGNED_ITEMS,randomItem);
    Quest_Kitchenvolunteering_BufferRandomPantryItemName();
}

static void KitchenvolunteeringFunc_RestoreChosenPantryItem(void)
{
    u32 chosenItem = (VarGet(VAR_QUEST_KITCHEN_ASSIGNED_ITEMS));
    u32 itemOffset = chosenItem - ITEM_QUEST_KITCHENVOLUNTEERING_A;

    if (!QuestMenu_GetSetQuestState(QUEST_KITCHENVOLUNTEERING,FLAG_GET_COMPLETED))
        return;

    if (CheckBagHasItem(chosenItem,1))
        return;

    FlagClear(FLAG_TEMP_1 + itemOffset);
}

static void KitchenvolunteeringFunc_HidePantryItems(void)
{
    u32 itemIndex = 0;

    for (itemIndex = 0; itemIndex < QUEST_KITCHENVOLUNTEERING_SUB_COUNT; itemIndex++)
    {
        if (!QuestMenu_GetSetSubquestState(QUEST_KITCHENVOLUNTEERING, FLAG_GET_COMPLETED, itemIndex))
            continue;

        FlagSet(FLAG_TEMP_1 + itemIndex);
    }
}

void Quest_Kitchenvolunteering_BufferNumberOfKitchenItems(void)
{
    u32 count = ITEM_QUEST_KITCHENVOLUNTEERING_END - ITEM_QUEST_KITCHENVOLUNTEERING_START + 1;
    ConvertIntToDecimalStringN(gStringVar3, count, STR_CONV_MODE_LEFT_ALIGN, CountDigits(count));
}

void Quest_Kitchenvolunteering_CheckForDailyItem(void)
{
   enum Item dailyItem = VarGet(VAR_QUEST_KITCHEN_ASSIGNED_ITEMS);
   gSpecialVar_Result = CheckBagHasItem(dailyItem,1);
}

void DebugQuest_KitchenVolunteering(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_KITCHENVOLUNTEERING_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            VarSet(VAR_GYM_1_STATE,MERMEREZA_GYM_QUEST_COMPLETE_1);
            QuestMenu_SetupQuestState(QUEST_RESTAURANTEXPANSION1,STATE_QUEST_RESTAURANTEXPANSION1_COMPLETE);
            QuestMenu_SetupQuestState(QUEST_RESTAURANTEXPANSION2,STATE_QUEST_RESTAURANTEXPANSION2_COMPLETE);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_KITCHENVOLUNTEERING);
            GenerateMazeLayoutSeed();
            AddBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_KEY,1);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_ITEM_A_COLLECTED:
            AddBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_A,1);
            QuestMenu_GetSetSubquestState(QUEST_KITCHENVOLUNTEERING, FLAG_SET_COMPLETED, SUB_QUEST_1);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_ITEM_B_COLLECTED:
            AddBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_B,1);
            QuestMenu_GetSetSubquestState(QUEST_KITCHENVOLUNTEERING, FLAG_SET_COMPLETED, SUB_QUEST_2);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_ITEM_C_COLLECTED:
            AddBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_C,1);
            QuestMenu_GetSetSubquestState(QUEST_KITCHENVOLUNTEERING, FLAG_SET_COMPLETED, SUB_QUEST_3);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_ITEM_D_COLLECTED:
            AddBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_D,1);
            QuestMenu_GetSetSubquestState(QUEST_KITCHENVOLUNTEERING, FLAG_SET_COMPLETED, SUB_QUEST_4);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_ITEM_E_COLLECTED:
            AddBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_E,1);
            QuestMenu_GetSetSubquestState(QUEST_KITCHENVOLUNTEERING, FLAG_SET_COMPLETED, SUB_QUEST_5);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_REWARD:
            QuestMenu_ScriptSetReward(QUEST_KITCHENVOLUNTEERING);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_COMPLETE:
            FlagSet(FLAG_DAILY_QUEST_KITCHENVOLUNTEERING);
            RandomlyBoostPartyMemberFriendship();
            RemoveBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_KEY,1);
            RemoveBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_A,1);
            RemoveBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_B,1);
            RemoveBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_C,1);
            RemoveBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_D,1);
            RemoveBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_E,1);
            QuestMenu_ScriptSetComplete(QUEST_KITCHENVOLUNTEERING);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_RESET_DAY:
            FlagClear(FLAG_DAILY_QUEST_KITCHENVOLUNTEERING);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_START_DAILY:
            GenerateMazeLayoutSeed();
            AddBagItem(ITEM_QUEST_KITCHENVOLUNTEERING_KEY,1);
            break;
        case STATE_QUEST_KITCHENVOLUNTEERING_FINISH_DAILY:
            FlagSet(FLAG_DAILY_QUEST_KITCHENVOLUNTEERING);
            RandomlyBoostPartyMemberFriendship();
            break;
    }
}

// ***********************************************************************
// Quest: Rock Collector
// ***********************************************************************

static const u16 questStoneLUT[QUEST_ROCKCOLLECTOR_SUB_COUNT] =
{
    [SUB_QUEST_1] = ITEM_QUEST_ROCKCOLLECTOR_NEED_1,
    [SUB_QUEST_2] = ITEM_QUEST_ROCKCOLLECTOR_NEED_2,
    [SUB_QUEST_3] = ITEM_QUEST_ROCKCOLLECTOR_NEED_3,
    [SUB_QUEST_4] = ITEM_QUEST_ROCKCOLLECTOR_NEED_4,
    [SUB_QUEST_5] = ITEM_QUEST_ROCKCOLLECTOR_NEED_5,
};

void DebugQuest_RockCollector(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_ROCKCOLLECTOR_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_ROCKCOLLECTOR_STARTED:
            QuestMenu_SetupQuestState(QUEST_BETWEENASTONEANDAHARDPLACE,STATE_QUEST_BETWEENASTONEANDAHARDPLACE_COMPLETE);
            QuestMenu_ScriptSetActive(QUEST_ROCKCOLLECTOR);
            AddBagItem(ITEM_QUEST_ROCKCOLLECTOR_KIT,1);
            AddBagItem(ITEM_QUEST_ROCKCOLLECTOR_NEED_1,1);
            AddBagItem(ITEM_QUEST_ROCKCOLLECTOR_NEED_2,1);
            AddBagItem(ITEM_QUEST_ROCKCOLLECTOR_NEED_3,1);
            AddBagItem(ITEM_QUEST_ROCKCOLLECTOR_NEED_4,1);
            AddBagItem(ITEM_QUEST_ROCKCOLLECTOR_NEED_5,1);
            break;
        case STATE_QUEST_ROCKCOLLECTOR_REWARD:
            for (u32 stoneIndex = 0; stoneIndex < QUEST_ROCKCOLLECTOR_SUB_COUNT; stoneIndex++)
            {
                QuestMenu_GetSetSubquestState(QUEST_ROCKCOLLECTOR, FLAG_SET_COMPLETED, stoneIndex);
                RemoveBagItem(questStoneLUT[stoneIndex],1);
            }
            QuestMenu_ScriptSetReward(QUEST_ROCKCOLLECTOR);
            break;
        default:
        case STATE_QUEST_ROCKCOLLECTOR_COMPLETE:
            AddBagItem(ITEM_QUEST_ROCKCOLLECTOR_REWARD,1);
            QuestMenu_ScriptSetComplete(QUEST_ROCKCOLLECTOR);
            break;
    }
}

void Quest_RockCollector_ComposeList(void)
{
    u32 pendingStones[QUEST_ROCKCOLLECTOR_SUB_COUNT];
    u32 pendingCount = 0;

    for (u32 stoneIndex = 0; stoneIndex < QUEST_ROCKCOLLECTOR_SUB_COUNT; stoneIndex++)
    {
        if (QuestMenu_GetSetSubquestState(QUEST_ROCKCOLLECTOR, FLAG_GET_COMPLETED, stoneIndex))
            continue;

        pendingStones[pendingCount] = questStoneLUT[stoneIndex];
        pendingCount++;
    }

    StringCopy(gStringVar2, COMPOUND_STRING(""));

    for (u32 stoneIndex = 0; stoneIndex < pendingCount; stoneIndex++)
    {
        CopyItemName(pendingStones[stoneIndex], gStringVar4);
        StringAppend(gStringVar2, gStringVar4);

        if (pendingCount <= 1)
            continue;

        if (stoneIndex == (pendingCount - 2))
        {
            if (pendingCount == 2)
            {
                StringAppend(gStringVar2, COMPOUND_STRING(" & "));
            }
            else
            {
                StringAppend(gStringVar2, COMPOUND_STRING(", & "));
            }
        }
        else if (stoneIndex < (pendingCount - 2))
        {
            StringAppend(gStringVar2, COMPOUND_STRING(", "));
        }
    }
}

void Script_Quest_Rockcollector_CountRemainingSubquests(void)
{
    gSpecialVar_Result = Quest_Generic_CountAndBufferRemainingSubquests(QUEST_ROCKCOLLECTOR);
}

void Quest_Rockcollector_GenerateList(void)
{
    for (u32 stoneIndex = 0; stoneIndex < QUEST_ROCKCOLLECTOR_SUB_COUNT; stoneIndex++)
    {
        if (QuestMenu_GetSetSubquestState(QUEST_ROCKCOLLECTOR, FLAG_GET_COMPLETED, stoneIndex))
            continue;

        u32 stone = questStoneLUT[stoneIndex];
        if (!CheckBagHasItem(stone, 1))
            continue;

        u8 *nameBuffer = Alloc(100);
        StringExpandPlaceholders(nameBuffer, GetItemName(stone));

        struct ListMenuItem item;
        item.name = nameBuffer;
        item.id = stoneIndex;

        MultichoiceDynamic_PushElement(item);
    }
}

static u32 Quest_Rockcollector_CountNumberOfStonesToAsk(void)
{
    u32 numStones = 0;

    for (u32 stoneIndex = 0; stoneIndex < QUEST_ROCKCOLLECTOR_SUB_COUNT; stoneIndex++)
    {
        if (QuestMenu_GetSetSubquestState(QUEST_ROCKCOLLECTOR, FLAG_GET_COMPLETED, stoneIndex))
            continue;

        u32 stone = questStoneLUT[stoneIndex];
        if (!CheckBagHasItem(stone,1))
            continue;

        numStones++;
    }

    return numStones;
}

void Script_Quest_Rockcollector_CountNumberOfStonesToAsk(void)
{
    gSpecialVar_Result = Quest_Rockcollector_CountNumberOfStonesToAsk();
}

// ***********************************************************************
// Quest: Ultra Wormhole Research
// ***********************************************************************

/*
#define BEAST  0
#define TOTEM  1
#define NUM_TOTEM_MON (QUEST_ULTRAWORMHOLERESEARCH_SUB_COUNT)

static const u32 TOTEM_POKEMON_LIST[NUM_TOTEM_MON][9]=
{
    {MAP_ROUTE5, TOTEM_POKEMON_0, ITEM_LEFTOVERS, 3, 6, 5, 2, 1, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 1)},
    {MAP_ROUTE98, TOTEM_POKEMON_1, ITEM_LEFTOVERS, 0, 4, 2, 6, 5, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 2)},
    {MAP_NONGYU_BRIDGE, TOTEM_POKEMON_2, ITEM_LEFTOVERS, 5, 2, 3, 1, 0, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 3)},
    {MAP_ROUTE_D, TOTEM_POKEMON_3, ITEM_LEFTOVERS, 1, 5, 6, 4, 2, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 4)},
    {MAP_ROUTE6, TOTEM_POKEMON_4, ITEM_LEFTOVERS, 6, 3, 1, 0, 4, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 5)},
    {MAP_ROUTE2, TOTEM_POKEMON_5, ITEM_LEFTOVERS, 2, 0, 4, 5, 6, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 6)},
    {MAP_ROUTE100, TOTEM_POKEMON_6, ITEM_LEFTOVERS, 6, 2, 1, 3, 5, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 7)},
    {MAP_ROUTE13, TOTEM_POKEMON_7, ITEM_LEFTOVERS, 4, 3, 0, 6, 1, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 8)},
    {MAP_ROUTE9, TOTEM_POKEMON_8, ITEM_LEFTOVERS, 1, 4, 6, 2, 3, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 9)},
    {MAP_ROUTE9, TOTEM_POKEMON_9, ITEM_LEFTOVERS, 1, 4, 6, 2, 3, (FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 9)},
};


static const u32 ULTRA_BEAST_LIST[QUEST_ULTRAWORMHOLERESEARCH_SUB_COUNT][9]=
{
    {MAP_ULTRA_PALDEA,SPECIES_POIPOLE,ITEM_BEAST_BALL,3,1,6,5,0},
    {MAP_ULTRA_UNOVA,SPECIES_PHEROMOSA,ITEM_BEAST_BALL,6,4,0,5,2},
    {MAP_ULTRA_ORRE,SPECIES_GUZZLORD,ITEM_BEAST_BALL,1,2,5,4,6},
    {MAP_ULTRA_SINNOH,SPECIES_BLACEPHALON,ITEM_BEAST_BALL,0,3,6,2,1},
    {MAP_ULTRA_HOENN,SPECIES_CELESTEELA,ITEM_BEAST_BALL,2,4,1,6,5},
    {MAP_ULTRA_ALOLA,SPECIES_BUZZWOLE,ITEM_BEAST_BALL,3,0,2,6,1},
    {MAP_ULTRA_KALOS,SPECIES_STAKATAKA,ITEM_BEAST_BALL,0,4,4,1,6},
    {MAP_ULTRA_JOHTO,SPECIES_NIHILEGO,ITEM_BEAST_BALL,5,3,2,0,1},
    {MAP_ULTRA_GALAR,SPECIES_KARTANA,ITEM_BEAST_BALL,1,6,5,0,4},
    {MAP_ULTRA_KANTO,SPECIES_XURKITREE,ITEM_BEAST_BALL,6,3,0,4,2},
};

bool8 Quest_Ultrawormholeresearch_ShouldTotemNotSpawn(void) {
    u16 totemFlag = FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 1;
    u8 i;

    if (!QuestMenu_GetSetQuestState(QUEST_ULTRAWORMHOLERESEARCH, FLAG_GET_ACTIVE)) {
        return TRUE;
    }

    for (i = 0; i < NUM_TOTEM_MON; i++) {
        if (TOTEM_POKEMON_LIST[i][0] == GetCurrentMap() && FlagGet(totemFlag + i)) {
            return TRUE;
        }
    }

    return FALSE;
}

void Quest_Ultrawormholeresearch_PlayTotemCry(void) {
    u8 i;

    for (i = 0; i < NUM_TOTEM_MON ; i++) {
        if (TOTEM_POKEMON_LIST[i][0] == GetCurrentMap()) {
            PlayCry_Script(TOTEM_POKEMON_LIST[i][1], CRY_MODE_ENCOUNTER);
            break;
        }
    }
}

void Quest_Ultrawormholeresearch_SetTotemBoost(u8 type, u8 i) {
    const u32* boostList;
    u8 j;

    if (type == TOTEM) {
        boostList = &TOTEM_POKEMON_LIST[i][2];
    } else if (type == BEAST) {
        boostList = &ULTRA_BEAST_LIST[i][2];
    } else {
        return;
    }

    gSpecialVar_0x8000 = B_POSITION_OPPONENT_LEFT;
    for (j = 0; j < 5; j++) {
        *(&gSpecialVar_0x8001 + j) = boostList[j];
    }
}

void Quest_Ultrawormholeresearch_SetTotemBattle(void) {
    u16 totemMon, totemHeldItem;
    u8 i;
    u32 mapId = GetCurrentMap();

    for (i = 0; i < NUM_TOTEM_MON; i++) {
        if (TOTEM_POKEMON_LIST[i][0] == mapId) {
            totemMon = TOTEM_POKEMON_LIST[i][1];
            totemHeldItem = TOTEM_POKEMON_LIST[i][2];

            CreateScriptedWildMon(totemMon, 100, totemHeldItem);
            Quest_Ultrawormholeresearch_SetTotemBoost(TOTEM, i);
            return;
        }
    }
}

void Quest_Ultrawormholeresearch_SetDefeatedTotemFlag(void) {
    u8 i;
    u16 totemFlag = FLAG_QUEST_ULTRAWORMHOLE_FIRST_TOTEM + 1;
    u32 mapId = GetCurrentMap();

    for (i = 0; i < NUM_TOTEM_MON; i++) {
        if (TOTEM_POKEMON_LIST[i][0] == mapId) {
            FlagSet(totemFlag + i);
            return;
        }
    }
}

u32 Quest_Ultrawormholeresearch_BufferTotemPokemonName(void){
    u8 i;

    for (i = 0; i < NUM_TOTEM_MON; i++) {
        if (TOTEM_POKEMON_LIST[i][0] == GetCurrentMap()) {
            return TOTEM_POKEMON_LIST[i][1];
        }
    }
    return 0;
}

void Quest_Ultrawormholeresearch_PlayUltraBeastCry(void) {
    u8 i;

    for (i = 0; i < QUEST_ULTRAWORMHOLERESEARCH_SUB_COUNT; i++) {
        if (ULTRA_BEAST_LIST[i][0] == GetCurrentMap()) {
            PlayCry_Script(ULTRA_BEAST_LIST[i][1], CRY_MODE_ENCOUNTER);
            break;
        }
    }
}

void Quest_Ultrawormholeresearch_SetUltraBeastBattle(void){
    u16 ultraBeastMon, ultraBeastHeldItem;
    u8 i;

    for (i = 0; i < QUEST_ULTRAWORMHOLERESEARCH_SUB_COUNT; i++) {
        if (ULTRA_BEAST_LIST[i][0] == GetCurrentMap()) {

            ultraBeastMon = ULTRA_BEAST_LIST[i][1];
            ultraBeastHeldItem = ULTRA_BEAST_LIST[i][2];

            CreateScriptedWildMon(ultraBeastMon,100,ultraBeastHeldItem);
            Quest_Ultrawormholeresearch_SetTotemBoost(BEAST,i);
            break;
        }
    }
}

u32 Quest_Ultrawormholeresearch_BufferUltraBeastPokemonName(void){
    u8 i;

    for (i = 0; i < QUEST_ULTRAWORMHOLERESEARCH_SUB_COUNT; i++) {
        if (ULTRA_BEAST_LIST[i][0] == GetCurrentMap()) {
            return ULTRA_BEAST_LIST[i][1];
        }
    }
    return 0;
}

void Quest_Ultrawormholeresearch_SetSubquestForUltraBeast(void){
    u8 i;

    for (i = 0; i < QUEST_ULTRAWORMHOLERESEARCH_SUB_COUNT; i++) {
        if (ULTRA_BEAST_LIST[i][0] == GetCurrentMap()) {
            QuestMenu_GetSetSubquestState(QUEST_ULTRAWORMHOLERESEARCH,FLAG_SET_COMPLETED,i);
            break;
        }
    }
}

u16 Quest_Ultrawormholeresearch_CountRemainingSubquests(void){
    return Quest_Generic_CountAndBufferRemainingSubquests(QUEST_ULTRAWORMHOLERESEARCH);
}
*/

// ***********************************************************************
// Quest: Taxicabturnaround
// ***********************************************************************

#define SEA 0
#define SKY 1
#define LAND 2

static const u32 TAXICAB_LOCATION_MAP[QUEST_TAXICABTURNAROUND_SUB_COUNT][3]=
{
    {MAP_ZENZU_ISLAND,SUB_QUEST_1,SEA},
    {MAP_QIU_VILLAGE,SUB_QUEST_2,SEA},
    {MAP_HALERBA_CITY,SUB_QUEST_3,SEA},
    {MAP_PETAROSA_BOROUGH,SUB_QUEST_4,SEA},
    {MAP_CRESALTA_VISTA,SUB_QUEST_5,SEA},
    {MAP_HALAI_ISLAND,SUB_QUEST_6,SEA},
    {MAP_IRISINA_TOWN,SUB_QUEST_7,SKY},
    {MAP_MERMEREZA_CITY,SUB_QUEST_8,SKY},
    {MAP_CURENO_PORT,SUB_QUEST_9,SKY},
    {MAP_CUCONU_TOWN,SUB_QUEST_10,SKY},
    {MAP_OROLAND,SUB_QUEST_11,SKY},
    {MAP_TIRABUDIN_PLACE,SUB_QUEST_12,SKY},
    {MAP_ESPULEE_OUTSKIRTS,SUB_QUEST_13,LAND},
    {MAP_CHASILLA,SUB_QUEST_14,LAND},
    {MAP_CAPHE_CITY,SUB_QUEST_15,LAND},
    {MAP_HODOU_CITY,SUB_QUEST_16,LAND},
    {MAP_TORA_TOWN,SUB_QUEST_17,LAND},
    {MAP_PERLACIA_CITY,SUB_QUEST_18,LAND},
    {MAP_GLAVEZ_HILL,SUB_QUEST_19,LAND},
};

u8 Quest_Taxicabturnaround_LookUpCorrespondingSubquest(void){
    u8 i;

    for (i = 0; i < QUEST_TAXICABTURNAROUND_SUB_COUNT; i++) {
        if (TAXICAB_LOCATION_MAP[i][0] == GetCurrentMap()) {
            return i;
        }
    }
    return 99;
}

u8 Quest_Taxicabturnaround_LookUpQuestType(void)
{
    u8 index = Quest_Taxicabturnaround_LookUpCorrespondingSubquest();
    return TAXICAB_LOCATION_MAP[index][2];
}

bool8 Quest_Taxicabturnaround_IsSubquestComplete(void){
    u8 index = Quest_Taxicabturnaround_LookUpCorrespondingSubquest();
    u8 subquest = TAXICAB_LOCATION_MAP[index][1];

    if (QuestMenu_GetSetSubquestState(QUEST_TAXICABTURNAROUND, FLAG_GET_COMPLETED, subquest)){
        return TRUE;
    }else{
        return FALSE;
    }
}

bool8 Quest_Taxicabturnaround_CheckSeaPokemon(void){
    //1.1m and can learn surf
    u32 species = 0, height = 0;
    u32 requiredHeight = 11;
    bool8 doesPokemonMatch = TRUE;

    species = GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004],MON_DATA_SPECIES,NULL);

    height = gSpeciesInfo[species].height;

    if ((!CanLearnTeachableMove(species,MOVE_SURF)) || (height < requiredHeight)){

        doesPokemonMatch = FALSE;
    }

    return doesPokemonMatch;
}

bool8 Quest_Taxicabturnaround_CheckSkyPokemon(void){
    //80 base speed and can learn fly
    u32 species = 0, speed = 0;
    u32 requiredSpeed= 80;
    bool8 doesPokemonMatch = TRUE;

    species = GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004],MON_DATA_SPECIES,NULL);

    speed = gSpeciesInfo[species].baseSpeed;

    if ((!CanLearnTeachableMove(species,MOVE_FLY)) || (speed < requiredSpeed)){

        doesPokemonMatch = FALSE;
    }

    return doesPokemonMatch;
}

bool8 Quest_Taxicabturnaround_CheckLandPokemon(void){
    //32kg and field egg group
    u32 species = 0, weight = 0;
    u32 requiredWeight = 320;
    u32 eggGroup[2] = {0,0};
    bool8 doesPokemonMatch = TRUE;

    species = GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004],MON_DATA_SPECIES,NULL);
    eggGroup[0] = gSpeciesInfo[species].eggGroups[0];
    eggGroup[1] = gSpeciesInfo[species].eggGroups[1];

    weight = gSpeciesInfo[species].weight;

    if (((eggGroup[0] != EGG_GROUP_FIELD) && (eggGroup[1] != EGG_GROUP_FIELD)) || (weight < requiredWeight)){
        doesPokemonMatch = FALSE;
    }

    return doesPokemonMatch;
}

bool8 Quest_Taxicabturnaround_CheckRequiredPokemon(void){
    u8 index = Quest_Taxicabturnaround_LookUpCorrespondingSubquest();
    u8 neededType = TAXICAB_LOCATION_MAP[index][2];

    switch(neededType){
        case SEA:
            return Quest_Taxicabturnaround_CheckSeaPokemon();
        case SKY:
            return Quest_Taxicabturnaround_CheckSkyPokemon();
        case LAND:
            return Quest_Taxicabturnaround_CheckLandPokemon();
        default:
            return FALSE;
    }
}

void Quest_Taxicabturnaround_MarkSubquestComplete(void){
    u32 subquest = 0;
    bool8 foundTaxi = FALSE;
    u8 i;

    for (i = 0; i < QUEST_TAXICABTURNAROUND_SUB_COUNT; i++) {
        if (TAXICAB_LOCATION_MAP[i][0] == GetCurrentMap()) {
            subquest = TAXICAB_LOCATION_MAP[i][1];
            foundTaxi = TRUE;
            break;
        }
    }

    if (foundTaxi) {
        if (!QuestMenu_GetSetSubquestState(QUEST_TAXICABTURNAROUND, FLAG_GET_COMPLETED, subquest)) {
            QuestMenu_GetSetSubquestState(QUEST_TAXICABTURNAROUND, FLAG_SET_COMPLETED, subquest);
        }
    }
}

u16 Quest_Taxicabturnaround_CountRemainingSubquests(void){
    return Quest_Generic_CountAndBufferRemainingSubquests(QUEST_TAXICABTURNAROUND);
}

bool8 Quest_Taxicabturnaround_CheckReadyForNext(void){
    u8 currentSubQuest;
    u8 questType;
    u8 completedLand = 0, completedSky = 0, completedSea = 0;
    u8 requiredComplete = 1;

    for (currentSubQuest = 0; currentSubQuest < QUEST_TAXICABTURNAROUND_SUB_COUNT; currentSubQuest++)
    {
        if (QuestMenu_GetSetSubquestState(QUEST_TAXICABTURNAROUND, FLAG_GET_COMPLETED, currentSubQuest))
        {
            questType = TAXICAB_LOCATION_MAP[currentSubQuest][2];

            switch(questType){
                case LAND: completedLand++;
                           break;
                case SEA: completedSea++;
                          break;
                case SKY: completedSky++;
                          break;
                default: break;
            }
        }
    }

    return (\
            (completedLand > requiredComplete) &&\
            (completedSky > requiredComplete) &&\
            (completedSea > requiredComplete)\
           );
}

// ***********************************************************************
// Quest: Bodega Burnout
// ***********************************************************************

struct BodegaBurnoutInfo
{
    u8 assigningLocalId;
    u32 assignedMap;
    u8 targetLocalId;
    u16 deliveryItem;
    u16 targetMap;
};

static const struct BodegaBurnoutInfo bodegaBurnoutInfo[QUEST_BODEGABURNOUT_SUB_COUNT] =
{
    [SUB_QUEST_1] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_CAPHE,
        .assignedMap = MAP_CAPHE_CITY_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_STRENGTH_H,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_CAPHE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CAPHE,
    },
    [SUB_QUEST_2] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_QIU,
        .assignedMap = MAP_QIU_VILLAGE_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_A,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_QIU,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_QIU,
    },
    [SUB_QUEST_3] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_HALAI,
        .assignedMap = MAP_HALAI_ISLAND_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_B,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_HALAI,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALAI,
    },
    [SUB_QUEST_4] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_OROLAND,
        .assignedMap = MAP_OROLAND_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_CUT_C,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_OROLAND,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_OROLAND,
    },
    [SUB_QUEST_5] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_TORA,
        .assignedMap = MAP_TORA_TOWN_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_STRENGTH_I,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_TORA,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_TORA,
    },
    [SUB_QUEST_6] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_HALERBA,
        .assignedMap = MAP_HALERBA_CITY_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_ROCK_SMASH_F,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_HALERBA,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALERBA,
    },
    [SUB_QUEST_7] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_CRESALTA,
        .assignedMap = MAP_CRESALTA_VISTA_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_WHIRLPOOL_J,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_CRESALTA,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CRESALTA,
    },
    [SUB_QUEST_8] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_IRISINA,
        .assignedMap = MAP_IRISINA_TOWN_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_ROCK_SMASH_G,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_IRISINA,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_IRISINA,
    },
    [SUB_QUEST_9] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_HODOU,
        .assignedMap = MAP_HODOU_CITY_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_CUT_D,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_HODOU,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HODOU,
    },
    [SUB_QUEST_10] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_ZENZU,
        .assignedMap = MAP_ZENZU_ISLAND_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTDELIVERY_CUT_E,
        .deliveryItem = ITEM_QUEST_BODEGABURNOUT_DELIVERY_ZENZU,
        .targetMap = MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_ZENZU,
    },
    [SUB_QUEST_11] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_CUCONU,
        .assignedMap = MAP_CUCONU_TOWN_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTRESCUE_ROCK_SMASH_O,
        .deliveryItem = ITEM_NONE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_CUCONU,
    },
    [SUB_QUEST_12] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_GLAVEZ,
        .assignedMap = MAP_GLAVEZ_HILL_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTRESCUE_CUT_M,
        .deliveryItem = ITEM_NONE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_GLAVEZ,
    },
    [SUB_QUEST_13] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_PERLACIA,
        .assignedMap = MAP_PERLACIA_CITY_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTRESCUE_STRENGTH_Q,
        .deliveryItem = ITEM_NONE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_PERLACIA,
    },
    [SUB_QUEST_14] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_PETAROSA,
        .assignedMap = MAP_PETAROSA_BOROUGH_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTRESCUE_DIVE_N,
        .deliveryItem = ITEM_NONE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_PETAROSA,
    },
    [SUB_QUEST_15] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_ESPULEE,
        .assignedMap = MAP_ESPULEE_OUTSKIRTS_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTRESCUE_K,
        .deliveryItem = ITEM_NONE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_ESPULEE,
    },
    [SUB_QUEST_16] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_TIRABUDIN,
        .assignedMap = MAP_TIRABUDIN_PLACE_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTRESCUE_ROCK_SMASH_P,
        .deliveryItem = ITEM_NONE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_TIRABUDIN,
    },
    [SUB_QUEST_17] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_CHASILLA,
        .assignedMap = MAP_CHASILLA_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTRESCUE_L,
        .deliveryItem = ITEM_NONE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_CHASILLA,
    },
    [SUB_QUEST_18] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_MERMEREZA,
        .assignedMap = MAP_MERMEREZA_CITY_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTRESCUE_WHIRLPOOL_S,
        .deliveryItem = ITEM_NONE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_MERMEREZA,
    },
    [SUB_QUEST_19] =
    {
        .assigningLocalId = LOCALID_POKE_MART_STAFF_CURENO,
        .assignedMap = MAP_CURENO_PORT_POKEMON_CENTER_1F,
        .targetLocalId = LOCALID_BODEGABURNOUTRESCUE_STRENGTH_R,
        .deliveryItem = ITEM_NONE,
        .targetMap = MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_CURENO,
    },
};

static u32 Quest_Bodegaburnout_GetAssignedMap(enum SubQuestDefines subQuestId)
{
    return (bodegaBurnoutInfo[subQuestId].assignedMap);
}
static u16 Quest_Bodegaburnout_GetDeliveryItem(enum SubQuestDefines subQuestId)
{
    return (bodegaBurnoutInfo[subQuestId].deliveryItem);
}
static u32 Quest_Bodegaburnout_GetTargetMap(enum SubQuestDefines subQuestId)
{
    return (bodegaBurnoutInfo[subQuestId].targetMap);
}

void Quest_Bodegaburnout_Complete(void)
{
    for (u32 subQuestIndex = 0; subQuestIndex < 1; subQuestIndex++)
        (QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED, subQuestIndex));
}

static bool8 Quest_Bodegaburnout_IsSubquestDeliveryType(enum SubQuestDefines subQuestId)
{
    return (Quest_Bodegaburnout_GetDeliveryItem(subQuestId) != ITEM_NONE);
}

static bool8 Quest_Bodegaburnout_IsReadyForTakedownQuest(void)
{
    if (QuestMenu_GetSetQuestState(QUEST_WAREHOUSEWARFARE,FLAG_GET_ACTIVE))
        return FALSE;

    u32 count[QUEST_BODEGABURNOUT_TYPE_COUNT] = {0};

    for (u32 subQuestIndex = 0; subQuestIndex < QUEST_BODEGABURNOUT_SUB_COUNT; subQuestIndex++)
    {
        u32 typeIndex;
        if (!QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_GET_COMPLETED, subQuestIndex))
            continue;

        typeIndex = (Quest_Bodegaburnout_IsSubquestDeliveryType(subQuestIndex)) ? QUEST_BODEGABURNOUT_TYPE_DELIVERY : QUEST_BODEGABURNOUT_TYPE_RESCUE;

        count[typeIndex]++;
    }

    if (count[QUEST_BODEGABURNOUT_TYPE_DELIVERY] < NUM_QUEST_BODEGABURNOUT_REQUIRED_SUBQUESTS)
        return FALSE;

    return (count[QUEST_BODEGABURNOUT_TYPE_RESCUE] >= NUM_QUEST_BODEGABURNOUT_REQUIRED_SUBQUESTS);
}

void Script_Quest_Bodegaburnout_IsReadyForTakedownQuest(void)
{
    gSpecialVar_Result = Quest_Bodegaburnout_IsReadyForTakedownQuest();
}

static enum SubQuestDefines Quest_Bodegaburnout_ConvertCurrentLocationToSubquest(void)
{
    u32 mapId = GetCurrentMap();

    for (u32 subQuestIndex = 0; subQuestIndex < QUEST_BODEGABURNOUT_SUB_COUNT; subQuestIndex++)
    {
        DebugPrintf("mapId %d | assigned %d",mapId,Quest_Bodegaburnout_GetAssignedMap(subQuestIndex));
        if (Quest_Bodegaburnout_GetAssignedMap(subQuestIndex) != mapId)
            continue;

        return subQuestIndex;
    }
    return SUB_QUEST_1;
}

static void Quest_Bodegaburnout_BufferDeliveryItemName(enum SubQuestDefines subquestId)
{
    u32 item = Quest_Bodegaburnout_GetDeliveryItem(subquestId);
    StringCopy(gStringVar1,GetItemName(item));
}

void Script_Quest_Bodegaburnout_BufferDeliveryItemName(void)
{
    enum SubQuestDefines subQuestId = Quest_Bodegaburnout_ConvertCurrentLocationToSubquest();
    Quest_Bodegaburnout_BufferDeliveryItemName(subQuestId);
}

void Script_Quest_Bodegaburnout_LoadDeliveryItem(void)
{
    enum SubQuestDefines subQuestId = Quest_Bodegaburnout_ConvertCurrentLocationToSubquest();
    gSpecialVar_0x8000 = Quest_Bodegaburnout_GetDeliveryItem(subQuestId);
    gSpecialVar_0x8001 = 1;
}

static void Quest_Bodegaburnout_BufferTargetLocationName(enum SubQuestDefines subquestId)
{
    u32 map = Quest_Bodegaburnout_GetTargetMap(subquestId);
    GetMapName(gStringVar2,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map),MAP_NUM(map))->regionMapSectionId,0);
}

void Script_Quest_Bodegaburnout_BufferTargetLocationName(void)
{
    enum SubQuestDefines subQuestId = Quest_Bodegaburnout_ConvertCurrentLocationToSubquest();
    Quest_Bodegaburnout_BufferTargetLocationName(subQuestId);
}

u32 Quest_BodegaBurnout_CountRemainingSubquests(void)
{
    return Quest_Generic_CountAndBufferRemainingSubquests(QUEST_BODEGABURNOUT);
}

void Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_BODEGABURNOUT);
}

void Script_Quest_BodegaBurnout_CountRemainingSubquests(void)
{
    gSpecialVar_Result = Quest_BodegaBurnout_CountRemainingSubquests();
}

static bool8 Quest_Bodegaburnout_ShouldShopkeeperExplainQuest(enum SubQuestDefines subQuestId)
{
    if (QuestMenu_GetSetQuestState(QUEST_BODEGABURNOUT,FLAG_GET_ACTIVE) == FALSE)
        return FALSE;

        return (QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_GET_COMPLETED, subQuestId) == FALSE);
}

void Script_Quest_Bodegaburnout_ShouldShopkeeperExplainQuest(void)
{
    enum SubQuestDefines subQuestId = Quest_Bodegaburnout_ConvertCurrentLocationToSubquest();
    gSpecialVar_Result = Quest_Bodegaburnout_ShouldShopkeeperExplainQuest(subQuestId);
}

static enum BodegaBurnoutTypes Quest_Bodegaburnout_GetShopkeeperActiveCode(enum SubQuestDefines subQuestId)
{
    if (Quest_Bodegaburnout_IsSubquestDeliveryType(subQuestId) == FALSE)
        return QUEST_BODEGABURNOUT_TYPE_RESCUE;

    u32 item = Quest_Bodegaburnout_GetDeliveryItem(subQuestId);
    return (CheckBagHasItem(item,1)) ? QUEST_BODEGABURNOUT_TYPE_DELIVERY: QUEST_BODEGABURNOUT_TYPE_DELIVERY_NO_ITEM;
}

void Script_Quest_Bodegaburnout_GetShopkeeperActiveCode(void)
{
    enum SubQuestDefines subQuestId = Quest_Bodegaburnout_ConvertCurrentLocationToSubquest();
    gSpecialVar_Result = Quest_Bodegaburnout_GetShopkeeperActiveCode(subQuestId);
}

void DebugQuest_BodegaBurnout(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_BODEGABURNOUT_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_BODEGABURNOUT_STARTED_QUEST:
            JumpPlayerTo_SpeechSpeechSpeech(JUMP_DEBUG);
            JumpPlayerTo_WarehouseRave(JUMP_DEBUG);
            QuestMenu_ScriptSetActive(QUEST_BODEGABURNOUT);
            break;
        case STATE_QUEST_BODEGABURNOUT_TALKED_TO_SHOPUNIONREP:
            VarSet(VAR_QUEST_WAREHOUSEWARFARE_STATE,DEBRIEFED_BY_SHOP_UNION_REP);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CAPHE_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_CAPHE,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CAPHE_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_1);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_QIU_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_QIU,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_QIU_TRAINER_BATTLED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_BODEGABURNOUTDELIVERYA);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_QIU_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_2);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALAI_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_HALAI,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALAI_TRAINER_BATTLED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_BODEGABURNOUTDELIVERYB);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALAI_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_3);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_OROLAND_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_CAPHE,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_OROLAND_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_4);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_TORA_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_TORA,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_TORA_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_5);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALERBA_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_HALERBA,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALERBA_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_6);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CRESALTA_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_CRESALTA,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CRESALTA_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_7);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_IRISINA_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_IRISINA,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_IRISINA_TRAINER_BATTLED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_BODEGABURNOUTDELIVERYROCKSMASHG);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_IRISINA_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_8);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HODOU_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_HODOU,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HODOU_TRAINER_BATTLED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_BODEGABURNOUTDELIVERYCUTD);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HODOU_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_9);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_ZENZU_ITEM_GIVEN:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_DELIVERY_CAPHE,1);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_ZENZU_TRAINER_BATTLED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_BODEGABURNOUTDELIVERYCUTE);
            break;
        case STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_ZENZU_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_10);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_CUCONU_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_11);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_GLAVEZ_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_12);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_PERLACIA_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_13);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_PETAROSA_TRAINER_BATTLED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_BODEGABURNOUTRESCUEDIVEN);
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_PETAROSA_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_14);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_ESPULEE_TRAINER_BATTLED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_BODEGABURNOUTRESCUEK);
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_ESPULEE_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_15);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_TIRABUDIN_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_16);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_CHASILLA_TRAINER_BATTLED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_BODEGABURNOUTRESCUEL);
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_CHASILLA_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_17);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_MERMEREZA_TRAINER_BATTLED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_BODEGABURNOUTRESCUEWHIRLPOOLS);
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_MERMEREZA_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_18);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_CURENO_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_BODEGABURNOUT, FLAG_SET_COMPLETED,SUB_QUEST_19);
            Quest_Bodegaburnout_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BODEGABURNOUT_REWARD:
            QuestMenu_ScriptSetReward(QUEST_BODEGABURNOUT);
            break;
        default:
        case STATE_QUEST_BODEGABURNOUT_COMPLETE:
            AddBagItem(ITEM_QUEST_BODEGABURNOUT_REWARD,1);
            QuestMenu_ScriptSetComplete(QUEST_BODEGABURNOUT);
            break;
    }
}

// ***********************************************************************
// Quest: Break The Internet
// ***********************************************************************

static const u32 socialMediaQuestList[] =
{
    QUEST_RABIESOUTBREAK,
    QUEST_VSDEOXYS,
    QUEST_FRESHWATEREVOLUTION,
    QUEST_SMOOTHIECRAFTING,
    QUEST_HODOUTUNNELS,
    QUEST_PSYOP,
    QUEST_BREAKTHEINTERNET,
    QUEST_BETWEENASTONEANDAHARDPLACE,
    QUEST_ROCKCOLLECTOR,
};

u8 Quest_Breaktheinternet_Count_CompletedSocialMedia(void)
{
    u32 i, numCompletedQuests = 0;

    for (i = 0; i < ARRAY_COUNT(socialMediaQuestList) ;i++)
        if (QuestMenu_GetSetQuestState(socialMediaQuestList[i],FLAG_GET_COMPLETED))
            numCompletedQuests++;

    return numCompletedQuests;
}

u16 Quest_Breaktheinternet_CountRemainingSubquests(void)
{
    return Quest_Generic_CountAndBufferRemainingSubquests(QUEST_BREAKTHEINTERNET);
}

// ***********************************************************************
// Quest: Warehouse Warfare
// ***********************************************************************

u16 Quest_Warehousewarfare_CountRemainingSubquests(void)
{
    return Quest_Generic_CountAndBufferRemainingSubquests(QUEST_WAREHOUSEWARFARE);
}

// ***********************************************************************
// Quest: Persuasive Passenger
// ***********************************************************************

u16 Quest_Persuasivepassenger_CountRemainingSubquests(void)
{
    return Quest_Generic_CountAndBufferRemainingSubquests(QUEST_PERSUASIVEPASSENGER);
}

bool8 Quest_Persuasivepassenger_ShouldPlayFirstDriver(void)
{
    u16 completedQuests = Quest_Persuasivepassenger_CountRemainingSubquests();
    bool8 questActive = QuestMenu_GetSetQuestState(QUEST_PERSUASIVEPASSENGER,FLAG_GET_ACTIVE);
    bool8 onCorrectMap = (MAP_HALAI_ISLAND == GetCurrentMap());
    bool8 shouldPlay = FALSE;

    if ((completedQuests == 3) && (questActive) && (onCorrectMap)){
        shouldPlay = TRUE;
    }

    return shouldPlay;
}

bool8 Quest_Persuasivepassenger_ShouldPlaySecondDriver(void)
{
    u16 completedQuests = Quest_Persuasivepassenger_CountRemainingSubquests();
    bool8 questActive = QuestMenu_GetSetQuestState(QUEST_PERSUASIVEPASSENGER,FLAG_GET_ACTIVE);
    bool8 onCorrectMap = (MAP_TIRABUDIN_PLACE == GetCurrentMap());
    bool8 shouldPlay = FALSE;

    if ((completedQuests == 2) && (questActive) && (onCorrectMap)){
        shouldPlay = TRUE;
    }

    return shouldPlay;
}

bool8 Quest_Persuasivepassenger_ShouldPlayThirdDriver(void)
{
    u16 completedQuests = Quest_Persuasivepassenger_CountRemainingSubquests();
    bool8 questActive = QuestMenu_GetSetQuestState(QUEST_PERSUASIVEPASSENGER,FLAG_GET_ACTIVE);
    bool8 shouldPlay = FALSE;

    if ((completedQuests == 1) && (questActive)){
        shouldPlay = TRUE;
    }

    return shouldPlay;
}

u16 Quest_Persuasivepassenger_CheckQuestAndChooseDriver(void){
    if(!QuestMenu_GetSetQuestState(QUEST_PERSUASIVEPASSENGER,FLAG_GET_ACTIVE))
        return NO_EXCEPTION;

    if (Quest_Persuasivepassenger_ShouldPlayFirstDriver())
        return EXCEPTION_3;

    if (Quest_Persuasivepassenger_ShouldPlaySecondDriver())
        return EXCEPTION_2;

    if (Quest_Persuasivepassenger_ShouldPlayThirdDriver())
        return EXCEPTION_1;

    return NO_EXCEPTION;
}

bool8 Quest_Persuasivepassenger_CheckNeededItems(void){
    bool8 hasSitrus = CheckBagHasItem(ITEM_SITRUS_BERRY,3);
    bool8 hasHoney = CheckBagHasItem(ITEM_HONEY,5);
    bool8 hasWatmel = CheckBagHasItem(ITEM_WATMEL_BERRY,1);
    bool8 hasLemonade = CheckBagHasItem(ITEM_LEMONADE,2);

    bool8 hasNeededItems = FALSE;

    if (hasSitrus && hasHoney && hasWatmel && hasLemonade){
        hasNeededItems = TRUE;
    }
    return hasNeededItems;
}
void Quest_Persuasivepassenger_TakeNeededItems(void){
    if (Quest_Persuasivepassenger_CheckNeededItems()){
        RemoveBagItem(ITEM_SITRUS_BERRY,3);
        RemoveBagItem(ITEM_HONEY,5);
        RemoveBagItem(ITEM_WATMEL_BERRY,1);
        RemoveBagItem(ITEM_LEMONADE,2);
    }
}

// ***********************************************************************
// Quest: Compulsive Healing Peer Support
// ***********************************************************************

bool8 Quest_CompulsiveHealingPeerSupport_CheckIfPartyTypes(void);

void DebugQuest_CompulsiveHealingPeerSupport(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_COMPULSIVEHEALINGPEERSUPPORTGROUP_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_COMPULSIVEHEALINGPEERSUPPORTGROUP_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_COMPULSIVEHEALINGPEERSUPPORTGROUP);
            break;
        case STATE_QUEST_COMPULSIVEHEALINGPEERSUPPORTGROUP_COMPLETE_QUEST:
            FlagSet(FLAG_DAILY_NOPOMOD_BATTLE);
            QuestMenu_ScriptSetComplete(QUEST_COMPULSIVEHEALINGPEERSUPPORTGROUP);
            break;
    }
}

void Quest_CompulsiveHealingPeerSupport_UpdateType(void)
{
    u32 randomType = Random() % NUMBER_OF_MON_TYPES;
    while(randomType == TYPE_MYSTERY || randomType == TYPE_NONE || randomType == TYPE_STELLAR)
        randomType = Random () % NUMBER_OF_MON_TYPES;

    VarSet(VAR_QUEST_COMPULSIVE_HEALING_PEER_SUPPORT_GROUP_DAILY_TYPE,randomType);
}

void Quest_TryCompulsiveHealingPeerSupport_UpdateType(u16 days)
{
    if (days == 0)
        return;

    Quest_CompulsiveHealingPeerSupport_UpdateType();
}

void Quest_CompulsiveHealingPeerSupport_BufferTypeName(void)
{
    u32 dailyType = VarGet(VAR_QUEST_COMPULSIVE_HEALING_PEER_SUPPORT_GROUP_DAILY_TYPE);
    StringCopy(gStringVar1,gTypesInfo[dailyType].name);
}

void Script_Quest_CompulsiveHealingPeerSupport_CheckIfPartyTypes(void)
{
    gSpecialVar_Result = Quest_CompulsiveHealingPeerSupport_CheckIfPartyTypes();
}

bool8 Quest_CompulsiveHealingPeerSupport_CheckIfPartyTypes(void)
{
    u32 dailyType = VarGet(VAR_QUEST_COMPULSIVE_HEALING_PEER_SUPPORT_GROUP_DAILY_TYPE);
    struct Pokemon *pokemon;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        pokemon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(pokemon, MON_DATA_SANITY_HAS_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
        {
            u32 species = GetMonData(pokemon, MON_DATA_SPECIES);
            if (gSpeciesInfo[species].types[0] != dailyType && gSpeciesInfo[species].types[1] != dailyType)
            {
                return FALSE;
            }
        }
    }
    return TRUE;
}
// ***********************************************************************
// Quest: Restore Treasure Island
// ***********************************************************************


u16 Quest_Restorezenzugym_CheckRemainingSubquests(void)
{
    return Quest_Generic_CountRemainingSubquests(QUEST_RESTOREZENZUGYM);
}

// ***********************************************************************
// Quest: Restore EspuleeOutskirts
// ***********************************************************************

u16 Quest_Restoreespuleeoutskirts_CheckRemainingSubquests(void)
{
    return Quest_Generic_CountRemainingSubquests(QUEST_RESTOREESPULEEGYM);
}

// ***********************************************************************
// Quest: Artisan Balls 1
// ***********************************************************************

void TryToUpdateArtisanBalls1SubQuestsState(u16 itemId)
{
    u32 subquestId;

    if (!QuestMenu_GetSetQuestState(QUEST_ARTISANBALLS1, FLAG_GET_ACTIVE))
        return;

    switch (itemId)
    {
        case ITEM_FAST_BALL:
            subquestId = SUB_QUEST_1;
            break;
        case ITEM_LEVEL_BALL:
            subquestId = SUB_QUEST_2;
            break;
        case ITEM_LURE_BALL:
            subquestId = SUB_QUEST_3;
            break;
        case ITEM_HEAVY_BALL:
            subquestId = SUB_QUEST_4;
            break;
        case ITEM_LOVE_BALL:
            subquestId = SUB_QUEST_5;
            break;
        case ITEM_FRIEND_BALL:
            subquestId = SUB_QUEST_6;
            break;
        case ITEM_MOON_BALL:
            subquestId = SUB_QUEST_7;
            break;
        default:
            return;
    }

    QuestMenu_GetSetSubquestState(QUEST_ARTISANBALLS1, FLAG_SET_COMPLETED, subquestId);
}


// ***********************************************************************
// Quest: Artisan Balls 3
// ***********************************************************************
void Quest_ArtisanBalls3_CheckBallSetReward(u32 battler)
{
    bool32 isPlayerSide = (GetBattlerSide(battler) == B_SIDE_PLAYER);
    bool32 usingApricornBall = IS_ITEM_APRICORN_BALL(GetMonData(&gParties[B_TRAINER_PLAYER][gBattlerPartyIndexes[battler]], MON_DATA_POKEBALL));

    bool32 battlingGymLeader = (gTrainers[gTrainerBattleParameter.params.opponentA]->trainerClass == TRAINER_CLASS_LEADER || gTrainers[gTrainerBattleParameter.params.opponentB]->trainerClass == TRAINER_CLASS_LEADER);

    bool32 battlingInStadium = (GetCurrentMap() == MAP_SHARPRISE_STADIUM_ARENA);

    if (!isPlayerSide)
        return;
    if (!usingApricornBall)
        return;
    if (!battlingGymLeader && !battlingInStadium)
        return;

    QuestMenu_GetSetQuestState(QUEST_ARTISANBALLS3, FLAG_SET_REWARD);
}

void Quest_ArtisanBalls3_CheckFirstBattlerBallsAndSetReward(void)
{
    bool32 isArtisanBall3Active = QuestMenu_GetSetQuestState(QUEST_ARTISANBALLS3,FLAG_GET_ACTIVE);
    u32 battlerId;

    if (!isArtisanBall3Active)
        return;

    for (battlerId = 0; battlerId < gBattlersCount; battlerId++)
        Quest_ArtisanBalls3_CheckBallSetReward(battlerId);
}
// ***********************************************************************
// Quest: Ice Cream Crafting
// ***********************************************************************

void DebugQuest_Smoothiecrafting(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_SMOOTHIECRAFTING_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_SMOOTHIECRAFTING_STARTED:
            VarSet(VAR_QUEST_BREAKTHEINTERNET_STATE,TALKED_TO_REPORTER);
            Buzzr_MarkZapAsRead(ZAP_QUEST_NPC_SMOOTHIE);
            QuestMenu_ScriptSetActive(QUEST_SMOOTHIECRAFTING);
            break;
        case STATE_QUEST_SMOOTHIECRAFTING_HAS_ITEMS:
            AddBagItem(QUEST_SMOOTHIE_CRAFTING_BERRY_1,QUEST_SMOOTHIE_CRAFTING_QUANTITY_1);
            AddBagItem(QUEST_SMOOTHIE_CRAFTING_BERRY_2,QUEST_SMOOTHIE_CRAFTING_QUANTITY_2);
            AddBagItem(QUEST_SMOOTHIE_CRAFTING_BERRY_3,QUEST_SMOOTHIE_CRAFTING_QUANTITY_3);
            break;
        case STATE_QUEST_SMOOTHIECRAFTING_REWARD:
            RemoveBagItem(QUEST_SMOOTHIE_CRAFTING_BERRY_1,QUEST_SMOOTHIE_CRAFTING_QUANTITY_1);
            RemoveBagItem(QUEST_SMOOTHIE_CRAFTING_BERRY_2,QUEST_SMOOTHIE_CRAFTING_QUANTITY_2);
            RemoveBagItem(QUEST_SMOOTHIE_CRAFTING_BERRY_3,QUEST_SMOOTHIE_CRAFTING_QUANTITY_3);
            break;
        case STATE_QUEST_SMOOTHIECRAFTING_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_SMOOTHIECRAFTING);
            AddBagItem(QUEST_SMOOTHIE_CRAFTING_PRODUCT,6);
            break;
    }
}
void Quest_SmoothieCrafting_BufferRecipe(void)
{
    StringCopy(gStringVar2,COMPOUND_STRING(""));
    ConvertIntToDecimalStringN(gStringVar4,QUEST_SMOOTHIE_CRAFTING_QUANTITY_1,STR_CONV_MODE_LEFT_ALIGN,CountDigits(QUEST_SMOOTHIE_CRAFTING_QUANTITY_1));
    StringAppend(gStringVar2,gStringVar4);
    StringAppend(gStringVar2,COMPOUND_STRING(" "));
    CopyItemNameHandlePlural(QUEST_SMOOTHIE_CRAFTING_BERRY_1,gStringVar4,QUEST_SMOOTHIE_CRAFTING_QUANTITY_1);
    StringAppend(gStringVar2,gStringVar4);
    StringAppend(gStringVar2,COMPOUND_STRING(", "));

    ConvertIntToDecimalStringN(gStringVar4,QUEST_SMOOTHIE_CRAFTING_QUANTITY_2,STR_CONV_MODE_LEFT_ALIGN,CountDigits(QUEST_SMOOTHIE_CRAFTING_QUANTITY_2));
    StringAppend(gStringVar2,gStringVar4);
    StringAppend(gStringVar2,COMPOUND_STRING(" "));
    CopyItemNameHandlePlural(QUEST_SMOOTHIE_CRAFTING_BERRY_2,gStringVar4,QUEST_SMOOTHIE_CRAFTING_QUANTITY_2);
    StringAppend(gStringVar2,gStringVar4);
    StringAppend(gStringVar2,COMPOUND_STRING(", & "));

    ConvertIntToDecimalStringN(gStringVar4,QUEST_SMOOTHIE_CRAFTING_QUANTITY_3,STR_CONV_MODE_LEFT_ALIGN,CountDigits(QUEST_SMOOTHIE_CRAFTING_QUANTITY_3));
    StringAppend(gStringVar2,gStringVar4);
    StringAppend(gStringVar2,COMPOUND_STRING(" "));
    CopyItemNameHandlePlural(QUEST_SMOOTHIE_CRAFTING_BERRY_3,gStringVar4,QUEST_SMOOTHIE_CRAFTING_QUANTITY_3);
    StringAppend(gStringVar2,gStringVar4);
    StringAppend(gStringVar2,COMPOUND_STRING(""));
}

void Quest_SmoothieCrafting_ConstrctRemaining(void)
{
}

// ***********************************************************************
// Quest: Freshwater Evolution
// ***********************************************************************
// Scans the Player's party.
// If the Player has 6 Shiny Octillery, the function returns TRUE. If they don't, it returns FALSE.
// The function stores the nickname of the last Octillery scanned inside of gStringVar1/STR_VAR_1.
bool8 IsPartyFullOfShinyOctillery(void)
{
    u32 partyCount = CalculatePlayerPartyCount();

    for (gSpecialVar_0x8004 = 0; gSpecialVar_0x8004 <= partyCount; gSpecialVar_0x8004++)
    {
        if(GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPECIES) != QUEST_FRESHWATER_EVOLUTION_SPECIES)
            continue;

        if (IsMonShiny(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004]))
            continue;

        GetMonNickname(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], gStringVar1);
        return FALSE;
    }

    return TRUE;
}

void DebugQuest_FreshwaterEvolution(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_FRESHWATER_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_FRESHWATER_STARTED:
            VarSet(VAR_QUEST_BREAKTHEINTERNET_STATE,TALKED_TO_REPORTER);
            Buzzr_MarkZapAsRead(ZAP_QUEST_NPC_FRESHWATER);
            QuestMenu_ScriptSetActive(QUEST_FRESHWATEREVOLUTION);
            break;
        case STATE_QUEST_FRESHWATER_REWARD:
            QuestMenu_ScriptSetReward(QUEST_FRESHWATEREVOLUTION);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(QUEST_FRESHWATER_EVOLUTION_SPECIES),FLAG_SET_CAUGHT);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(QUEST_FRESHWATER_EVOLUTION_SPECIES),FLAG_SET_SEEN);
            break;
        case STATE_QUEST_FRESHWATER_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_FRESHWATEREVOLUTION);
            AddBagItem(QUEST_FRESHWATER_EVOLUTION_ITEM,1);
            break;
    }
}

// ***********************************************************************
// Cutscene: You Realize They're Evil, Right?
// ***********************************************************************
void YouRealizeTheyreEvilRight_GetMapForCompletedRestoration(void)
{
    if (QuestMenu_GetSetQuestState(QUEST_RESTOREZENZUGYM,FLAG_GET_COMPLETED))
    {
        StringCopy(gStringVar1,gText_Quest_RestoreZenzuIsland_Map);
        return;
    }
    if (QuestMenu_GetSetQuestState(QUEST_RESTOREHODOUGYM,FLAG_GET_COMPLETED))
    {
        StringCopy(gStringVar1,gText_Quest_RestoreHodouCity_Map);
        return;
    }
    if (QuestMenu_GetSetQuestState(QUEST_RESTOREESPULEEGYM,FLAG_GET_COMPLETED))
    {
        StringCopy(gStringVar1,gText_Quest_RestoreEspuleeOutskirts_Map);
        return;
    }
}

bool32 ShouldBaiyaCallPlayer(void)
{
    if (VarGet(VAR_STORYLINE_STATE) != STORY_POST_YOU_REALIZE_WERE_EVIL)
        return FALSE;

    if (FlagGet(FLAG_BAIYA_CALL_ARANTRAZ) == FALSE)
        return FALSE;


    switch (gMapHeader.mapType)
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_OCEAN_ROUTE:
        return (++(*GetVarPointer(VAR_BAIYA_CALL_ARANTRAZ_STEP_COUNTER)) >= 10);
        break;
    default:
        return FALSE;
    }
    return FALSE;
}

// ***********************************************************************
// Cutscene: VSGarbodor
// ***********************************************************************
enum Type VSGarbodor_RandomlyChooseTypeFromStarter(void)
{
    u32 typeIndex = (VarGet(VAR_INNER_CONSTRUCTION_SITE_STATE) == PLAYER_LEFT_SIDE) ? 0 : 1;
    enum Species species = SanitizeSpeciesId(VarGet(VAR_STARTER_MON));

    return GetSpeciesType(species,typeIndex);
}

enum Item VSGarbodor_ChooseGemBasedOnStarter(void)
{
    enum Type type = VSGarbodor_RandomlyChooseTypeFromStarter();
    return gTypesInfo[type].gem;
}

void Script_VSGarbodor_ChooseGemBasedOnStarter(void)
{
    gSpecialVar_0x8003 = gTypesInfo[VSGarbodor_RandomlyChooseTypeFromStarter()].gem;
}

// ***********************************************************************
// Cutscene: MaskOff  / Manhunt
// ***********************************************************************

bool32 MaskOff_ShouldShowVigrim(void)
{
    if (VarGet(VAR_MASK_OFF_STATE) < GOT_MASK_OFF_CLUE_5)
        return FALSE;
    if (VarGet(VAR_MASK_OFF_STATE) >= DEFEATED_MASK_OFF_VIGRIM)
        return FALSE;
    return (HasPlayerJoinedThe_Tide());
}

bool32 Manhunt_ShouldShowVigrim(void)
{
    if (VarGet(VAR_MANHUNT_STATE) < GOT_MANHUNT_CLUE_4)
        return FALSE;
    if (VarGet(VAR_MANHUNT_STATE) >= DEFEATED_MANHUNT_VIGRIM)
        return FALSE;
    return (!HasPlayerJoinedThe_Tide());
}

bool32 ShouldShowVigrim(void)
{
    //if on the last stage of "MaskOff", OR the last stage of "Manhunt", OR before the raid on the Naval Base, then show Vigrim. otherwise, hide
    if (MaskOff_ShouldShowVigrim())
        return TRUE;

    if (Manhunt_ShouldShowVigrim())
        return TRUE;

    if (VarGet(VAR_STORYLINE_STATE) < STORY_WEST_RESIDO_COMPLETE)
        return TRUE;

    if ((VarGet(VAR_STORYLINE_STATE) >= STORY_CLEAR) && (IsQuestCompletedState(QUEST_PERSUASIVEPASSENGER)))
        return TRUE;

    return FALSE;
}

void Script_ShouldShowVigrim(void)
{
    gSpecialVar_Result = ShouldShowVigrim();
}


// ***********************************************************************
// Cutscene: False Timeline
// ***********************************************************************


u32 GetFalseTimelineCompletion(void)
{
    bool32 completedManhunt = QuestMenu_GetSetQuestState(QUEST_MANHUNT,FLAG_GET_COMPLETED);
    bool32 completedHowDisappointing = QuestMenu_GetSetQuestState(QUEST_HOWDISAPPOINTING,FLAG_GET_COMPLETED);
    bool32 completedLetsBurnThisMotherDown = QuestMenu_GetSetQuestState(QUEST_LETSBURNTHISMOTHERDOWN,FLAG_GET_COMPLETED);

    if(!completedManhunt && !completedHowDisappointing && !completedLetsBurnThisMotherDown)
        return FALSE_TIMELINE_NONE_COMPLETE;
    else if(completedManhunt && !completedHowDisappointing && !completedLetsBurnThisMotherDown)
        return FALSE_TIMELINE_MAN_COMPLETE;
    else if(!completedManhunt && completedHowDisappointing && !completedLetsBurnThisMotherDown)
        return FALSE_TIMELINE_HOW_COMPLETE;
    else if(!completedManhunt && !completedHowDisappointing && completedLetsBurnThisMotherDown)
        return FALSE_TIMELINE_BURN_COMPLETE;
    else if(!completedManhunt && completedHowDisappointing && completedLetsBurnThisMotherDown)
        return FALSE_TIMELINE_HOW_BURN_COMPLETE;
    else if(completedManhunt && !completedHowDisappointing && completedLetsBurnThisMotherDown)
        return FALSE_TIMELINE_MAN_BURN_COMPLETE;
    else if(completedManhunt && completedHowDisappointing && !completedLetsBurnThisMotherDown)
        return FALSE_TIMELINE_MAN_HOW_COMPLETE;
    //else if(completedManhunt && completedHowDisappointing && completedLetsBurnThisMotherDown)
    else
        return FALSE_TIMELINE_MAN_HOW_BURN_COMPLETE;
}

// ***********************************************************************
// Cutscene: Enter The Master
// ***********************************************************************

u32 GetPartySlotIfMonCanMegaEvolve(void);
bool32 CanFutureEvolutionMegaEvolve(u32);
bool32 CanMonMegaEvolve(u32);

u32 GetPartySlotIfMonCanMegaEvolve(void)
{
    s32 partySlot, species;
    struct Pokemon *pokemon;

    gSpecialVar_Result = FALSE;

    for (partySlot = 0; partySlot < gPartiesCount[B_TRAINER_PLAYER]; partySlot++)
    {
        pokemon = &gParties[B_TRAINER_PLAYER][partySlot];

        if (!GetMonData(pokemon, MON_DATA_SANITY_HAS_SPECIES))
            continue;

        if (GetMonData(pokemon, MON_DATA_IS_EGG))
            continue;

        species = (GetMonData(pokemon,MON_DATA_SPECIES));

        if (CanMonMegaEvolve(species))
            return partySlot;

        if (!CanEvolve(species))
            continue;

        if (!CanFutureEvolutionMegaEvolve(species))
            continue;

        gSpecialVar_Result = TRUE;
        return partySlot;
    }
    return PARTY_SIZE;
}

bool32 CanFutureEvolutionMegaEvolve(u32 species)
{
    u32 nextStage, i;
    bool32 hasEvolution = TRUE;
    const struct Evolution *evolutions;

    while (hasEvolution)
    {
        hasEvolution = FALSE;
        evolutions = GetSpeciesEvolutions(species);

        if (evolutions == NULL)
            return FALSE;

        for (i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
        {
            nextStage = SanitizeSpeciesId(evolutions[i].targetSpecies);
            hasEvolution = TRUE;

            if (CanMonMegaEvolve(nextStage))
                return TRUE;

            species = nextStage;
        }

        if (!hasEvolution)
            return FALSE;
    }
    return FALSE;
}

bool32 CanMonMegaEvolve(u32 species)
{
    u32 i;
    const struct FormChange *formChangeTable = GetSpeciesFormChanges(species);

    if (formChangeTable == NULL)
        return FALSE;

    for (i = 0; formChangeTable[i].method != FORM_CHANGE_TERMINATOR; i++)
    {
        if (formChangeTable[i].method != FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM)
            continue;

        StringCopy(gStringVar2,GetItemName(formChangeTable[i].param1));
    }

    return TRUE;
}

void BufferHighestLevelBaiyaMon(void)
{
    enum Species species = GetHighestLevelMonFromNPC(TRAINER_BAIYA_FINALS, &gTrainers[0][0], TRAINERS_COUNT);
    species = GetEggSpecies(species);
    StringCopy(gStringVar1,GetSpeciesName(species));
}

// ***********************************************************************
// Cutscene: Wow You're Strong
// ***********************************************************************

void WowYoureStrong_GetBadgesAndSetTowerState(void)
{
    if (GetNumberOfBadges() != 3)
        return;

    VarSet(VAR_SHARPRISESPIRE_CONFERENCE_STATE,DEFEATED_THIRD_LEADER);
}

// ***********************************************************************
// Quest: Drug Helmet Test
// ***********************************************************************

#define VAR_PHASE_NUMBER VAR_TEMP_0
void Quest_DrugHelmetTest_ForgetMoveByPhase(void)
{
    int i, k, l;
    u32 species, move;
    u32 phaseNum = VarGet(VAR_PHASE_NUMBER);

    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++){
        species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES, 0);
        if(species == SPECIES_NONE)
            return;

        if(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE2, 0) != MOVE_NONE){
            switch (phaseNum)
            {
                case 1:
                    for(k = 1; k < MAX_MON_MOVES - 1; k++){
                        move = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE1 + k + 1, 0);
                        SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE1 + k, &move);
                    }
                    move = MOVE_NONE;
                    SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE1 + k, &move);
                    break;
                case 2:
                    move = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE1 + 2, 0);
                    SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE1 + 1, &move);
                    move = MOVE_NONE;
                    SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE1 + 2, &move);
                    SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE1 + 3, &move);
                    break;
                case 3:
                    move = MOVE_NONE;
                    for(l = 1; l < MAX_MON_MOVES; l++){
                        SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE1 + l, &move);
                    }
                    break;
            }
        }
    }
}

// ***********************************************************************
// Quest: RPS
// ***********************************************************************

u32 exponent(u32 y, u32 x)
{
    u32 result = 1;
    u32 index;

    for (index = 0; index < x; index++)
        result *= y;

    return result;
}

u32 Quest_RPS_CalculateWager(void)
{
    u32 streak = VarGet(VAR_QUEST_RPS_STREAK_COUNT);

    if (!QuestMenu_GetSetQuestState(QUEST_RPS,FLAG_GET_COMPLETED))
        return QUEST_RPS_BASE_WAGER;

    return (QUEST_RPS_WAGER * (exponent(2,streak)));
}

void Quest_RPS_CheckWager(void)
{
    gSpecialVar_Result = IsEnoughMoney(&gSaveBlock1Ptr->money, Quest_RPS_CalculateWager());
}

void Quest_RPS_PayWager(void)
{
    VarSet(VAR_RESULT,Quest_RPS_CalculateWager());
}

void Quest_RPS_StopMoneyLoss(void)
{
    if (gTrainerBattleParameter.params.opponentA != TRAINER_MONTY)
        return;

    if (gBattleOutcome == B_OUTCOME_WON)
        gBattlescriptCurrInstr = BattleScript_FrontierTrainerBattleWon;
    else
        gBattleTypeFlags |= BATTLE_TYPE_FIRST_BATTLE;
}

void DebugQuest_RPS(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_RPS_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_RPS_STARTED:
            QuestMenu_ScriptSetActive(QUEST_RPS);
            break;
        case STATE_QUEST_RPS_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_RPS);
            AddMoney(&gSaveBlock1Ptr->money,QUEST_RPS_BASE_WAGER);
            break;
        case STATE_QUEST_RPS_STREAK_0:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,0);
            break;
        case STATE_QUEST_RPS_STREAK_1:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,1);
            break;
        case STATE_QUEST_RPS_STREAK_2:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,2);
            break;
        case STATE_QUEST_RPS_STREAK_3:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,3);
            break;
        case STATE_QUEST_RPS_STREAK_4:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,4);
            break;
        case STATE_QUEST_RPS_STREAK_5:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,5);
            break;
        case STATE_QUEST_RPS_STREAK_6:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,6);
            break;
        case STATE_QUEST_RPS_STREAK_7:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,7);
            break;
        case STATE_QUEST_RPS_STREAK_8:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,QUEST_RPS_MAX_STREAK_LENGTH);
            Quest_RPS_PayWager();
            break;
        case STATE_QUEST_RPS_REWARD:
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,QUEST_RPS_GIVE_REWARD);
            break;
        case STATE_QUEST_RPS_DICE_GIVEN:
            AddBagItem(ITEM_LOADED_DICE,1);
            VarSet(VAR_QUEST_RPS_STREAK_COUNT,QUEST_RPS_REWARD_GIVEN);
            break;
    }
}

// ***********************************************************************
// Quest:Cute Pokémon
// ***********************************************************************
u32 GetEiscueHint(enum Species speciesId);
u32 GetCorsolaHint(enum Species speciesId);
u32 GetDuskullHint(enum Species speciesId);
u32 GetScraftyHint(enum Species speciesId);
void DebugQuest_CutePokemon_GiveMon(void);

#define FLAG_SCRIPT_USE FLAG_TEMP_1

void BufferCorsolaWeightPlusOne(void)
{
    FlagSet(FLAG_SCRIPT_USE);
    StringCopy(gStringVar1,ConvertMonWeightToString(GetSpeciesWeight(SPECIES_CORSOLA)+1));
    FlagClear(FLAG_SCRIPT_USE);
}

void BufferEiscueHeightPlusOne(void)
{
    FlagSet(FLAG_SCRIPT_USE);
    StringCopy(gStringVar1,ConvertMonHeightToString(GetSpeciesHeight(SPECIES_EISCUE)+1));
    FlagClear(FLAG_SCRIPT_USE);
}

#undef FLAG_SCRIPT_USE

u32 GetHintFromMon(void)
{
    u32 remainingQuests = Quest_Generic_CountRemainingSubquests(QUEST_CUTEPOKEMON);
    enum Species speciesId = GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004],MON_DATA_SPECIES,NULL);

    switch(remainingQuests)
    {
        case 4: return GetEiscueHint(speciesId);
        case 3: return GetCorsolaHint(speciesId);
        case 2: return GetDuskullHint(speciesId);
        default:
        case 1: return GetScraftyHint(speciesId);
    }
}

u32 GetEiscueHint(enum Species speciesId)
{
    if (gSpeciesInfo[speciesId].types[0] != TYPE_ICE && gSpeciesInfo[speciesId].types[1] != TYPE_ICE)
        return VAR_CUTE_POKEMON_EISCUE_HINT_0;
    if (GetSpeciesHeight(speciesId) > GetSpeciesHeight(SPECIES_EISCUE))
        return VAR_CUTE_POKEMON_EISCUE_HINT_1;
    if (speciesId != SPECIES_EISCUE)
        return VAR_CUTE_POKEMON_EISCUE_HINT_2;

    return VAR_CUTE_POKEMON_GREETING_PERLACIA;
}

u32 GetCorsolaHint(enum Species speciesId)
{
    if (GetSpeciesColor(speciesId) != BODY_COLOR_PINK)
        return VAR_CUTE_POKEMON_CORSOLA_HINT_0;
    if (GetSpeciesWeight(speciesId) > GetSpeciesWeight(SPECIES_CORSOLA))
        return VAR_CUTE_POKEMON_CORSOLA_HINT_1;
    if (speciesId != SPECIES_CORSOLA)
        return VAR_CUTE_POKEMON_CORSOLA_HINT_2;

    return VAR_CUTE_POKEMON_GREETING_QIU;
}

u32 GetDuskullHint(enum Species speciesId)
{
    if (GetMonAbility(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004])!= ABILITY_LEVITATE)
        return VAR_CUTE_POKEMON_DUSKULL_HINT_0;
    if (!CanEvolve(speciesId))
        return VAR_CUTE_POKEMON_DUSKULL_HINT_1;
    if (speciesId != SPECIES_DUSKULL)
        return VAR_CUTE_POKEMON_DUSKULL_HINT_2;

    return VAR_CUTE_POKEMON_GREETING_CRESALTA;
}

u32 GetScraftyHint(enum Species speciesId)
{
    struct Pokemon *mon;
    mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    enum CanMoveBeLearned monCanLearn = CanTeachMove(mon, MOVE_ACID_SPRAY);

    if (gSpeciesInfo[speciesId].eggGroups[0] != EGG_GROUP_DRAGON && gSpeciesInfo[speciesId].eggGroups[1] != EGG_GROUP_DRAGON)
        return VAR_CUTE_POKEMON_SCRAFTY_HINT_0;
    if (monCanLearn == CANNOT_LEARN_MOVE || monCanLearn == CANNOT_LEARN_MOVE)
        return VAR_CUTE_POKEMON_SCRAFTY_HINT_1;
    if (speciesId != SPECIES_SCRAFTY)
        return VAR_CUTE_POKEMON_SCRAFTY_HINT_2;

    return VAR_CUTE_POKEMON_GREETING_HALAI;
}

void CheckCutePokemonAndSetHint(void)
{
    u32 currentHint = GetHintFromMon();
    u32 currentVar = VarGet(VAR_CUTE_POKEMON_GUESS);

    VarSet(VAR_TEMP_0,currentHint);

    if (currentVar > currentHint)
        return;

    VarSet(VAR_CUTE_POKEMON_GUESS,currentHint);
}

void Quest_CutePokemon_DailyEvent(u32 daysSince)
{

    u32 location = VAR_CUTE_POKEMON_REMATCH_COMPLETE;

    if (!IsQuestCompletedState(QUEST_CUTEPOKEMON))
        return;

    while (--daysSince != 0xFFFF)
        location = (Random() % (VAR_CUTE_POKEMON_HALAI - VAR_CUTE_POKEMON_CORRECT - 1)) + VAR_CUTE_POKEMON_CORRECT + 1;

    VarSet(VAR_CUTE_POKEMON_GUESS,location);
}

void DebugQuest_CutePokemon_GiveMon(void)
{
#ifdef NDEBUG
    return;
#endif
    u32 numSidequests = sSideQuests[QUEST_CUTEPOKEMON].numSubquests;
    u32 species[numSidequests];
    if (!QuestMenu_GetSetQuestState(QUEST_CUTEPOKEMON,FLAG_GET_ACTIVE))
        return;

    ZeroPlayerPartyMons();
    species[0] = SPECIES_MARILL;

    switch(Quest_Generic_CountRemainingSubquests(QUEST_CUTEPOKEMON))
    {
        case 4:
            species[1] = SPECIES_LAPRAS;
            species[2] = SPECIES_BERGMITE;
            species[3] = SPECIES_EISCUE;
            break;
        case 3:
            species[1] = SPECIES_BEWEAR;
            species[2] = SPECIES_CHERUBI;
            species[3] = SPECIES_CORSOLA;
            break;
        case 2:
            species[1] = SPECIES_LATIOS;
            species[2] = SPECIES_BALTOY;
            species[3] = SPECIES_DUSKULL;
            break;
        case 1:
            species[1] = SPECIES_CHARMANDER;
            species[2] = SPECIES_EKANS;
            species[3] = SPECIES_SCRAFTY;
            break;
    }

    struct PokemonTemplate monTemplate =
    {
        .level = 50,
        .heldItem = ITEM_NONE,
        .ball = BALL_POKE,
        .nature = NATURE_RANDOM,
        .abilityNum = NUM_ABILITY_PERSONALITY,
        .gender = MON_GENDER_RANDOM,
        .isShiny = SHINY_MODE_RANDOM,
        .moves= {MOVE_CELEBRATE,MOVE_NONE,MOVE_NONE,MOVE_NONE},
        .evs = {0,0,0,0,0,0},
        .ivs = {0,0,0,0,0,0},
        .origin = GIFTMON_ORIGIN,
    };

    for (u32 monIndex = 0; monIndex < numSidequests; monIndex++)
    {
        monTemplate.species = species[monIndex];
        ScriptGiveMonParameterized(B_SIDE_PLAYER,PARTY_SIZE,&monTemplate);
    }
}

void DebugQuest_CutePokemon(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_CUTEPOKEMON_QUEST_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_CUTEPOKEMON_GUESSING_FOR_EISCUE:
            DebugQuest_CutePokemon_GiveMon();
            QuestMenu_ScriptSetActive(QUEST_CUTEPOKEMON);
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_EISCUE_HINT_0);
            break;
        case STATE_QUEST_CUTEPOKEMON_GAVE_EISCUE:
            QuestMenu_GetSetSubquestState(QUEST_CUTEPOKEMON,FLAG_SET_COMPLETED,SUB_QUEST_1);
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_EISCUE_HINT_2);

            break;
        case STATE_QUEST_CUTEPOKEMON_WON_BATTLE_1:
            FlagSet(TRAINER_FLAGS_START + TRAINER_MELISSA_QIU);
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_BATTLE_QIU_COMPLETE);
            break;
        case STATE_QUEST_CUTEPOKEMON_GUESSING_FOR_CORSOLA:
            DebugQuest_CutePokemon_GiveMon();
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_CORSOLA_HINT_0);
            break;
        case STATE_QUEST_CUTEPOKEMON_GAVE_CORSOLA:
            AddBagItem(ITEM_QUEST_CUTEPOKEMON_1,1);
            QuestMenu_GetSetSubquestState(QUEST_CUTEPOKEMON,FLAG_SET_COMPLETED,SUB_QUEST_2);
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_CORSOLA_HINT_2);
            break;
        case STATE_QUEST_CUTEPOKEMON_WON_BATTLE_2:
            FlagSet(TRAINER_FLAGS_START + TRAINER_MELISSA_CRESALTA);
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_BATTLE_CRESALTA_COMPLETE);
            break;
        case STATE_QUEST_CUTEPOKEMON_GUESSING_FOR_DUSKULL:
            DebugQuest_CutePokemon_GiveMon();
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_DUSKULL_HINT_0);
            break;
        case STATE_QUEST_CUTEPOKEMON_GAVE_DUSKULL:
            QuestMenu_GetSetSubquestState(QUEST_CUTEPOKEMON,FLAG_SET_COMPLETED,SUB_QUEST_3);
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_GREETING_HALAI);
            break;
        case STATE_QUEST_CUTEPOKEMON_WON_BATTLE_3:
            FlagSet(TRAINER_FLAGS_START + TRAINER_MELISSA_HALAI);
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_BATTLE_HALAI_COMPLETE);
        case STATE_QUEST_CUTEPOKEMON_GUESSING_FOR_SCRAFTY:
            DebugQuest_CutePokemon_GiveMon();
            VarSet(VAR_CUTE_POKEMON_GUESS,VAR_CUTE_POKEMON_SCRAFTY_HINT_0);
            break;
        case STATE_QUEST_CUTEPOKEMON_QUEST_COMPLETE:
            AddBagItem(ITEM_QUEST_CUTEPOKEMON_2,1);
            QuestMenu_GetSetSubquestState(QUEST_CUTEPOKEMON,FLAG_SET_COMPLETED,SUB_QUEST_4);
            QuestMenu_ScriptSetComplete(QUEST_CUTEPOKEMON);
            break;
    }
}

// ***********************************************************************
// Quest: Angel Delivery
// ***********************************************************************
void DebugQuest_AngelDelivery(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_ANGELDELIVERY_QUEST_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_ANGELDELIVERY_RECEIVED_BIKE:
            QuestMenu_ScriptSetActive(QUEST_ANGELDELIVERY);
            AddBagItem(ITEM_QUEST_ANGELDELIVERY_1,1);
            AddBagItem(ITEM_QUEST_ANGELDELIVERY_2,1);
            break;
        case STATE_QUEST_ANGELDELIVERY_ABOUT_TO_DELIVER_ITEM:
            break;
        case STATE_QUEST_ANGELDELIVERY_DELIVERED_ITEM:
            QuestMenu_ScriptSetReward(QUEST_ANGELDELIVERY);
            RemoveBagItem(ITEM_QUEST_ANGELDELIVERY_2,1);
            break;
        case STATE_QUEST_ANGELDELIVERY_BEFORE_BATTLE:
            break;
        case STATE_QUEST_ANGELDELIVERY_HAS_LOST_BATTLE:
            SetTrainerDiscovered(TRAINER_ANGELDELIVERY_BIKERC);
            SetTrainerDiscovered(TRAINER_ANGELDELIVERY_BIKERD);
            break;
        case STATE_QUEST_ANGELDELIVERY_COMPLETED_QUEST:
            FlagSet(TRAINER_FLAGS_START + TRAINER_ANGELDELIVERY_BIKERC);
            FlagSet(TRAINER_FLAGS_START + TRAINER_ANGELDELIVERY_BIKERD);
            QuestMenu_ScriptSetComplete(QUEST_ANGELDELIVERY);
            FlagSet(FLAG_SPEED_DEMON);
            break;
    }
}

// ***********************************************************************
// Quest: VS Deoxys
// ***********************************************************************

void VsDeoxys_CreatePerfectMinior(void)
{
    FlagSet(P_FLAG_FORCE_NO_SHINY);
    enum Species species = SPECIES_MINIOR_CORE_ORANGE;
    u32 level = 30;
    CreateWildMon(species, level);
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];

    enum Item item = ITEM_MOON_STONE;
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);

    u8 iv = MAX_PER_STAT_IVS;
    for (u32 statIndex = 0; statIndex < NUM_STATS; statIndex++)
        SetMonData(mon, MON_DATA_HP_IV + statIndex, &iv);

    FlagClear(P_FLAG_FORCE_NO_SHINY);
    CalculateMonStats(mon);
}

void DebugQuest_VSDeoxys(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_VSDEOXYS_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            VarSet(VAR_QUEST_BREAKTHEINTERNET_STATE,TALKED_TO_REPORTER);
            QuestMenu_ScriptSetActive(QUEST_VSDEOXYS);
            break;
        case STATE_QUEST_VSDEOXYS_RECIVED_ROCK_SMASH_TM:
            VarSet(VAR_QUEST_VSDEOXYS,VSDEOGUY_INTERACTED);
            AddBagItem(ITEM_TM192,1);
            break;
        case STATE_QUEST_VSDEOXYS_AFTER_MINIOR_BATTLE:
            VarSet(VAR_QUEST_VSDEOXYS,VSDEOGUY_LEFT_ROUTE);
            break;
        case STATE_QUEST_VSDEOXYS_HAS_ENTERED_RESEARCH:
            VarSet(VAR_QUEST_VSDEOXYS,VSDEOGUY_ENTERED_RESEARCH);
            break;
        case STATE_QUEST_VSDEOXYS_COMPLETE_QUEST:
            VarSet(VAR_QUEST_VSDEOXYS,VSDEOGUY_LEFT_RESEARCH);
            AddBagItem(ITEM_ROCKSMASH_TOOL,1);
            QuestMenu_ScriptSetComplete(QUEST_VSDEOXYS);
            break;
    }
}

// ***********************************************************************
// Quest: Drug Helmet Test
// ***********************************************************************
void DebugQuest_DrugHelmetTest(u8 state)
{
    switch(state)
    {
        default:
        case STATE_QUEST_DRUGHELMETTEST_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_DRUGHELMETTEST_LOST_BATTLE:
            SetTrainerDiscovered(TRAINER_DRUGHELMETTESTER_1);
            QuestMenu_ScriptSetActive(QUEST_DRUGHELMETTEST);
            break;
        case STATE_QUEST_DRUGHELMETTEST_DEFEATED_ALL_THREE:
            QuestMenu_ScriptSetReward(QUEST_DRUGHELMETTEST);
            break;
        case STATE_QUEST_DRUGHELMETTEST_COMPLETED_QUEST:
            QuestMenu_ScriptSetComplete(QUEST_DRUGHELMETTEST);
            AddBagItem(ITEM_QUEST_DRUGHELMETTEST_REWARD,1);
            break;
    }
}
// ***********************************************************************
// Quest: Restore Tirabudin Gym
// ***********************************************************************
void DebugQuest_RestoreTirabudinGym(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_RESTORETIRABUDINGYM_NOT_STARTED:
            JumpPlayerTo_LetsGrabLunch(JUMP_DEBUG);
            QuestMenu_ScriptSetComplete(QUEST_INVERSEHALLUCINOGENIC);
            QuestMenu_ScriptSetComplete(QUEST_RESTOREESPULEEGYM);
            break;
        case STATE_QUEST_RESTORETIRABUDINGYM_COMPLETED:
            FlagSet(FLAG_FACILITY_UNLOCK_BD);
            QuestMenu_ScriptSetComplete(QUEST_RESTORETIRABUDINGYM);
            break;
    }
}

// ***********************************************************************
// Cutscene: Flying Blind | Fog Battles
// ***********************************************************************

bool32 GenerateAndStartWildFogBattle(u32 headerId, u32 area)
{
    enum TimeOfDay timeOfDay = GetTimeOfDayForEncounters(headerId, area);

    if (area == WILD_AREA_LAND)
    {
        if (!TryGenerateWildMon(gWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo, area, 0))
            return FALSE;
    }
    else
    {
        if (!TryGenerateWildMon(gWildMonHeaders[headerId].encounterTypes[timeOfDay].waterMonsInfo, area, 0))
            return FALSE;
    }

    BattleSetup_StartWildBattle();
    return TRUE;
}

void SetFogVariableAfterLoss(void)
{
    if (!IsFogBattle())
        return;

    VarSet(VAR_FAINTED_FOG_STATE, WARPED_AFTER_ENCOUNTER);
}

void IncrementFogVariable(void)
{
    if (!IsFogBattle())
        return;

    VarSet(VAR_FAINTED_FOG_STATE, ENCOUNTERED_FOG_MON);
}

bool32 ShouldWildBattleBeFog(void)
{
    if (GetCurrentMap() != MAP_ROUTE11 && GetCurrentMap() != MAP_ROUTE5)
        return FALSE;

    if (VarGet(VAR_ARANTRAZ_STATE) >= BATTLED_TALA)
        return FALSE;

    return TRUE;
}

u8* PrintUnknownLevel(u32 lvl, u32 battler, u8* text)
{
    if (!IsFogBattle())
        return ConvertIntToDecimalStringN(text + 2, lvl, STR_CONV_MODE_LEFT_ALIGN, 3);
    if (GetBattlerSide(battler) == B_SIDE_PLAYER)
        return ConvertIntToDecimalStringN(text + 2, lvl, STR_CONV_MODE_LEFT_ALIGN, 3);
    else
        return (StringCopy(text + 2,COMPOUND_STRING("??")));
}

const u8* ReturnBattleScriptCantUseItem(void)
{
    if (IsFogBattle())
        return BattleScript_ActionSelectionItemsCantBeUsedFog;
    else
        return BattleScript_ActionSelectionItemsCantBeUsed;
}

// ***********************************************************************
// Cutscene: Mutual Aid Unhoused
// ***********************************************************************
bool32 ShouldAskUnhoused(void)
{
    u32 odds = (ShouldWildBattleBeFog() ? 2 : 10);

    if (FlagGet(FLAG_UNHOUSED_REQUEST))
    {
        gSpecialVar_Result = FALSE;
        return gSpecialVar_Result;
    }

    if (!IsEnoughMoney(&gSaveBlock1Ptr->money,1000))
    {
        gSpecialVar_Result = FALSE;
        return gSpecialVar_Result;
    }

    if ((Random() % odds) != 1)
    {
        gSpecialVar_Result = FALSE;
        return gSpecialVar_Result;
    }

    gSpecialVar_Result = TRUE;
    return gSpecialVar_Result;
}

// ***********************************************************************
// Cutscene: You Realize Theyre Evil, Right?
// ***********************************************************************

void ShowGarbodor(void)
{

    struct Pokemon *new = &gParties[B_TRAINER_OPPONENT_A][0];
    struct Pokemon mon;
    u16 species = SPECIES_GARBODOR;
    u8 level = 40;
    u32 personality = GetMonPersonality(species, MON_GENDER_RANDOM, NATURE_RANDOM, RANDOM_UNOWN_LETTER);
    u32 fixedOtId = 38726;
    bool8 isShiny = TRUE;
    enum Item item = ITEM_NORMAL_GEM;
    u8 otName[PLAYER_NAME_LENGTH + 1];
    StringCopy(otName,COMPOUND_STRING("Baiya"));

    CreateMon(&mon, species, level, personality, OTID_STRUCT_PRESET(fixedOtId));
    SetMonData(&mon, MON_DATA_OT_NAME, &otName);
    SetMonData(&mon,MON_DATA_IS_SHINY,&isShiny);
    SetMonData(&mon,MON_DATA_HELD_ITEM,&item);
    CalculateMonStats(&mon);
    GiveMonInitialMoveset(&mon);

    CopyMon(new,&mon,sizeof(struct Pokemon));

    ShowPokemonSummaryScreen(SUMMARY_MODE_LOCK_MOVES, new, 0, 0, CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

// ***********************************************************************
// Cutscene: Okay Let's Fix It
// ***********************************************************************

void AwardPartyMonChampionRibbon(void)
{
    bool8 giveRibbon = TRUE;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        if (IsMonInvalid(gParties[B_TRAINER_PLAYER][slot]))
            continue;

        SetMonData(&gParties[B_TRAINER_PLAYER][slot],MON_DATA_CHAMPION_RIBBON,&giveRibbon);
    }
}

static bool8 DoesMonHaveChampionRibbon(struct Pokemon pokemon)
{
    return (GetMonData(&pokemon,MON_DATA_CHAMPION_RIBBON));
}

static bool8 DoesPartyMonHaveChampionRibbon(void)
{
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        if (IsMonInvalid(gParties[B_TRAINER_PLAYER][slot]))
            continue;

        if (DoesMonHaveChampionRibbon(gParties[B_TRAINER_PLAYER][slot]))
            return TRUE;
    }

    return FALSE;
}

static bool8 DoesBoxMonHaveChampionRibbon(void)
{
    struct Pokemon tempMon;

    for (u32 boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (u32 boxPosition = 0; boxPosition < IN_BOX_COUNT; boxPosition++)
        {
            BoxMonAtToMon(boxId, boxPosition, &tempMon);

            if (IsMonInvalid(tempMon))
                continue;

            if (DoesMonHaveChampionRibbon(tempMon))
                return TRUE;
        }
    }
    return FALSE;
}

static bool8 DoesAnyMonHaveChampionRibbon(void)
{
    return (DoesPartyMonHaveChampionRibbon() || DoesBoxMonHaveChampionRibbon());
}

void Script_CheckIfAnyMonHasChampionRibbon(void)
{
    gSpecialVar_Result = DoesAnyMonHaveChampionRibbon();
}

void Script_CheckIfChosenMonHasChampionRibbon(void)
{
    gSpecialVar_Result = DoesMonHaveChampionRibbon(gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004]);
}

static u8 DoesPlayerHaveOneOrTwoUsableMon(void)
{
    if (gPartiesCount[B_TRAINER_PLAYER] == 1)
        return PLAYER_HAS_ONE_MON;

    u32 aliveCount = 0;

    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG
                && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HP, NULL) != 0
                && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE)
            aliveCount++;
    }

    return (aliveCount > 1) ? PLAYER_HAS_TWO_USABLE_MONS : PLAYER_HAS_ONE_USABLE_MON;
}

void Script_DoesPlayerHaveOneOrTwoUsableMon(void)
{
    gSpecialVar_Result = DoesPlayerHaveOneOrTwoUsableMon();
}

static u32 LetsFixThis_GenerateWishingMonGraphicsId(void)
{
    enum Species species = SPECIES_JIRACHI;
    return (OBJ_EVENT_MON + species);
}

void TransformHikoIntoJirachi(void)
{
    u32 graphicsId = LetsFixThis_GenerateWishingMonGraphicsId();
    TransformObjectByLocalIdIntoGraphicsId(LOCALID_TORGEOT_HIKO,graphicsId);
}

// ***********************************************************************
// Quest: Stress Cup
// ***********************************************************************

void StressCup_GivePlayerParty(void)
{
    ZeroPlayerPartyMons();
    CreateNPCTrainerPartyFromTrainer(gParties[B_TRAINER_PLAYER], &gTrainers[GetCurrentDifficultyLevel()][TRAINER_STRESSCUPORGNANIZER_PLAYER]);
}

void DebugQuest_StressCup(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_STRESSCUP_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_STRESSCUP_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_STRESSCUP);
            break;
        case STATE_QUEST_STRESSCUP_COMPLETE_QUEST:
            QuestMenu_ScriptSetComplete(QUEST_STRESSCUP);
            break;
    }
}
// ***********************************************************************
// Quest: Rabies Outbreak
// ***********************************************************************

void DebugQuest_RabiesOutbreak(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_RABIES_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_RABIES_STARTED:
            VarSet(VAR_QUEST_BREAKTHEINTERNET_STATE,TALKED_TO_REPORTER);
            Buzzr_MarkZapAsRead(ZAP_QUEST_NPC_RABIES);
            QuestMenu_ScriptSetActive(QUEST_RABIESOUTBREAK);
            break;
        case STATE_QUEST_RABIES_DEFEATED_1:
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,1);
            break;
        case STATE_QUEST_RABIES_DEFEATED_2:
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,2);
            break;
        case STATE_QUEST_RABIES_DEFEATED_3:
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,3);
            break;
        case STATE_QUEST_RABIES_DEFEATED_4:
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,4);
            break;
        case STATE_QUEST_RABIES_DEFEATED_5:
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,5);
            break;
        case STATE_QUEST_RABIES_DEFEATED_6:
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,6);
            break;
        case STATE_QUEST_RABIES_DEFEATED_7:
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,7);
            break;
        case STATE_QUEST_RABIES_DEFEATED_8:
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,8);
            break;
        case STATE_QUEST_RABIES_DEFEATED_9:
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,9);
            break;
        case STATE_QUEST_RABIES_REWARD:
            QuestMenu_ScriptSetReward(QUEST_RABIESOUTBREAK);
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,QUEST_RABIES_OUTBREAK_COUNT);
            break;
        case STATE_QUEST_RABIES_COMPLETE:
            AddBagItem(ITEM_QUEST_RABIES_OUTBREAK_REWARD,1);
            QuestMenu_ScriptSetComplete(QUEST_RABIESOUTBREAK);
            VarSet(VAR_DEFEATED_GLAMEOW_COUNT,QUEST_RABIES_OUTBREAK_COUNT);
            break;
    }
}

void CountDefeatedRabiesMon(void)
{
    /*
       Iterate every spot in the enemy's party
       If one is Glameow AND you're in GlavezHill AND its not a Trainer battle, then increment the defeated Glameow count by one
       If the Glameow count is > 9, AND the Rabies Outbreak quest is active  change the Rabies Outbreak quest to Reward state
       */
    if (GetCurrentMap() != QUEST_RABIES_OUTBREAK_MAP)
        return;

    if ((gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return;

    u32 defeatedGlameowCount = VarGet(VAR_DEFEATED_GLAMEOW_COUNT);

    for (u32 enemyPartyIndex = 0; enemyPartyIndex < PARTY_SIZE; enemyPartyIndex++)
    {
        if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][enemyPartyIndex],MON_DATA_SPECIES) != QUEST_RABIES_OUTBREAK_SPECIES)
            continue;

        defeatedGlameowCount++;
    }

    VarSet(VAR_DEFEATED_GLAMEOW_COUNT,defeatedGlameowCount);

    if (!QuestMenu_GetSetQuestState(QUEST_RABIESOUTBREAK,FLAG_GET_ACTIVE))
        return;

    if (defeatedGlameowCount < QUEST_RABIES_OUTBREAK_COUNT)
        return;

    QuestMenu_GetSetQuestState(QUEST_RABIESOUTBREAK,FLAG_SET_REWARD);
    QuestMenu_GetSetQuestState(QUEST_RABIESOUTBREAK,FLAG_REMOVE_ACTIVE);
}

void TryRabiesPokerus(struct BoxPokemon *boxMon, u32 species)
{
    bool32 rabiesPokerus = GetBoxMonData(boxMon, MON_DATA_POKERUS);

    if (rabiesPokerus == TRUE)
        return;

    if (GetCurrentMap() != QUEST_RABIES_OUTBREAK_MAP)
        return;

    if (species != QUEST_RABIES_OUTBREAK_SPECIES)
        return;

    rabiesPokerus = Random() % 2;
    SetBoxMonData(boxMon, MON_DATA_POKERUS, &rabiesPokerus);
}

// ***********************************************************************
// Quest: Flight Patterns
// ***********************************************************************

static const u32 flyLookUpTable[QUEST_FLIGHTPATTERNS_SUB_COUNT][3]=
{
    [SUB_QUEST_1] =
    {
        MAPSEC_QUEST_FLIGHT_PATTERNS_1,
        MAPSEC_QUEST_FLIGHT_PATTERNS_2,
        MAPSEC_QUEST_FLIGHT_PATTERNS_NONE,
    },
    [SUB_QUEST_2] =
    {
        MAPSEC_QUEST_FLIGHT_PATTERNS_2,
        MAPSEC_QUEST_FLIGHT_PATTERNS_3,
        MAPSEC_QUEST_FLIGHT_PATTERNS_1,
    },
    [SUB_QUEST_3] =
    {
        MAPSEC_QUEST_FLIGHT_PATTERNS_3,
        MAPSEC_QUEST_FLIGHT_PATTERNS_4,
        MAPSEC_QUEST_FLIGHT_PATTERNS_2,
    },
    [SUB_QUEST_4] =
    {
        MAPSEC_QUEST_FLIGHT_PATTERNS_4,
        MAPSEC_QUEST_FLIGHT_PATTERNS_5,
        MAPSEC_QUEST_FLIGHT_PATTERNS_3,
    },
    [SUB_QUEST_5] =
    {
        MAPSEC_QUEST_FLIGHT_PATTERNS_5,
        MAPSEC_QUEST_FLIGHT_PATTERNS_6,
        MAPSEC_QUEST_FLIGHT_PATTERNS_4,
    },
    [SUB_QUEST_6] =
    {
        MAPSEC_QUEST_FLIGHT_PATTERNS_6,
        MAPSEC_QUEST_FLIGHT_PATTERNS_7,
        MAPSEC_QUEST_FLIGHT_PATTERNS_5,
    },
    [SUB_QUEST_7] =
    {
        MAPSEC_QUEST_FLIGHT_PATTERNS_7,
        MAPSEC_QUEST_FLIGHT_PATTERNS_1,
        MAPSEC_QUEST_FLIGHT_PATTERNS_6,
    },
};

u32 Quest_FlightPatterns_GetFlightPath(void)
{
    return (VarGet(VAR_FLIGHT_PATH));
}

void Quest_FlightPatterns_IncrementFlightPath(void)
{
    u32 oldVar = VarGet(VAR_FLIGHT_PATH);
    VarSet(VAR_FLIGHT_PATH,oldVar+1);
}

void Quest_FlightPatterns_ClearFlightPath(void)
{
    VarSet(VAR_FLIGHT_PATH,0);
}

void Quest_FlightPatterns_SetFlightPath(u32 mapSecId)
{
    u32 currentLocation = gMapHeader.regionMapSectionId;
    u32 nextLocation = mapSecId;
    u32 locationIndex;

    //DebugPrintf("currentLocation %d\n lastLocation %d\n",currentLocation,nextLocation);

    for (locationIndex = 0; locationIndex < QUEST_FLIGHTPATTERNS_SUB_COUNT; locationIndex++)
    {
        if (currentLocation != flyLookUpTable[locationIndex][0])
            continue;

        if (nextLocation != flyLookUpTable[locationIndex][1])
            continue;

        if (flyLookUpTable[locationIndex][2] == MAPSEC_QUEST_FLIGHT_PATTERNS_NONE)
            continue;

        //DebugPrintf("locationIndex %d",locationIndex);
        //DebugPrintf("flight apth%d",Quest_FlightPatterns_GetFlightPath());

        if (locationIndex != Quest_FlightPatterns_GetFlightPath()+1)
            continue;

        //if (lastLocation != flyLookUpTable[locationIndex][2])
            //continue;

        Quest_FlightPatterns_IncrementFlightPath();
        return;
    }
    Quest_FlightPatterns_ClearFlightPath();
}

bool32 Quest_FlightPatterns_OnLastLeg(void)
{
    return (Quest_FlightPatterns_GetFlightPath() == QUEST_FLIGHTPATTERNS_SUB_COUNT - 1);
}

enum FlyEncounterTypes Quest_FlightPatterns_GetEncounterType(u32 steps, bool32 isLure)
{
    bool32 lastLeg = Quest_FlightPatterns_OnLastLeg();

    if (!isLure && steps && lastLeg)
        return FLY_ENCOUNTER_QUEST_APPROACH_BOSS;

    if (!isLure && steps)
        return FLY_ENCOUNTER_QUEST_APPROACH;

    TrySkyBattle();
    if (!gSpecialVar_Result && lastLeg)
        return FLY_ENCOUNTER_QUEST_APPROACH_BOSS;

    if (!gSpecialVar_Result)
        return FLY_ENCOUNTER_QUEST_APPROACH;

    if (lastLeg)
        return FLY_ENCOUNTER_QUEST_BOSS;

    return FLY_ENCOUNTER_QUEST_ATTACK;
}

// ***********************************************************************
// Quest: Hodou Tunnels
// ***********************************************************************

void Quest_Hodoutunnels_SetVariable_TalkedToElder(void)
{
    SetVariableBit(VAR_QUEST_HODOUTUNNELS,QUEST_HODOUTUNNELS_BIT_ELDER,TRUE);
}

void Quest_Hodoutunnels_SetVariable_HasDiscoveredScroll(void)
{
    SetVariableBit(VAR_QUEST_HODOUTUNNELS,QUEST_HODOUTUNNELS_BIT_SCROLL,TRUE);
}

void Quest_Hodoutunnels_SetVariable_HasDiscoveredTunnels(void)
{
    SetVariableBit(VAR_QUEST_HODOUTUNNELS,QUEST_HODOUTUNNELS_BIT_TUNNELS,TRUE);
}

bool8 Quest_Hodoutunnels_GetVariable_TalkedToElder(void)
{
    return GetVariableBit(VAR_QUEST_HODOUTUNNELS,QUEST_HODOUTUNNELS_BIT_ELDER);
}

bool8 Quest_Hodoutunnels_GetVariable_HasDiscoveredScroll(void)
{
    return GetVariableBit(VAR_QUEST_HODOUTUNNELS,QUEST_HODOUTUNNELS_BIT_SCROLL);
}

bool8 Quest_Hodoutunnels_GetVariable_HasDiscoveredTunnels(void)
{
    return GetVariableBit(VAR_QUEST_HODOUTUNNELS,QUEST_HODOUTUNNELS_BIT_TUNNELS);
}

void Quest_Hodoutunnels_GetVariable_TalkedToElder_Script(void)
{
    gSpecialVar_Result = Quest_Hodoutunnels_GetVariable_TalkedToElder();
}

void Quest_Hodoutunnels_GetVariable_HasDiscoveredScroll_Script(void)
{
    gSpecialVar_Result = Quest_Hodoutunnels_GetVariable_HasDiscoveredScroll();
}

void Quest_Hodoutunnels_GetVariable_HasDiscoveredTunnels_Script(void)
{
    gSpecialVar_Result = Quest_Hodoutunnels_GetVariable_HasDiscoveredTunnels();
}

void DebugQuest_Hodoutunnels(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_HODOUTUNNELS_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_HODOUTUNNELS_STARTED:
            VarSet(VAR_QUEST_BREAKTHEINTERNET_STATE,TALKED_TO_REPORTER);
            Buzzr_MarkZapAsRead(ZAP_QUEST_NPC_TUNNELS);
            QuestMenu_ScriptSetActive(QUEST_HODOUTUNNELS);
            break;
        case STATE_QUEST_HODOUTUNNELS_TALKED_TO_ELDER:
            Quest_Hodoutunnels_SetVariable_TalkedToElder();
            break;
        case STATE_QUEST_HODOUTUNNELS_DISCOVERED_SCROLL:
            QuestMenu_ScriptSetComplete(QUEST_CULTURALPURITY);
            Quest_Hodoutunnels_SetVariable_HasDiscoveredScroll();
            break;
        case STATE_QUEST_HODOUTUNNELS_HAS_TREASURE:
            AddBagItem(ITEM_QUEST_HODOUTUNNELS_TREASURE,1);
            break;
        case STATE_QUEST_HODOUTUNNELS_REWARD:
            QuestMenu_ScriptSetReward(QUEST_HODOUTUNNELS);
            RemoveBagItem(ITEM_QUEST_HODOUTUNNELS_TREASURE,1);
            break;
        case STATE_QUEST_HODOUTUNNELS_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_HODOUTUNNELS);
            AddBagItem(ITEM_QUEST_HODOUTUNNELS_REWARD,1);
            break;
    }
}
//
// ***********************************************************************
// Quest: Psyop
// ***********************************************************************

static bool8 Quest_Psyop_CheckPartyForTarget(void)
{
    for (u32 partyIndex = 0; partyIndex < PARTY_SIZE; partyIndex++)
    {
        u32 species = GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex],MON_DATA_SPECIES,NULL);

        if ((species == SPECIES_QUEST_PSYOP_TARGET) || (species == SPECIES_QUEST_PSYOP_REWARD))
            return TRUE;
    }
    return FALSE;
}

static enum QuestPsyopErrors Quest_Psyop_CheckTargetAttributes(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u32 species = GetMonData(mon,MON_DATA_SPECIES,NULL);

    if ((species != SPECIES_QUEST_PSYOP_TARGET) && (species != SPECIES_QUEST_PSYOP_REWARD))
        return QUEST_PSYOP_NOT_SPECIES;

    if (species == SPECIES_QUEST_PSYOP_REWARD)
        return QUEST_PSYOP_IS_REWARD_SPECIES;

    u32 totalEv = 0;
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        totalEv += GetMonData(mon,(MON_DATA_HP_EV + stat));

    bool32 hasMaxedEvs = (totalEv >= ADJUSTED_MAX_TOTAL_EVS);
    bool32 isCorrectBall = (GetMonData(mon,MON_DATA_POKEBALL,NULL) == (ItemIdToBallId(ITEM_QUEST_PSYOP_TARGET_BALL)));

    if (!hasMaxedEvs && !isCorrectBall)
        return QUEST_PSYOP_NO_EFFORT_AND_BALL;

    if (!hasMaxedEvs)
        return QUEST_PSYOP_NO_EFFORT;

    if (!isCorrectBall)
        return QUEST_PSYOP_NO_BALL;

    return QUEST_PSYOP_READY_TO_TRANSFORM;
}

void Script_Quest_Psyop_CheckTargetAttributes(void)
{
    gSpecialVar_Result = Quest_Psyop_CheckTargetAttributes();
}

void Script_Quest_Psyop_CheckPartyForTarget(void)
{
    gSpecialVar_Result = Quest_Psyop_CheckPartyForTarget();
}

void Quest_Psyop_TransformTarget(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u32 species = SPECIES_QUEST_PSYOP_REWARD;

    SetMonData(mon,MON_DATA_SPECIES,&species);
    CalculateMonStats(mon);
}

void DebugQuest_Psyop_GiveMon(u32 state)
{
    u32 species[STATE_QUEST_PSYOP_COMPLETE+1] = {SPECIES_PANCHAM, SPECIES_QUEST_PSYOP_TARGET, SPECIES_QUEST_PSYOP_REWARD};

    struct PokemonTemplate monTemplate =
    {
        .species = species[state],
        .level = 50,
        .heldItem = ITEM_NONE,
        .ball = BALL_HEAL,
        .nature = NATURE_RANDOM,
        .abilityNum = NUM_ABILITY_PERSONALITY,
        .gender = MON_GENDER_RANDOM,
        .isShiny = SHINY_MODE_RANDOM,
        .moves= {MOVE_CELEBRATE,MOVE_NONE,MOVE_NONE,MOVE_NONE},
        .evs = {85,85,85,85,85,85},
        .ivs = {0,0,0,0,0,0},
        .origin = GIFTMON_ORIGIN,
    };

    ScriptGiveMonParameterized(0,PARTY_SIZE,&monTemplate);
}

void DebugQuest_Psyop(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_PSYOP_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_PSYOP_STARTED:
            VarSet(VAR_QUEST_BREAKTHEINTERNET_STATE,TALKED_TO_REPORTER);
            DebugQuest_Psyop_GiveMon(state);
            QuestMenu_ScriptSetActive(QUEST_PSYOP);
            break;
        case STATE_QUEST_PSYOP_COMPLETE:
            DebugQuest_Psyop_GiveMon(state);
            QuestMenu_ScriptSetComplete(QUEST_PSYOP);
            break;
    }
}

// ***********************************************************************
// Quest: Between A Stone And A Hard Place
// ***********************************************************************

void Quest_BetweenAStoneAndAHardPlace_TryIncrementQuestState(void)
{
    if(!IsQuestActiveState(QUEST_BETWEENASTONEANDAHARDPLACE))
        return;

    if(GetGameStat(GAME_STAT_TROLLEY_RIDES) < NUM_QUEST_BETWEENASTONEANDAHARDPLACE_TROLLEY_RIDES)
        return;

    QuestMenu_ScriptSetReward(QUEST_BETWEENASTONEANDAHARDPLACE);
}

void DebugQuest_BetweenAStoneAndAHardPlace(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_STARTED:
            VarSet(VAR_QUEST_BREAKTHEINTERNET_STATE,TALKED_TO_REPORTER);
            Buzzr_MarkZapAsRead(ZAP_QUEST_NPC_STONE);
            QuestMenu_ScriptSetActive(QUEST_BETWEENASTONEANDAHARDPLACE);
            break;
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_1:
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_2:
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_3:
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_4:
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_5:
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_6:
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_7:
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_8:
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_9:
            IncrementGameStat(GAME_STAT_TROLLEY_RIDES);
            break;
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_REWARD:
            QuestMenu_ScriptSetReward(QUEST_BETWEENASTONEANDAHARDPLACE);
            break;
        default:
        case STATE_QUEST_BETWEENASTONEANDAHARDPLACE_COMPLETE:
            u32 stones[COUNT_EVOLUTION_STONES+1] = {ITEM_FIRE_STONE, ITEM_WATER_STONE, ITEM_THUNDER_STONE, ITEM_LEAF_STONE, ITEM_ICE_STONE, ITEM_SUN_STONE, ITEM_MOON_STONE, ITEM_SHINY_STONE, ITEM_DUSK_STONE, ITEM_DAWN_STONE};
            Shuffle(stones,COUNT_EVOLUTION_STONES+1,sizeof(stones[0]));
            AddBagItem(stones[0],1);
            QuestMenu_ScriptSetComplete(QUEST_BETWEENASTONEANDAHARDPLACE);
            break;
    }
}
static bool8 Quest_BetweenAStoneAndAHardPlace_ShouldStartRockCollector(void)
{
    if (!IsQuestCompletedState(QUEST_BETWEENASTONEANDAHARDPLACE))
        return FALSE;

    if (FlagGet(FLAG_DELAY_ROCK_COLLECTOR))
        return FALSE;

    return TRUE;
}

void Script_Quest_BetweenAStoneAndAHardPlace_ShouldStartRockCollector(void)
{
    gSpecialVar_Result = Quest_BetweenAStoneAndAHardPlace_ShouldStartRockCollector();
}

u32 Quest_BetweenAStoneAndAHardPlace_CountRides(void)
{
    return GetGameStat(GAME_STAT_TROLLEY_RIDES);
}

void Script_Quest_BetweenAStoneAndAHardPlaceHasRode7(void)
{
    gSpecialVar_Result = (Quest_BetweenAStoneAndAHardPlace_CountRides() >= 7);
}

// ***********************************************************************
// Quest: Get the Band Back Together
// ***********************************************************************

static const u16 questBikerLUT[QUEST_GETTHEBANDBACKTOGETHER_SUB_COUNT] =
{
    (TRAINER_FLAGS_START + TRAINER_QUEST_GETTHEBANDBACKTOGETHERBIKERA),
    (TRAINER_FLAGS_START + TRAINER_QUEST_GETTHEBANDBACKTOGETHERBIKERB),
    (TRAINER_FLAGS_START + TRAINER_QUEST_GETTHEBANDBACKTOGETHERBIKERC),
    (TRAINER_FLAGS_START + TRAINER_QUEST_GETTHEBANDBACKTOGETHERBIKERD),
    (TRAINER_FLAGS_START + TRAINER_QUEST_GETTHEBANDBACKTOGETHERBIKERE),
    (TRAINER_FLAGS_START + TRAINER_QUEST_GETTHEBANDBACKTOGETHERBIKERF),
    (TRAINER_FLAGS_START + TRAINER_QUEST_GETTHEBANDBACKTOGETHERBIKERG),
};

void Quest_Getthebandbacktogether_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_GETTHEBANDBACKTOGETHER);
}

void DebugQuest_Getthebandbacktogether(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_STARTED_QUEST:
            QuestMenu_SetupQuestState(QUEST_ANGELDELIVERY,STATE_QUEST_ANGELDELIVERY_COMPLETED_QUEST);
            QuestMenu_ScriptSetActive(QUEST_GETTHEBANDBACKTOGETHER);
            break;
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_A:
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_B:
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_C:
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_D:
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_E:
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_F:
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_G:
            u32 flag = (state - STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_A);
            QuestMenu_GetSetSubquestState(QUEST_GETTHEBANDBACKTOGETHER, FLAG_SET_COMPLETED, flag);
            FlagSet(questBikerLUT[flag]);
            Quest_Getthebandbacktogether_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_REWARD:
            QuestMenu_ScriptSetReward(QUEST_GETTHEBANDBACKTOGETHER);
            break;
        case STATE_QUEST_GETTHEBANDBACKTOGETHER_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_GETTHEBANDBACKTOGETHER);
            break;
    }
}
void Script_Quest_Getthebandbacktogether_CountRemainingSubquests(void)
{
    gSpecialVar_Result = Quest_Generic_CountRemainingSubquests(QUEST_GETTHEBANDBACKTOGETHER);
}

// ***********************************************************************
// Quest: Restaurant Expansion 1 and 2
// ***********************************************************************

static const u16 questFoodLUT[QUEST_RESTAURANTEXPANSION1_SUB_COUNT] =
{
    ITEM_QUEST_RESTAURANTEXPANSION1_1,
    ITEM_QUEST_RESTAURANTEXPANSION1_2,
    ITEM_QUEST_RESTAURANTEXPANSION1_3,
    ITEM_QUEST_RESTAURANTEXPANSION1_4,
};

void Quest_Restaurantexpansion1_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_RESTAURANTEXPANSION1);
}

void DebugQuest_Restaurantexpansion1(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_RESTAURANTEXPANSION1_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_HELPED_UNHOUSED:
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            VarSet(VAR_GYM_1_STATE,MERMEREZA_GYM_UNHOUSED_INSPIRED);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_RESTAURANTEXPANSION1);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_PICKUP_CHE:
            AddBagItem(questFoodLUT[SUB_QUEST_1],1);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_PICKUP_KARIOKA:
            AddBagItem(questFoodLUT[SUB_QUEST_2],1);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_PICKUP_CHEBUREKI:
            AddBagItem(questFoodLUT[SUB_QUEST_3],1);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_PICKUP_JIANBING:
            AddBagItem(questFoodLUT[SUB_QUEST_4],1);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_DELIVER_CHE:
            RemoveBagItem(questFoodLUT[SUB_QUEST_1],1);
            QuestMenu_GetSetSubquestState(QUEST_RESTAURANTEXPANSION1, FLAG_SET_COMPLETED, SUB_QUEST_1);
            Quest_Restaurantexpansion1_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_DELIVER_KARIOKA:
            RemoveBagItem(questFoodLUT[SUB_QUEST_2],1);
            QuestMenu_GetSetSubquestState(QUEST_RESTAURANTEXPANSION1, FLAG_SET_COMPLETED, SUB_QUEST_2);
            Quest_Restaurantexpansion1_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_DELIVER_CHEBUREKI:
            RemoveBagItem(questFoodLUT[SUB_QUEST_3],1);
            QuestMenu_GetSetSubquestState(QUEST_RESTAURANTEXPANSION1, FLAG_SET_COMPLETED, SUB_QUEST_3);
            Quest_Restaurantexpansion1_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_DELIVER_JIANBING:
            RemoveBagItem(questFoodLUT[SUB_QUEST_4],1);
            QuestMenu_GetSetSubquestState(QUEST_RESTAURANTEXPANSION1, FLAG_SET_COMPLETED, SUB_QUEST_4);
            Quest_Restaurantexpansion1_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_REWARD:
            QuestMenu_ScriptSetReward(QUEST_RESTAURANTEXPANSION1);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION1_COMPLETE:
            AddBagItem(ITEM_QUEST_RESTAURANTEXPANSION1_REWARD,1);
            QuestMenu_ScriptSetComplete(QUEST_RESTAURANTEXPANSION1);
            break;
    }
}

void Script_Quest_Restaurantexpansion1_CountRemainingSubquests(void)
{
    gSpecialVar_Result = Quest_Generic_CountRemainingSubquests(QUEST_RESTAURANTEXPANSION1);
}

void Quest_Restaurantexpansion2_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_RESTAURANTEXPANSION2);
}

void DebugQuest_Restaurantexpansion2(u8 state)
{
    switch(state)
    {
        case STATE_QUEST_RESTAURANTEXPANSION2_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            VarSet(VAR_GYM_1_STATE,MERMEREZA_GYM_QUEST_COMPLETE_1);
            QuestMenu_SetupQuestState(QUEST_RESTAURANTEXPANSION1,STATE_QUEST_RESTAURANTEXPANSION1_COMPLETE);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_RESTAURANTEXPANSION2);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_BEFORE_HOSTESS_BATTLE:
        case STATE_QUEST_RESTAURANTEXPANSION2_BEFORE_CHEF_BATTLE:
        case STATE_QUEST_RESTAURANTEXPANSION2_BEFORE_LINECOOK_BATTLE:
        case STATE_QUEST_RESTAURANTEXPANSION2_BEFORE_BUSSER_BATTLE:
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_AFTER_HOSTESS_BATTLE:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_RESTAURANTEXPANSIONHOSTESS);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_RECRUITED_HOSTESS:
            QuestMenu_GetSetSubquestState(QUEST_RESTAURANTEXPANSION2, FLAG_SET_COMPLETED, SUB_QUEST_1);
            Quest_Restaurantexpansion2_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_AFTER_CHEF_BATTLE:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_RESTAURANTEXPANSIONCHEF);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_RECRUITED_CHEF:
            QuestMenu_GetSetSubquestState(QUEST_RESTAURANTEXPANSION2, FLAG_SET_COMPLETED, SUB_QUEST_2);
            Quest_Restaurantexpansion2_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_AFTER_LINECOOK_BATTLE:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_RESTAURANTEXPANSIONLINECOOK);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_RECRUITED_LINECOOK:
            QuestMenu_GetSetSubquestState(QUEST_RESTAURANTEXPANSION2, FLAG_SET_COMPLETED, SUB_QUEST_3);
            Quest_Restaurantexpansion2_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_AFTER_BUSSER_BATTLE:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_RESTAURANTEXPANSIONBUSSER);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_RECRUITED_BUSSER:
            QuestMenu_GetSetSubquestState(QUEST_RESTAURANTEXPANSION2, FLAG_SET_COMPLETED, SUB_QUEST_4);
            Quest_Restaurantexpansion2_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_REWARD:
            QuestMenu_ScriptSetReward(QUEST_RESTAURANTEXPANSION2);
            break;
        case STATE_QUEST_RESTAURANTEXPANSION2_COMPLETE:
            VarSet(VAR_GYM_1_STATE,MERMEREZA_GYM_QUEST_COMPLETE_2);
            QuestMenu_ScriptSetComplete(QUEST_RESTAURANTEXPANSION2);
            break;
    }
}

// ***********************************************************************
// Quest: Digging Up Adaora's Dirt
// ***********************************************************************

void Quest_Diggingupadaorasdirt_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_DIGGINGUPADAORASDIRT);
}


void DebugQuest_Diggingupadaorasdirt(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_DIGGINGUPADAORASDIRT_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_DIGGINGUPADAORASDIRT_STARTED_QUEST:
            JumpPlayerTo_HowDoWeGetHome(JUMP_DEBUG);
            QuestMenu_ScriptSetActive(QUEST_DIGGINGUPADAORASDIRT);
            break;
        case STATE_QUEST_DIGGINGUPADAORASDIRT_SPOKEN_INFLUENCE:
            FlagSet(TRAINER_FLAGS_START + TRAINER_DIGGINGTIMEMEMBERA);
            QuestMenu_GetSetSubquestState(QUEST_DIGGINGUPADAORASDIRT, FLAG_SET_COMPLETED, SUB_QUEST_1);
            Quest_Diggingupadaorasdirt_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_DIGGINGUPADAORASDIRT_SPOKEN_LEADERSHIP:
            QuestMenu_GetSetSubquestState(QUEST_DIGGINGUPADAORASDIRT, FLAG_SET_COMPLETED, SUB_QUEST_2);
            Quest_Diggingupadaorasdirt_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_DIGGINGUPADAORASDIRT_SPOKEN_GROWING_UP:
            QuestMenu_GetSetSubquestState(QUEST_DIGGINGUPADAORASDIRT, FLAG_SET_COMPLETED, SUB_QUEST_3);
            Quest_Diggingupadaorasdirt_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_DIGGINGUPADAORASDIRT_SPOKEN_KEIYING:
            JumpPlayerTo_Epilogue(JUMP_DEBUG);
            QuestMenu_ScriptSetComplete(QUEST_RESTOREHODOUGYM);
            QuestMenu_GetSetSubquestState(QUEST_DIGGINGUPADAORASDIRT, FLAG_SET_COMPLETED, SUB_QUEST_4);
            VarSet(VAR_KEIYING_STATE,STATE_KEIYING_TALKED_IN_HODOU);
            Quest_Diggingupadaorasdirt_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_DIGGINGUPADAORASDIRT_REWARD:
            QuestMenu_ScriptSetReward(QUEST_DIGGINGUPADAORASDIRT);
            break;
        case STATE_QUEST_DIGGINGUPADAORASDIRT_COMPLETE:
            AddMoney(&gSaveBlock1Ptr->money,QUEST_DIGGINGUPADAORASDIRT_REWARD);
            QuestMenu_ScriptSetComplete(QUEST_DIGGINGUPADAORASDIRT);
            break;
    }
}

// ***********************************************************************
// Quest: Return Doll
// ***********************************************************************

static u32 Quest_Returndoll_GenerateDollMon(void)
{
    u32 species = SPECIES_QUEST_RETURNDOLL;
    CreateWildMon(species, LEVEL_QUEST_RETURNDOLL);
    u32 female = (IsOverworldMonFemale()) ? OBJ_EVENT_MON_FEMALE : 0;
    u32 shiny = (IsOverworldMonShiny()) ? OBJ_EVENT_MON_SHINY : 0;
    return (OBJ_EVENT_MON + species + female + shiny);
}

void TransformDollIntoGhostPokemon(void)
{
    u32 graphicsId = Quest_Returndoll_GenerateDollMon();
    TransformObjectByLocalIdIntoGraphicsId(LOCALID_QUEST_RETURNDOLL_DOLL,graphicsId);
}

void DebugQuest_Returndoll(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_RETURNDOLL_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            break;
        case STATE_QUEST_RETURNDOLL_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_RETURNDOLL);
            break;
        case STATE_QUEST_RETURNDOLL_BEFORE_BATTLE:
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            FakeRtc_ForwardTimeTo(NIGHT_HOUR_BEGIN, 0, 0);
            break;
        case STATE_QUEST_RETURNDOLL_REWARD:
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_QUEST_RETURNDOLL),FLAG_SET_SEEN);
            AddBagItem(ITEM_QUEST_RETURNDOLL_DOLL,1);
            QuestMenu_ScriptSetReward(QUEST_RETURNDOLL);
            break;
        case STATE_QUEST_DIGGINGUPADAORASDIRT_COMPLETE:
            RemoveBagItem(ITEM_QUEST_RETURNDOLL_DOLL,1);
            AddBagItem(ITEM_QUEST_RETURNDOLL_REWARD,1);
            QuestMenu_ScriptSetComplete(QUEST_RETURNDOLL);
            break;
    }
}

// ***********************************************************************
// Quest: Free The Innocent
// ***********************************************************************

bool8 Quest_Freetheinnocent_FactsLearned(void)
{
    if (QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_GET_COMPLETED, SUB_QUEST_1) == FALSE)
        return FALSE;

    if (QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_GET_COMPLETED, SUB_QUEST_2) == FALSE)
        return FALSE;

    if (QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_GET_COMPLETED, SUB_QUEST_5) == FALSE)
        return FALSE;

    return TRUE;
}

bool8 Quest_Freetheinnocent_CupFound(void)
{
    return (QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_GET_COMPLETED, SUB_QUEST_6) != FALSE);
}

bool8 Quest_Freetheinnocent_CashierSpoken(void)
{
    return (QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_GET_COMPLETED, SUB_QUEST_7) != FALSE);
}

void Script_Quest_Freetheinnocent_FactsLearned(void)
{
    gSpecialVar_Result = Quest_Freetheinnocent_FactsLearned();
}

void Script_Quest_Freetheinnocent_CupFound(void)
{
    gSpecialVar_Result = Quest_Freetheinnocent_CupFound();
}

void Script_Quest_Freetheinnocent_CashierSpoken(void)
{
    gSpecialVar_Result = Quest_Freetheinnocent_CashierSpoken();
}

bool32 Quest_Freetheinnocent_ShouldDiscoverCup(void)
{
    if (!QuestMenu_GetSetQuestState(QUEST_FREETHEINNOCENT, FLAG_GET_ACTIVE))
        return FALSE;

    if (!Quest_Freetheinnocent_FactsLearned())
        return FALSE;

    return (!Quest_Freetheinnocent_CupFound());

    return TRUE;
}

void Script_Quest_Freetheinnocent_ShouldDiscoverCup(void)
{
    gSpecialVar_Result = Quest_Freetheinnocent_ShouldDiscoverCup();
}

bool32 Quest_Freetheinnocent_ShouldHostSpeak(void)
{
    if (!QuestMenu_GetSetQuestState(QUEST_FREETHEINNOCENT, FLAG_GET_ACTIVE))
        return FALSE;

    if (!Quest_Freetheinnocent_CashierSpoken())
        return FALSE;

    return TRUE;
}

void Script_Quest_Freetheinnocent_ShouldHostSpeak(void)
{
    gSpecialVar_Result = Quest_Freetheinnocent_ShouldHostSpeak();
}

void DebugQuest_Freetheinnocent(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_FREETHEINNOCENT_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_SpeechSpeechSpeech(JUMP_DEBUG);
            JumpPlayerTo_WarehouseRave(JUMP_DEBUG);
            break;
        case STATE_QUEST_FREETHEINNOCENT_STARTED:
            QuestMenu_ScriptSetActive(QUEST_FREETHEINNOCENT);
            break;
        case STATE_QUEST_FREETHEINNOCENTHIKERC_BEFORE:
            break;
        case STATE_QUEST_FREETHEINNOCENTHIKERC_AFTER:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_FREETHEINNOCENTHIKERC);
            QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_SET_COMPLETED, SUB_QUEST_1);
            break;
        case STATE_QUEST_FREETHEINNOCENTHIKERD_BEFORE:
            break;
        case STATE_QUEST_FREETHEINNOCENTHIKERD_AFTER:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_FREETHEINNOCENTHIKERD);
            QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_SET_COMPLETED, SUB_QUEST_2);
            break;
        case STATE_QUEST_FREETHEINNOCENTHIKERF_BEFORE:
            break;
        case STATE_QUEST_FREETHEINNOCENTHIKERF_AFTER:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_FREETHEINNOCENTHIKERF);
            QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_SET_COMPLETED, SUB_QUEST_3);
            break;
        case STATE_QUEST_FREETHEINNOCENTHIKERG_BEFORE:
            break;
        case STATE_QUEST_FREETHEINNOCENTHIKERG_AFTER:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_FREETHEINNOCENTHIKERG);
            QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_SET_COMPLETED, SUB_QUEST_4);
            break;
        case STATE_QUEST_FREETHEINNOCENTPLANTH_BEFORE:
            break;
        case STATE_QUEST_FREETHEINNOCENTPLANTH_AFTER:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_FINDTHEGUILTYPLANTH);
            QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_SET_COMPLETED, SUB_QUEST_5);
            break;
        case STATE_QUEST_FREETHEINNOCENT_TRASH_BEFORE:
            break;
        case STATE_QUEST_FREETHEINNOCENT_TRASH_AFTER:
            QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_SET_COMPLETED, SUB_QUEST_6);
            AddBagItem(ITEM_QUEST_FREETHEINNOCENT_BOBA,1);
            break;
        case STATE_QUEST_FREETHEINNOCENT_SHOPKEEPER_BEFORE:
            break;
        case STATE_QUEST_FREETHEINNOCENT_SHOPKEEPER_AFTER:
            QuestMenu_GetSetSubquestState(QUEST_FREETHEINNOCENT, FLAG_SET_COMPLETED, SUB_QUEST_7);
            RemoveBagItem(ITEM_QUEST_FREETHEINNOCENT_BOBA,1);
            break;
        case STATE_QUEST_FREETHEINNOCENT_HOST_BEFORE:
            break;
        case STATE_QUEST_FREETHEINNOCENT_HOST_AFTER:
        case STATE_QUEST_FREETHEINNOCENT_REWARD:
            QuestMenu_ScriptSetReward(QUEST_FREETHEINNOCENT);
            break;
        case STATE_QUEST_FREETHEINNOCENT_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_FREETHEINNOCENT);
            break;
    }
}

void DebugQuest_Findtheguilty(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_FINDTHEGUILTY_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_SpeechSpeechSpeech(JUMP_DEBUG);
            JumpPlayerTo_WarehouseRave(JUMP_DEBUG);
            QuestMenu_SetupQuestState(QUEST_FREETHEINNOCENT,STATE_QUEST_FREETHEINNOCENT_COMPLETE);
            break;
        case STATE_QUEST_FINDTHEGUILTY_STARTED:
            QuestMenu_ScriptSetActive(QUEST_FINDTHEGUILTY);
            break;
        case STATE_QUEST_FINDTHEGUILTY_BEFORE_BATTLE:
        case STATE_QUEST_FINDTHEGUILTY_BEFORE_COMPLETE:
        case STATE_QUEST_FINDTHEGUILTY_REWARD:
            break;
        case STATE_QUEST_FINDTHEGUILTY_AFTER_BATTLE:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_FINDTHEGUILTYPLANTH_2);
            QuestMenu_ScriptSetReward(QUEST_FINDTHEGUILTY);
            break;
        case STATE_QUEST_FINDTHEGUILTY_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_FINDTHEGUILTY);
            break;
    }
}

void Quest_InstallNatureProbes_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_INSTALLNATUREPROBES);
}

void DebugQuest_InstallNatureProbes(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_INSTALLNATUREPROBES_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            break;
        case STATE_QUEST_INSTALLNATUREPROBES_STARTED:
            QuestMenu_ScriptSetActive(QUEST_INSTALLNATUREPROBES);
            AddBagItem(ITEM_QUEST_INSTALLNATUREPROBES_FOREST, 1);
            AddBagItem(ITEM_QUEST_INSTALLNATUREPROBES_HILL, 1);
            AddBagItem(ITEM_QUEST_INSTALLNATUREPROBES_SHORE, 1);
            break;
        case STATE_QUEST_INSTALLNATUREPROBES_HILL_PROBE_INSTALLED:
            QuestMenu_GetSetSubquestState(QUEST_INSTALLNATUREPROBES, FLAG_SET_COMPLETED, SUB_QUEST_1);
            Quest_InstallNatureProbes_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_INSTALLNATUREPROBES_FOREST_PROBE_INSTALLED:
            QuestMenu_GetSetSubquestState(QUEST_INSTALLNATUREPROBES, FLAG_SET_COMPLETED, SUB_QUEST_2);
            RemoveBagItem(ITEM_QUEST_INSTALLNATUREPROBES_FOREST, 1);
            Quest_InstallNatureProbes_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_INSTALLNATUREPROBES_SHORE_PROBE_INSTALLED:
            QuestMenu_GetSetSubquestState(QUEST_INSTALLNATUREPROBES, FLAG_SET_COMPLETED, SUB_QUEST_3);
            RemoveBagItem(ITEM_QUEST_INSTALLNATUREPROBES_SHORE, 1);
            Quest_InstallNatureProbes_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_INSTALLNATUREPROBES_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_INSTALLNATUREPROBES);
            AddBagItem(ITEM_QUEST_INSTALLNATUREPROBES_REWARD, 1);
            break;
    }
}
/*
void SetVariableBit(u32 varConst, u32 bit, bool32 bitValue)
{
    u32 var = VarGet(varConst);

    if (bitValue)
        var |= (1 << bit); //if bitValue == true
    else
        var &= ~(1 << bit);

    VarSet(varConst,var);
}

bool8 GetVariableBit(u32 varConst, u32 bit)
{
    u32 var = VarGet(varConst);
    return (var >> bit) & 1;
}
*/
void Quest_ManOfManyHats_ManOfManyHatsIncrementBoba(void)
{
    if(!GetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_1ST))
        SetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_1ST,TRUE);
}

void Quest_ManOfManyHats_ManOfManyHatsIncrementFish(void)
{
    if(!GetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_2ND))
        SetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_2ND,TRUE);
}

void Quest_ManOfManyHats_ManOfManyHatsIncrementArcade(void)
{
    if(!GetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_3RD))
        SetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_3RD,TRUE);
}

bool32 Quest_ManOfManyHats_GetVariable_SawBoba(void)
{
    return GetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_1ST);
}

bool32 Quest_ManOfManyHats_ShouldStayBoba(void)
{
return GetVariableBit(VAR_QUEST_MANOFMANYHATS,(SEEN_INSTALLNATUREPROBESWORKER_1ST + 3));
}

bool32 Quest_ManOfManyHats_GetVariable_SawFish(void)
{
    return GetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_2ND);
}

bool32 Quest_ManOfManyHats_ShouldStayFish(void)
{
return GetVariableBit(VAR_QUEST_MANOFMANYHATS,(SEEN_INSTALLNATUREPROBESWORKER_2ND + 3));
}

bool32 Quest_ManOfManyHats_GetVariable_SawArcade(void)
{
    return GetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_3RD);
}

bool32 Quest_ManOfManyHats_ShouldStayArcade(void)
{
return GetVariableBit(VAR_QUEST_MANOFMANYHATS,(SEEN_INSTALLNATUREPROBESWORKER_3RD + 3));
}

void Script_Quest_ManOfManyHats_ShouldStayBoba(void)
{
    gSpecialVar_Result = Quest_ManOfManyHats_ShouldStayBoba();
}

void Script_Quest_ManOfManyHats_ShouldStayFish(void)
{
    gSpecialVar_Result = Quest_ManOfManyHats_ShouldStayFish();
}

void Script_Quest_ManOfManyHats_ShouldStayArcade(void)
{
    gSpecialVar_Result = Quest_ManOfManyHats_ShouldStayArcade();
}

bool32 Quest_ManOfManyHats_ManOfManyHatsSeenAllJobs(void)
{
    if (Quest_ManOfManyHats_GetVariable_SawBoba() == FALSE)
        return FALSE;

    if (Quest_ManOfManyHats_GetVariable_SawFish() == FALSE)
         return FALSE;

    if (Quest_ManOfManyHats_GetVariable_SawArcade() == FALSE)
        return FALSE;

    return TRUE;
}

void Quest_ManOfManyHats_ManOfManyHatsSetThirdJobVisible(void)
{
    gSpecialVar_Result = FALSE;

    if(Quest_ManOfManyHats_ManOfManyHatsSeenAllJobs() == FALSE)
        return;

    if (IsQuestActiveState(QUEST_MANOFMANYHATS))
        return;

    u32 bit = 0;
    switch (GetCurrentMap())
    {
        case MAP_QIU_VILLAGE_RESTAURANT:
            bit = SEEN_INSTALLNATUREPROBESWORKER_1ST;
            break;
        case MAP_WAJABI_LAKE:
            bit = SEEN_INSTALLNATUREPROBESWORKER_2ND;
            break;
        case MAP_POPIDORA_PIER_ARCADE:
            bit = SEEN_INSTALLNATUREPROBESWORKER_3RD;
            break;
        default:
            return;
        }

    bit += 3;
    SetVariableBit(VAR_QUEST_MANOFMANYHATS,bit,TRUE);
    gSpecialVar_Result = TRUE;
}

void Quest_ManOfManyHats_SetDoorUnlockBit(void)
{
    SetVariableBit(VAR_QUEST_MANOFMANYHATS,OPEN_LOCKED_DOOR,TRUE);
}

bool32 Quest_ManOfManyHats_GetDoorUnlockBit(void)
{
    return GetVariableBit(VAR_QUEST_MANOFMANYHATS,OPEN_LOCKED_DOOR);
}

void Script_Quest_ManOfManyHats_GetDoorUnlockBit(void)
{
    gSpecialVar_Result = GetVariableBit(VAR_QUEST_MANOFMANYHATS,OPEN_LOCKED_DOOR);
}

void Script_Quest_ManOfManyHats_SetForcedTextSpeedFastFlag(void)
{
    gTextFlags.forceFastTextSpeed = TRUE;
}

void Script_Quest_ManOfManyHats_ClearForcedTextSpeedFastFlag(void)
{
    gTextFlags.forceFastTextSpeed = FALSE;
}

void DebugQuest_SetArcadeAsVisibleNPC(void)
{
    gSpecialVar_Result = FALSE;

    if(Quest_ManOfManyHats_ManOfManyHatsSeenAllJobs() == FALSE)
        return;

    if (IsQuestActiveState(QUEST_MANOFMANYHATS))
        return;

    Quest_ManOfManyHats_ManOfManyHatsIncrementBoba();
    Quest_ManOfManyHats_ManOfManyHatsIncrementFish();
    Quest_ManOfManyHats_ManOfManyHatsIncrementArcade();
    SetVariableBit(VAR_QUEST_MANOFMANYHATS,SEEN_INSTALLNATUREPROBESWORKER_3RD + 3,TRUE);
    gSpecialVar_Result = TRUE;
}

void DebugQuest_ManOfManyHats(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_MANOFMANYHATS_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            DebugQuest_InstallNatureProbes(STATE_QUEST_INSTALLNATUREPROBES_COMPLETE);
            break;
        case STATE_QUEST_MANOFMANYHATS_BOBA_VISITED:
            Quest_ManOfManyHats_ManOfManyHatsIncrementBoba();
            break;
        case STATE_QUEST_MANOFMANYHATS_FISH_VISITED:
            Quest_ManOfManyHats_ManOfManyHatsIncrementFish();
            break;
        case STATE_QUEST_MANOFMANYHATS_STARTED:
            DebugQuest_SetArcadeAsVisibleNPC();
            QuestMenu_ScriptSetActive(QUEST_MANOFMANYHATS);
            break;
        case STATE_QUEST_MANOFMANYHATS_OUTPOST_VISITED:
            Quest_ManOfManyHats_SetDoorUnlockBit();
            break;
        case STATE_QUEST_MANOFMANYHATS_HEADPHONES_PICKED_UP:
            AddBagItem(ITEM_QUEST_MANOFMANYHATS_HEADPHONES, 1);
            QuestMenu_ScriptSetReward(QUEST_MANOFMANYHATS);
            break;
        case STATE_QUEST_MANOFMANYHATS_COMPLETE:
            FlagSet(FLAG_ITEM_QUEST_MANOFMANYHATS_HEADPHONES);
            QuestMenu_ScriptSetComplete(QUEST_MANOFMANYHATS);
            break;
    }
}

void Quest_BoyWhoCriesWithWolves_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_THEBOYWHOCRIESWITHWOLVES);
}

void DebugQuest_BoyWhoCriesWithWolves(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            AddBagItem(ITEM_POKEVIAL,1);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            break;
        case STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_STARTED:
            QuestMenu_ScriptSetActive(QUEST_THEBOYWHOCRIESWITHWOLVES);
            break;
        case STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_FOUND_FIRSTAIDKIT:
            QuestMenu_ScriptSetComplete(QUEST_BUTONLYINMYBACKYARD); //note: must be replaced with proper funcs once But Only In My Backyard has been finished
            AddBagItem(ITEM_QUEST_THEBOYWHOCRIESWITHWOLVES_FIRSTAIDKIT, 1);
            FlagSet(FLAG_ITEM_WAJABI_LAKE_STUFF1);
            break;
        case STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_GAVE_FIRSTAIDKIT:
            RemoveBagItem(ITEM_QUEST_THEBOYWHOCRIESWITHWOLVES_FIRSTAIDKIT, 1);
            QuestMenu_GetSetSubquestState(QUEST_THEBOYWHOCRIESWITHWOLVES, FLAG_SET_COMPLETED, SUB_QUEST_1);
            break;
        case STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_FOUND_CELLPHONE:
            AddBagItem(ITEM_QUEST_THEBOYWHOCRIESWITHWOLVES_CELLPHONE, 1);
            FlagSet(FLAG_ITEM_WAJABI_LAKE_STUFF2);
            break;
        case STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_GAVE_CELLPHONE:
            QuestMenu_GetSetSubquestState(QUEST_THEBOYWHOCRIESWITHWOLVES, FLAG_SET_COMPLETED, SUB_QUEST_2);
            RemoveBagItem(ITEM_QUEST_THEBOYWHOCRIESWITHWOLVES_CELLPHONE, 1);
            break;
        case STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_FOUND_JEANS:
            DebugQuest_Hang20(STATE_QUEST_HANG20_COMPLETE);
            AddBagItem(ITEM_QUEST_THEBOYWHOCRIESWITHWOLVES_JEANS, 1);
            FlagSet(FLAG_ITEM_WAJABI_LAKE_STUFF3);
            break;
        case STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_GAVE_JEANS:
        case STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_COMPLETE:
            QuestMenu_GetSetSubquestState(QUEST_THEBOYWHOCRIESWITHWOLVES, FLAG_SET_COMPLETED, SUB_QUEST_3);
            RemoveBagItem(ITEM_QUEST_THEBOYWHOCRIESWITHWOLVES_JEANS, 1);
            Quest_BoyWhoCriesWithWolves_CountRemainingSubquestsTryProgressReward();
            QuestMenu_ScriptSetComplete(QUEST_THEBOYWHOCRIESWITHWOLVES);
            PokevialSizeUp(1);
            PokevialDoseUp(1);
            break;
    }
}

// ***********************************************************************
// Cutscene: Earthquake
// ***********************************************************************

bool8 IsHalaiIslandUnderCrisis(void)
{
    if (gMapHeader.regionMapSectionId != MAPSEC_HALAI_ISLAND)
        return FALSE;

    if (VarGet(VAR_HALAI_ISLAND_STATE) < POST_EARTHQUAKE)
        return FALSE;

    if (VarGet(VAR_HALAI_ISLAND_STATE) >= MEET_AT_ROUTE4)
        return FALSE;

    return TRUE;
}

void Script_IsHalaiIslandUnderCrisis(void)
{
    gSpecialVar_Result = IsHalaiIslandUnderCrisis();
}

bool8 IsHalaiIslandUnderConstruction(void)
{
    if (VarGet(VAR_HALAI_ISLAND_STATE) < POST_EARTHQUAKE)
        return FALSE;
    if (VarGet(VAR_STORYLINE_STATE) >= STORY_CLEAR)
        return FALSE;

    return TRUE;
}

void Script_IsHalaiIslandUnderConstruction(void)
{
    gSpecialVar_Result = IsHalaiIslandUnderConstruction();
}


// ***********************************************************************
// Quest: Restore Espulee Outskirts
// ***********************************************************************

static const u16 questRestoreEspuleeGymItems[] =
{
    ITEM_QUEST_RESTOREESPULEEGYM_START,
    ITEM_QUEST_RESTOREESPULEEGYM_A,
    ITEM_QUEST_RESTOREESPULEEGYM_B,
    ITEM_QUEST_RESTOREESPULEEGYM_C,
    ITEM_QUEST_RESTOREESPULEEGYM_E,
};

static const u16 babyPokemon[] =
{
    SPECIES_CLEFFA,
    SPECIES_TOGEPI,
    SPECIES_TYROGUE,
    SPECIES_SMOOCHUM,
    SPECIES_MAGBY,
    SPECIES_MIME_JR,
    SPECIES_HAPPINY,
};

struct OddEggCandidates
{
    u16 species;
    u8 stats[NUM_STATS];
    bool8 isShiny;
    u8 chance;
};

static const struct OddEggCandidates oddEggCandidates[] =
{
    [ODD_EGG_PICHU_SHINY] =
    {
        .species = SPECIES_PICHU,
        .stats = {99, 2, 10, 10, 10, 10},
        .isShiny = TRUE,
        .chance = 1,
    },
    [ODD_EGG_TYROGUE_SHINY] =
    {
        .species = SPECIES_TYROGUE,
        .stats = {99, 2, 10, 10, 10, 10},
        .isShiny = TRUE,
        .chance = 1,
    },
    [ODD_EGG_SMOOCHUM_SHINY] =
    {
        .species = SPECIES_SMOOCHUM,
        .stats = {99, 2, 10, 10, 10, 10},
        .isShiny = TRUE,
        .chance = 2,
    },
    [ODD_EGG_ELEKID_SHINY] =
    {
        .species = SPECIES_ELEKID,
        .stats = {99, 2, 10, 10, 10, 10},
        .isShiny = TRUE,
        .chance = 2,
    },
    [ODD_EGG_MAGBY_SHINY] =
    {
        .species = SPECIES_MAGBY,
        .stats = {99, 2, 10, 10, 10, 10},
        .isShiny = TRUE,
        .chance = 2,
    },
    [ODD_EGG_CLEFFA_SHINY] =
    {
        .species = SPECIES_CLEFFA,
        .stats = {99, 2, 10, 10, 10, 10},
        .isShiny = TRUE,
        .chance = 3,
    },
    [ODD_EGG_IGGLYBUFF_SHINY] =
    {
        .species = SPECIES_IGGLYBUFF,
        .stats = {99, 2, 10, 10, 10, 10},
        .isShiny = TRUE,
        .chance = 3,
    },

    [ODD_EGG_PICHU_NOT_SHINY] =
    {
        .species = SPECIES_PICHU,
        .stats = {99, 0, 0, 0, 0, 0},
        .isShiny = FALSE,
        .chance = 8,
    },
    [ODD_EGG_TYROGUE_NOT_SHINY] =
    {
        .species = SPECIES_TYROGUE,
        .stats = {99, 0, 0, 0, 0, 0},
        .isShiny = FALSE,
        .chance = 10,
    },
    [ODD_EGG_MAGBY_NOT_SHINY] =
    {
        .species = SPECIES_MAGBY,
        .stats = {99, 0, 0, 0, 0, 0},
        .isShiny = FALSE,
        .chance = 10,
    },
    [ODD_EGG_ELEKID_NOT_SHINY] =
    {
        .species = SPECIES_ELEKID,
        .stats = {99, 0, 0, 0, 0, 0},
        .isShiny = FALSE,
        .chance = 12,
    },
    [ODD_EGG_SMOOCHUM_NOT_SHINY] =
    {
        .species = SPECIES_SMOOCHUM,
        .stats = {99, 0, 0, 0, 0, 0},
        .isShiny = FALSE,
        .chance = 14,
    },
    [ODD_EGG_CLEFFA_NOT_SHINY] =
    {
        .species = SPECIES_CLEFFA,
        .stats = {99, 0, 0, 0, 0, 0},
        .isShiny = FALSE,
        .chance = 16,
    },
    [ODD_EGG_IGGLYBUFF_NOT_SHINY] =
    {
        .species = SPECIES_IGGLYBUFF,
        .stats = {99, 0, 0, 0, 0, 0},
        .isShiny = FALSE,
        .chance = 16,
    },
};

static const u8 sJapaneseEggNickname[] = _("タマゴ"); // "tamago" ("egg" in Japanese)

static enum OddEggPokemon ChooseOddEggIndex(void)
{
    u16 weights[ODD_EGG_COUNT];
    u32 indices[ODD_EGG_COUNT];
    u32 count = 0, sum = 0;

    for (u32 i = 0; i < ODD_EGG_COUNT; i++)
    {
        u32 species = oddEggCandidates[i].species;

        if (ConvertSpeciesIdToResidoDex(species) == 0)
            continue;

        indices[count] = i;
        weights[count] = oddEggCandidates[i].chance;

        sum += weights[count];
        count++;
    }

    if (count == 0)
        return ODD_EGG_CLEFFA_NOT_SHINY;

    u32 filteredIndex = RandomWeightedArray(RNG_NONE,sum,count,weights);
    return indices[filteredIndex];
}

static u32 GenerateAndGiveOddEgg(void)
{
    struct Pokemon mon;
    u32 chosenIndex = ChooseOddEggIndex();
    u32 species = oddEggCandidates[chosenIndex].species;

    enum PokeBall ball = BALL_POKE;
    enum Language language = LANGUAGE_JAPANESE;

    u32 gender = (species == SPECIES_TYROGUE) ? MON_MALE : MON_FEMALE;
    u32 personality = GetMonPersonality(species,gender,NATURE_RANDOM,RANDOM_UNOWN_LETTER);
    CreateMonWithIVsPersonality(&mon, species, EGG_HATCH_LEVEL, USE_RANDOM_IVS, personality);
    GiveMonInitialMoveset(&mon);

    SetMonData(&mon, MON_DATA_POKEBALL, &ball);
    SetMonData(&mon, MON_DATA_NICKNAME, sJapaneseEggNickname);

    u8 eggCycles = ODD_EGG_DEFAULT_CYCLES;
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &eggCycles);
    SetMonData(&mon, MON_DATA_LANGUAGE, &language);

    bool8 isEgg = TRUE;
    SetMonData(&mon, MON_DATA_IS_EGG, &isEgg);

    u8 metLevel = 0;
    SetMonData(&mon, MON_DATA_MET_LEVEL, &metLevel);

    u8 hp = Random() % MAX_PER_STAT_IVS;
    SetMonData(&mon, (MON_DATA_HP_IV), &hp);

    for (u32 statIndex = STAT_ATK; statIndex < NUM_STATS; statIndex++)
        SetMonData(&mon, (MON_DATA_HP_IV + statIndex), &oddEggCandidates[chosenIndex].stats[statIndex]);

    CalculateMonStats(&mon);

    SetMonData(&mon, MON_DATA_IS_SHINY, &oddEggCandidates[chosenIndex].isShiny);

    return GiveCapturedMonToPlayer(&mon);
}

u32 CheckIfMonIsOddEgg(void)
{
    struct Pokemon *mon = NULL;
    struct Pokemon tempMon;

    if (gSpecialVar_0x8004 == PARTY_NOTHING_CHOSEN)
        return QUEST_RESTOREESPULEEGYM_NOTHING_CHOSEN;

    if (gSpecialVar_0x8004 == PC_MON_CHOSEN)
    {
        BoxMonToMon(GetBoxedMonPtr(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos), &tempMon);
        mon = &tempMon;
    }
    else
    {
        mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    }

    if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != SPECIES_EGG)
        return QUEST_RESTOREESPULEEGYM_IS_NOT_EGG;

    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    bool32 foundMatch = FALSE;
    for (u32 i = 0; i < ODD_EGG_COUNT; i++)
    {
        if (oddEggCandidates[i].species != species)
            continue;

        if (ConvertSpeciesIdToResidoDex(species) == 0)
            continue;

        foundMatch = TRUE;
        break;
    }
    if (foundMatch == FALSE)
        return QUEST_RESTOREESPULEEGYM_IS_REGULAR_EGG;

    if ((GetMonGender(mon) == MON_MALE) && (species != SPECIES_TYROGUE))
        return QUEST_RESTOREESPULEEGYM_IS_REGULAR_EGG;

    bool32 isShiny = GetMonData(mon, MON_DATA_IS_SHINY, NULL);
    u32 chosenIndex = ODD_EGG_COUNT;

    for (u32 i = 0; i < ODD_EGG_COUNT; i++)
    {
        if (oddEggCandidates[i].species != species)
            continue;

        if (oddEggCandidates[i].isShiny != isShiny)
            continue;

        chosenIndex = i;
        break;
    }

    if (chosenIndex == ODD_EGG_COUNT)
        return QUEST_RESTOREESPULEEGYM_IS_REGULAR_EGG;

    for (u32 statIndex = STAT_ATK; statIndex < NUM_STATS; statIndex++)
        if (oddEggCandidates[chosenIndex].stats[statIndex] != GetMonData(mon, MON_DATA_HP_IV + statIndex))
            return QUEST_RESTOREESPULEEGYM_IS_REGULAR_EGG;

    return QUEST_RESTOREESPULEEGYM_IS_ODD_EGG;
}

void Script_CheckIfMonIsOddEgg(void)
{
    gSpecialVar_Result = CheckIfMonIsOddEgg();
}

void Script_GenerateAndGiveOddEgg(void)
{
    gSpecialVar_Result = GenerateAndGiveOddEgg();
}

static bool8 Quest_Restoreespuleeoutskirts_CheckForAllItems(void)
{
    for (u32 questItemIndex = 0; questItemIndex < ARRAY_COUNT(questRestoreEspuleeGymItems) ; questItemIndex++)
    {
        if (CheckBagHasItem(questRestoreEspuleeGymItems[questItemIndex],1))
            return TRUE;
    }
    return FALSE;
}

void Script_Quest_Restoreespuleeoutskirts_CheckForAllItems(void)
{
    gSpecialVar_Result = Quest_Restoreespuleeoutskirts_CheckForAllItems();
}

static bool8 DoesBoxMonOrPartyHaveWyrdeer(void)
{
    if (CheckPartyHasSpecies(SPECIES_QUEST_RESTOREESPULEEGYM_TARGET))
        return TRUE;

    return (CheckBoxesForSpecies(SPECIES_QUEST_RESTOREESPULEEGYM_TARGET));
}

void Script_DoesBoxMonOrPartyHaveWyrdeer(void)
{
    gSpecialVar_Result = DoesBoxMonOrPartyHaveWyrdeer();
}

static bool8 CanPlayerGiveUpWrydeer(void)
{
    if (CheckBoxesForSpecies(SPECIES_QUEST_RESTOREESPULEEGYM_TARGET))
        return TRUE;

    return (GetMonsStateToDoubles() == PLAYER_HAS_TWO_USABLE_MONS);
}

void Script_CanPlayerGiveUpWrydeer(void)
{
    gSpecialVar_Result = CanPlayerGiveUpWrydeer();
}

u8 Quest_Restoreespuleeoutskirts_EvaluateChosenMon(void)
{
    struct Pokemon *pokemon = NULL;
    struct Pokemon tempMon;

    if (gSpecialVar_0x8004 == PC_MON_CHOSEN)
    {
        BoxMonToMon(GetBoxedMonPtr(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos), &tempMon);
        pokemon = &tempMon;
    }
    else
    {
        pokemon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    }

    if (gSpecialVar_0x8004 == PARTY_NOTHING_CHOSEN)
        return QUEST_RESTOREESPULEEGYM_NOTHING_CHOSEN;
    else if (GetMonData(pokemon, MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG)
        return QUEST_RESTOREESPULEEGYM_INVALID_MON;
    else if (GetMonData(pokemon, MON_DATA_SPECIES) == SPECIES_QUEST_RESTOREESPULEEGYM_TARGET)
        return QUEST_RESTOREESPULEEGYM_IS_WYRDEER;

    else if (GetMonData(pokemon, MON_DATA_SPECIES) != SPECIES_QUEST_RESTOREESPULEEGYM_PREEVO)
        return QUEST_RESTOREESPULEEGYM_INVALID_MON;
    else if (MonKnowsMove(pokemon, MOVE_PSYSHIELD_BASH))
        return QUEST_RESTOREESPULEEGYM_IS_STANTLER_AND_PSYSHIELD_BASH;
    else
        return QUEST_RESTOREESPULEEGYM_IS_STANTLER;
}

void Script_Quest_Restoreespuleeoutskirts_EvaluateChosenMon(void)
{
    gSpecialVar_Result = Quest_Restoreespuleeoutskirts_EvaluateChosenMon();
}


static void DebugQuest_ResstoreEspuleeOutskirtsGymRemoveWrydeerIfFound(void)
{
    if (DebugQuest_MarkSpeciesForDeletion(SPECIES_QUEST_RESTOREESPULEEGYM_TARGET))
        DeleteChosenPartyMon();
}

static bool8 DebugQuest_RestoreEsupleeOutskirtsGymMarkOddEgg(void)
{
    u32 result = 0;
    for (u32 partyIndex = 0; partyIndex < PARTY_SIZE; partyIndex++)
    {
        gSpecialVar_0x8004 = partyIndex;
        result = CheckIfMonIsOddEgg();
        if (result == QUEST_RESTOREESPULEEGYM_IS_ODD_EGG)
            return TRUE;
    }

    gSpecialVar_0x8004 = PC_MON_CHOSEN;
    result = CheckIfMonIsOddEgg();

    return (result == QUEST_RESTOREESPULEEGYM_IS_ODD_EGG);
}

static void DebugQuest_ResstoreEspuleeOutskirtsGymRemoveOddEggIfFound(void)
{
    if (DebugQuest_RestoreEsupleeOutskirtsGymMarkOddEgg())
        DeleteChosenPartyMon();
}

static bool8 DebugQuest_ResstoreEspuleeOutskirtsGymFindStantler(void)
{
    u32 result = 0;
    for (u32 partyIndex = 0; partyIndex < PARTY_SIZE; partyIndex++)
    {
        gSpecialVar_0x8004 = partyIndex;
        result = Quest_Restoreespuleeoutskirts_EvaluateChosenMon();
        if (result == QUEST_RESTOREESPULEEGYM_IS_STANTLER_AND_PSYSHIELD_BASH)
            return TRUE;
    }

    gSpecialVar_0x8004 = PC_MON_CHOSEN;
    result = Quest_Restoreespuleeoutskirts_EvaluateChosenMon();
    return (result == QUEST_RESTOREESPULEEGYM_IS_STANTLER_AND_PSYSHIELD_BASH);
}

static void DebugQuest_ResstoreEspuleeOutskirtsGymEvolveStantlerIfFound(void)
{
    if (DebugQuest_ResstoreEspuleeOutskirtsGymFindStantler() == FALSE)
        return;

    DebugQuest_EvolveMon(SPECIES_QUEST_RESTOREESPULEEGYM_PREEVO,SPECIES_QUEST_RESTOREESPULEEGYM_TARGET);
}

void DebugQuest_RestoreEsupleeOutskirtsGym(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_RESTOREESPULEEGYM_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_LetsGrabLunch(JUMP_DEBUG);
            FlagSet(FLAG_RECEIVED_NURSERY_EGG);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_RESTOREESPULEEGYM);
            AddBagItem(ITEM_QUEST_RESTOREESPULEEGYM_START,1);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_A:
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_A:
            QuestMenu_GetSetSubquestState(QUEST_RESTOREESPULEEGYM,FLAG_SET_COMPLETED,SUB_QUEST_1);
            RemoveBagItem(ITEM_QUEST_RESTOREESPULEEGYM_START,1);
            AddBagItem(ITEM_QUEST_RESTOREESPULEEGYM_A,1);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_B:
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_B:
            RemoveBagItem(ITEM_QUEST_RESTOREESPULEEGYM_A,1);
            AddBagItem(ITEM_QUEST_RESTOREESPULEEGYM_B,1);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREESPULEEGYM,FLAG_SET_COMPLETED,SUB_QUEST_2);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_C:
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_C:
            RemoveBagItem(ITEM_QUEST_RESTOREESPULEEGYM_B,1);
            AddBagItem(ITEM_QUEST_RESTOREESPULEEGYM_C,1);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREESPULEEGYM,FLAG_SET_COMPLETED,SUB_QUEST_3);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_D:
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_D:
            RemoveBagItem(ITEM_QUEST_RESTOREESPULEEGYM_C,1);
            GenerateAndGiveOddEgg();
            QuestMenu_GetSetSubquestState(QUEST_RESTOREESPULEEGYM,FLAG_SET_COMPLETED,SUB_QUEST_4);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_E:
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_E:
            DebugQuest_ResstoreEspuleeOutskirtsGymRemoveOddEggIfFound();
            AddBagItem(ITEM_QUEST_RESTOREESPULEEGYM_E,1);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREESPULEEGYM,FLAG_SET_COMPLETED,SUB_QUEST_5);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_F:
            struct PokemonTemplate monTemplate =
            {
                .species = SPECIES_QUEST_RESTOREESPULEEGYM_PREEVO,
                .level = 30,
                .heldItem = ITEM_NONE,
                .ball = BALL_POKE,
                .nature = NATURE_RANDOM,
                .abilityNum = NUM_ABILITY_PERSONALITY,
                .gender = MON_GENDER_RANDOM,
                .isShiny = SHINY_MODE_RANDOM,
                .evs = {0,0,0,0,0,0},
                .ivs = {0,0,0,0,0,0},
                .moves = {MOVE_CELEBRATE,MOVE_NONE,MOVE_NONE,MOVE_NONE},
                .origin = GIFTMON_ORIGIN,
            };
            ScriptGiveMonParameterized(B_SIDE_PLAYER,PARTY_SIZE,&monTemplate);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_F:
            RemoveBagItem(ITEM_QUEST_RESTOREESPULEEGYM_E,1);
            DebugQuest_ResstoreEspuleeOutskirtsGymEvolveStantlerIfFound();
            QuestMenu_GetSetSubquestState(QUEST_RESTOREESPULEEGYM,FLAG_SET_COMPLETED,SUB_QUEST_6);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_BEFORE_REWARD:
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_BEFORE_BATTLE:
        case STATE_QUEST_RESTOREESPULEEGYM_REWARD:
            DebugQuest_ResstoreEspuleeOutskirtsGymRemoveWrydeerIfFound();
            QuestMenu_ScriptSetReward(QUEST_RESTOREESPULEEGYM);
            break;
        case STATE_QUEST_RESTOREESPULEEGYM_AFTER_BATTLE:
        case STATE_QUEST_RESTOREESPULEEGYM_COMPLETE:
            FlagSet(TRAINER_FLAGS_START + TRAINER_IMELDA);
            QuestMenu_ScriptSetComplete(QUEST_RESTOREESPULEEGYM);
            break;
    }
}

// ***********************************************************************
// Quest: Restore Zenzu Gym
// ***********************************************************************

void Quest_Restorezenzugym_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_RESTOREZENZUGYM);
}

void DebugQuest_RestoreZenzuIslandGym(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_RESTOREZENZUISLANDGYM_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_LetsGrabLunch(JUMP_DEBUG);
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_RESTOREZENZUGYM);
            FlagSet(TRAINER_FLAGS_START + TRAINER_DOYLE_ZENZU_ISLAND);
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_RPS:
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_RPS:
            QuestMenu_SetupQuestState(QUEST_RPS,STATE_QUEST_RPS_DICE_GIVEN);
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_RPS:
            QuestMenu_GetSetSubquestState(QUEST_RESTOREZENZUGYM,FLAG_SET_COMPLETED,SUB_QUEST_1);
            Quest_Restorezenzugym_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_DRUGHELMET:
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_DRUGHELMET:
            QuestMenu_SetupQuestState(QUEST_DRUGHELMETTEST,STATE_QUEST_DRUGHELMETTEST_COMPLETED_QUEST);
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_DRUGHELMET:
            QuestMenu_GetSetSubquestState(QUEST_RESTOREZENZUGYM,FLAG_SET_COMPLETED,SUB_QUEST_2);
            Quest_Restorezenzugym_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_IMPROV_BATTLING:
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_IMPROV_BATTLING:
            QuestMenu_SetupQuestState(QUEST_IMPROVBATTLING,STATE_QUEST_IMPROVBATTLING_COMPLETED);
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_IMPROV_BATTLING:
            QuestMenu_GetSetSubquestState(QUEST_RESTOREZENZUGYM,FLAG_SET_COMPLETED,SUB_QUEST_3);
            Quest_Restorezenzugym_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_MINIARCADE:
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_MINIARCADE:
            QuestMenu_ScriptSetComplete(QUEST_BATTLEARCADEMINIQUEST);
            FlagSet(TRAINER_FLAGS_START + TRAINER_MINI_ARCADE_CHRIS);
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_MINIARCADE:
            QuestMenu_GetSetSubquestState(QUEST_RESTOREZENZUGYM,FLAG_SET_COMPLETED,SUB_QUEST_4);
            Quest_Restorezenzugym_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_STRESSCUP:
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_STRESSCUP:
            QuestMenu_SetupQuestState(QUEST_STRESSCUP,STATE_QUEST_STRESSCUP_COMPLETE_QUEST);
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_STRESSCUP:
            QuestMenu_GetSetSubquestState(QUEST_RESTOREZENZUGYM,FLAG_SET_COMPLETED,SUB_QUEST_5);
            Quest_Restorezenzugym_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_REWARD:
            Quest_Restorezenzugym_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_RESTOREZENZUGYM);
            break;
    }
}

// ***********************************************************************
// Quest: Restore Hodou Gym
// ***********************************************************************

bool8 Quest_RestoreHodouGym_CheckIfQuestShouldStart(void)
{
    if (FlagGet(FLAG_TIMELINE_FALSE))
        return FALSE;

    if (VarGet(VAR_STORYLINE_STATE) <= STORY_POST_BATTLE_BAIYA_ZENZU_ISLAND)
        return FALSE;

    if (QuestMenu_GetSetQuestState(QUEST_RESTOREHODOUGYM,FLAG_GET_INACTIVE) == FALSE)
        return FALSE;

    return TRUE;
}

void Script_Quest_RestoreHodouGym_CheckIfQuestShouldStart(void)
{
    gSpecialVar_Result = Quest_RestoreHodouGym_CheckIfQuestShouldStart();
}

void Quest_Restorehodoucity_LoadZacPokemon(void)
{
    Quest_Generic_LoadTrainersMonToOWVar(TRAINER_ZAC,0,VAR_OBJ_GFX_ID_0,&gTrainers[0][0],TRAINERS_COUNT);
}

void Quest_Restorehodoucity_LoadKevinPokemon(void)
{
    Quest_Generic_LoadTrainersMonToOWVar(TRAINER_KEVIN,0,VAR_OBJ_GFX_ID_1,&gTrainers[0][0],TRAINERS_COUNT);
}

void Quest_Restorehodoucity_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_RESTOREHODOUGYM);
}

void DebugQuest_RestoreHodouCityGym(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_RESTOREHODOUGYM_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_LetsGrabLunch(JUMP_DEBUG);
            break;
        case STATE_QUEST_RESTOREHODOUGYM_STARTED_QUEST:
            VarSet(VAR_QUEST_RESTOREHODOUGYM,POST_PEWFAT_INTO_GYM);
            QuestMenu_ScriptSetActive(QUEST_RESTOREHODOUGYM);
            break;
        case STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLE:
            FlagSet(TRAINER_FLAGS_START + TRAINER_ZAC);
            FlagSet(TRAINER_FLAGS_START + TRAINER_KEVIN);
            VarSet(VAR_QUEST_RESTOREHODOUGYM,FIND_HODOU_CITY_LEADER);
            break;
        case STATE_QUEST_RESTOREHODOUGYM_BEFORE_FINDING_JOHNNY:
            break;
        case STATE_QUEST_RESTOREHODOUGYM_AFTER_FINDING_JOHNNY:
            VarSet(VAR_QUEST_RESTOREHODOUGYM,FOUND_HODOU_CITY_LEADER);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREHODOUGYM,FLAG_SET_COMPLETED,SUB_QUEST_1);
            break;
        case STATE_QUEST_RESTOREHODOUGYM_BEFORE_ASKED_TO_FIND_BLACKBELTS:
            break;
        case STATE_QUEST_RESTOREHODOUGYM_ASKED_TO_FIND_BLACKBELTS:
            VarSet(VAR_QUEST_RESTOREHODOUGYM,FIND_BLACKBELTS);
            break;
        case STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_ADAM:
            break;
        case STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_ADAM:
            FlagSet(TRAINER_FLAGS_START + TRAINER_ADAM);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREHODOUGYM,FLAG_SET_COMPLETED,SUB_QUEST_2);
            Quest_Restorehodoucity_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_ANDREAS:
            break;
        case STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_ANDREAS:
            FlagSet(TRAINER_FLAGS_START +  TRAINER_ANDREAS);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREHODOUGYM,FLAG_SET_COMPLETED,SUB_QUEST_3);
            Quest_Restorehodoucity_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_JUSTIN:
            break;
        case STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_JUSTIN:
            FlagSet(TRAINER_FLAGS_START +  TRAINER_JUSTIN);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREHODOUGYM,FLAG_SET_COMPLETED,SUB_QUEST_4);
            Quest_Restorehodoucity_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_JEFFREY:
            break;
        case STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_JEFFREY:
            FlagSet(TRAINER_FLAGS_START +  TRAINER_JEFFREY);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREHODOUGYM,FLAG_SET_COMPLETED,SUB_QUEST_5);
            Quest_Restorehodoucity_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_DAJUAN:
            break;
        case STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_DAJUAN:
            FlagSet(TRAINER_FLAGS_START +  TRAINER_DAJUAN);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREHODOUGYM,FLAG_SET_COMPLETED,SUB_QUEST_6);
            Quest_Restorehodoucity_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_JUAN:
            break;
        case STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_JUAN:
            FlagSet(TRAINER_FLAGS_START + TRAINER_JUAN);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREHODOUGYM,FLAG_SET_COMPLETED,SUB_QUEST_7);
            Quest_Restorehodoucity_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_JASON:
            break;
        case STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_JASON:
            FlagSet(TRAINER_FLAGS_START +  TRAINER_JASON);
            QuestMenu_GetSetSubquestState(QUEST_RESTOREHODOUGYM,FLAG_SET_COMPLETED,SUB_QUEST_8);
            Quest_Restorehodoucity_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_RESTOREHODOUGYM_REWARD:
            VarSet(VAR_QUEST_RESTOREHODOUGYM,FOUND_ALL_BLACKBELTS);
            QuestMenu_ScriptSetReward(QUEST_RESTOREHODOUGYM);
            break;
        case STATE_QUEST_RESTOREHODOUGYM_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_RESTOREHODOUGYM);
            break;
    }
}

// ***********************************************************************
// Cutscene: Housing Protest
// ***********************************************************************

void HousingProtest_BufferMostPowerfulAttackAndMove(void)
{
    enum Move move = MOVE_FLAMETHROWER;
    u32 movePower = GetMovePower(MOVE_NONE), usedIndex = 0, species = SPECIES_MAGMAR, trainer = TRAINER_HOUSINGPROTEST_B;

    for (u32 index = 0; index < PARTY_SIZE; index++)
    {
        const struct TrainerMon mon = gTrainers[GetCurrentDifficultyLevel()][trainer].party[index];

        if (SanitizeSpeciesId(mon.species) == SPECIES_NONE)
            break;

        for (u32 moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
        {
            u32 tempMove = mon.moves[moveIndex];
            u32 tempMovePower = GetMovePower(tempMove);

            if (tempMovePower <= movePower)
                continue;

            move = tempMove;
            movePower = tempMovePower;
            usedIndex = index;
            species = mon.species;
        }
    }

    VarSet(VAR_TEMP_0,species);
    Quest_Generic_LoadTrainersMonToOWVar(trainer,usedIndex,VAR_OBJ_GFX_ID_0,&gTrainers[0][0],TRAINERS_COUNT);
    StringCopy(gStringVar1,GetSpeciesName(species));
    StringCopy(gStringVar2,GetMoveName(move));
}

// ***********************************************************************
// Cutscene: Let's Grab Lunch
// ***********************************************************************

void LetsGrabLunch_IncrementStoryVariable(void)
{
    if (VarGet(VAR_STORYLINE_STATE) != STORY_BAIYA_EXPLAIN_RESTORATION)
        return;

    if (IsQuestCompletedState(QUEST_RESTOREZENZUGYM) || IsQuestCompletedState(QUEST_RESTOREESPULEEGYM) ||IsQuestCompletedState(QUEST_RESTOREHODOUGYM))
        VarSet(VAR_STORYLINE_STATE,STORY_RESTORATION_1_COMPLETE);
}

// ***********************************************************************
// Cutscene: Swagbag Continued
// ***********************************************************************

static u32 ReturnBadgeFromMap(void)
{
    switch (GetCurrentMap())
    {
        default: return 0;
        case MAP_MERMEREZA_CITY:
        case MAP_MERMEREZA_CITY_GYM:         return FLAG_BADGE01_GET;
        case MAP_TORA_TOWN:
        case MAP_TORA_TOWN_GYM:              return FLAG_BADGE02_GET;
        case MAP_PERLACIA_CITY:
        case MAP_PERLACIA_CITY_GYM_ENTRANCE: return FLAG_BADGE03_GET;
    }
}

void Script_ReturnBadgeFromMap(void)
{
    gSpecialVar_Result = ReturnBadgeFromMap();
}

void SpawnOliverForSwagbag(void)
{
    u32 localIdOliver = LOCALID_PLAYER - 2;
    u32 x = 0, y = 0, movementBehavior = 0, elevation = 0;

    switch (GetCurrentMap())
    {
        default: return;
        case MAP_MERMEREZA_CITY:
                 x = 30;
                 y = 25;
                 movementBehavior = MOVEMENT_TYPE_FACE_UP;
                 elevation = 3;
                 break;
        case MAP_TORA_TOWN:
                 x = 17;
                 y = 13;
                 movementBehavior = MOVEMENT_TYPE_FACE_UP;
                 elevation = 3;
                 break;
        case MAP_PERLACIA_CITY:
                 x = 20;
                 y = 25;
                 movementBehavior = MOVEMENT_TYPE_FACE_UP;
                 elevation = 3;
                 break;
        case MAP_MERMEREZA_CITY_GYM:
                 x = 4;
                 y = 28;
                 movementBehavior = MOVEMENT_TYPE_FACE_DOWN;
                 elevation = 3;
                 break;
        case MAP_TORA_TOWN_GYM:
                 x = 9;
                 y = 12;
                 movementBehavior = MOVEMENT_TYPE_FACE_DOWN;
                 elevation = 4;
                 break;
        case MAP_PERLACIA_CITY_GYM_ENTRANCE:
                 x = 9;
                 y = 9;
                 movementBehavior = MOVEMENT_TYPE_FACE_LEFT;
                 elevation = 3;
                 break;
    }
    SpawnSpecialObjectEventParameterized(OBJ_EVENT_GFX_OLIVER, movementBehavior, localIdOliver, x+MAP_OFFSET, y+MAP_OFFSET, elevation);
}

static bool8 ShouldPlayerGetDexnav(void)
{
    if (FlagGet(FLAG_SYS_APP_DEXNAV_GET))
        return FALSE;

    return (GetNumberOfBadges() == 2);
}

void Script_ShouldPlayerGetDexnav(void)
{
    gSpecialVar_Result = ShouldPlayerGetDexnav();
}
// ***********************************************************************
// Quest: Improv Battling
// ***********************************************************************

static bool8 Improvbattling_ShouldLeaderMoveOffStage(void)
{
    if (FlagGet(FLAG_TIMELINE_FALSE))
        return FALSE;

    if (IsQuestCompletedState(QUEST_IMPROVBATTLING) == FALSE)
        return FALSE;

    if (IsQuestActiveState(QUEST_RESTOREZENZUGYM) == FALSE)
        return FALSE;

    if (QuestMenu_GetSetSubquestState(QUEST_RESTOREZENZUGYM, FLAG_GET_COMPLETED, SUB_QUEST_3))
        return FALSE;

    return TRUE;
}

void Script_Improvbattling_ShouldLeaderMoveOffStage(void)
{
    gSpecialVar_Result = Improvbattling_ShouldLeaderMoveOffStage();
}

static u32 Improvbattling_ReturnValueFromProgress(void)
{
    if (VarGet(VAR_STORYLINE_STATE) >= STORY_WON_FINALS)
        return CHECK_QUEST_IMPROVBATTLING_IS_CHAMPION;

    if (FlagGet(FLAG_BADGE05_GET))
        return CHECK_QUEST_IMPROVBATTLING_HAS_BEATEN_NERIENE;

    return CHECK_QUEST_IMPROVBATTLING_HAS_NOT_BEATEN_NERIENE;
}

void Script_Improvbattling_ReturnValueFromProgress(void)
{
    gSpecialVar_Result = Improvbattling_ReturnValueFromProgress();
}

void DebugQuest_ImprovBattling(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_IMPROVBATTLING_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            break;
        case STATE_QUEST_IMPROVBATTLING_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_IMPROVBATTLING);
            SetTrainerDiscovered(TRAINER_IMPROV_1);
            break;
        case STATE_QUEST_IMPROVBATTLING_DEFEATED_A:
            FlagSet(TRAINER_FLAGS_START + TRAINER_IMPROV_1);
            break;
        case STATE_QUEST_IMPROVBATTLING_DEFEATED_B:
            FlagSet(TRAINER_FLAGS_START + TRAINER_IMPROV_2);
            break;
        case STATE_QUEST_IMPROVBATTLING_COMPLETED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_IMPROV_3);
            QuestMenu_ScriptSetComplete(QUEST_IMPROVBATTLING);
            break;
        case STATE_QUEST_IMPROVBATTLING_BEFORE_ZENZU_RECRUIT:
            QuestMenu_SetupQuestState(QUEST_RESTOREZENZUGYM,STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_IMPROV_BATTLING);
            break;
        case STATE_QUEST_IMPROVBATTLING_AFTER_ZENZU_RECRUIT:
        case STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_NOT_STARTED:
            QuestMenu_SetupQuestState(QUEST_RESTOREZENZUGYM,STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_IMPROV_BATTLING);
            break;
        case STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_STARTED:
            SetTrainerDiscovered(TRAINER_IMPROV_4);
            break;
        case STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_DEFEATED_X:
            FlagSet(TRAINER_FLAGS_START + TRAINER_IMPROV_4);
            break;
        case STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_DEFEATED_Y:
            FlagSet(TRAINER_FLAGS_START + TRAINER_IMPROV_5);
            break;
        case STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_COMPLETED:
            FlagSet(TRAINER_FLAGS_START + TRAINER_IMPROV_6);
            break;
    }
}

// ***********************************************************************
// Quest: Teach A Trainer To Fish
// ***********************************************************************

bool8 Quest_TeachATrainerToFish_IsPerfectCast(void)
{
    if (IsQuestActiveState(QUEST_TEACHATRAINERTOFISH) == FALSE)
        return FALSE;

    return Quest_TeachATrainerToFish_ArePerfectCastComponentsSet();
}

bool8 Quest_TeachATrainerToFish_IsMaxStreakAndPerfectCast(void)
{
    if (gChainFishingDexNavStreak < MAX_u8)
        return FALSE;

    return (Quest_TeachATrainerToFish_IsPerfectCast());
}

void Quest_TeachATrainerToFish_RecordEnemy(void)
{
    if ((gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return;

    if (gIsFishingEncounter == FALSE)
        return;

    enum Species species = SPECIES_NONE;

    for (u32 enemyPartyIndex = 0; enemyPartyIndex < PARTY_SIZE; enemyPartyIndex++)
    {
        if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][enemyPartyIndex],MON_DATA_IS_SHINY) == FALSE)
            continue;

        species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][enemyPartyIndex],MON_DATA_SPECIES);
        break;
    }

    if (species == SPECIES_NONE)
        return;

    VarSet(VAR_QUEST_TEACHATRAINERTOFISH,species);
}

static bool8 Quest_TeachATrainerToFish_ShouldRunExclaim(void)
{
    if (IsQuestActiveState(QUEST_TEACHATRAINERTOFISH) == FALSE)
        return FALSE;

    return (VarGet(VAR_QUEST_TEACHATRAINERTOFISH) != SPECIES_NONE);
}

bool8 Quest_TeachATrainerToFish_TryRunExclaimScript(void)
{
    if (Quest_TeachATrainerToFish_ShouldRunExclaim() == FALSE)
        return FALSE;

    ScriptContext_SetupScript(TeachATrainerToFish_Dialogue_PlayerExclaimShiny);

    return TRUE;
}

void DebugQuest_Teachatrainertofish(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_TEACHATRAINERTOFISH_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            break;
        case STATE_QUEST_TEACHATRAINERTOFISH_STARTED_QUEST:
        case STATE_QUEST_TEACHATRAINERTOFISH_STILL_HUNTING:
            gSaveBlock3Ptr->hasSeenGuide[GUIDE_FISHING] = TRUE;
            QuestMenu_ScriptSetActive(QUEST_TEACHATRAINERTOFISH);
            AddBagItem(ITEM_FISHING_ROD,1);
            break;
        case STATE_QUEST_TEACHATRAINERTOFISH_REWARD:
            QuestMenu_ScriptSetReward(QUEST_TEACHATRAINERTOFISH);
            VarSet(VAR_QUEST_TEACHATRAINERTOFISH,SPECIES_DONDOZO);
            break;
        case STATE_QUEST_TEACHATRAINERTOFISH_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_TEACHATRAINERTOFISH);
            AddBagItem(ITEM_QUEST_TEACHATRAINERTOFISH_REWARD,1);
            break;
    }
}

// ***********************************************************************
// Quest: Wildfire Risk
// ***********************************************************************

static const u16 treeFlags[] =
{
    [RESIDO_TREE_HALERBA_WILDS_1] = FLAG_TREE_HALERBAWILDS_1,
    [RESIDO_TREE_HALERBA_WILDS_2] = FLAG_TREE_HALERBAWILDS_2,
    [RESIDO_TREE_NAVAL_BASE_1] = FLAG_TREE_NAVAL_BASE_1,
    [RESIDO_TREE_NAVAL_BASE_2] = FLAG_TREE_NAVAL_BASE_2,
    [RESIDO_TREE_NAVAL_BASE_3] = FLAG_TREE_NAVAL_BASE_3,
    [RESIDO_TREE_ROUTE3_1] = FLAG_TREE_ROUTE3_1,
    [RESIDO_TREE_ROUTE3_2] = FLAG_TREE_ROUTE3_2,
};

void Quest_Wildfirerisk_RegrowTreeIfQuestIncomplete(void)
{
    if (IsQuestCompletedState(QUEST_WILDFIRERISK))
        return;

    for (u32 treeIndex = 0; treeIndex < ARRAY_COUNT(treeFlags) ; treeIndex++)
        FlagClear(treeFlags[treeIndex]);
}

void Quest_Wildfirerisk_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_WILDFIRERISK);
}

void Quest_Wildfirerisk_CompleteSubquestForTree(void)
{
    if (IsQuestCompletedState(QUEST_WILDFIRERISK))
        return;

    u32 limit = QUEST_WILDFIRERISK_SUB_COUNT + 1;
    u32 treeIndex = limit;
    u32 flag = GetObjectFlagFromLocalId(gSpecialVar_LastTalked);

    for (treeIndex = 0; treeIndex < ARRAY_COUNT(treeFlags) ; treeIndex++)
    {
        if (flag != treeFlags[treeIndex])
            continue;

        break;
    }

    if (treeIndex == limit)
        return;

    QuestMenu_GetSetSubquestState(QUEST_WILDFIRERISK, FLAG_SET_COMPLETED, treeIndex);

    if (IsQuestActiveState(QUEST_WILDFIRERISK) == FALSE)
        return;

    Quest_Wildfirerisk_CountRemainingSubquestsTryProgressReward();
}

void DebugQuest_Wildfirerisk(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_WILDFIRERISK_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            break;
        case STATE_QUEST_WILDFIRERISK_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_WILDFIRERISK);
            AddBagItem(ITEM_QUEST_WILDFIRERISK_TM,1);
            break;
        case STATE_QUEST_WILDFIRERISK_CUT_HALERBA_BRUSH:
            QuestMenu_GetSetSubquestState(QUEST_WILDFIRERISK, FLAG_SET_COMPLETED, RESIDO_TREE_HALERBA_WILDS_1);
            QuestMenu_GetSetSubquestState(QUEST_WILDFIRERISK, FLAG_SET_COMPLETED, RESIDO_TREE_HALERBA_WILDS_2);
            Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_WILDFIRERISK);
            break;
        case STATE_QUEST_WILDFIRERISK_CUT_NAVAL_BASE_BRUSH:
            QuestMenu_GetSetSubquestState(QUEST_WILDFIRERISK, FLAG_SET_COMPLETED, RESIDO_TREE_NAVAL_BASE_1);
            QuestMenu_GetSetSubquestState(QUEST_WILDFIRERISK, FLAG_SET_COMPLETED, RESIDO_TREE_NAVAL_BASE_2);
            QuestMenu_GetSetSubquestState(QUEST_WILDFIRERISK, FLAG_SET_COMPLETED, RESIDO_TREE_NAVAL_BASE_3);
            Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_WILDFIRERISK);
            break;
        case STATE_QUEST_WILDFIRERISK_CUT_ROUTE3_BRUSH:
            QuestMenu_GetSetSubquestState(QUEST_WILDFIRERISK, FLAG_SET_COMPLETED, RESIDO_TREE_ROUTE3_1);
            QuestMenu_GetSetSubquestState(QUEST_WILDFIRERISK, FLAG_SET_COMPLETED, RESIDO_TREE_ROUTE3_2);
            Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_WILDFIRERISK);
            break;
        case STATE_QUEST_WILDFIRERISK_REWARD:
            QuestMenu_ScriptSetReward(QUEST_WILDFIRERISK);
            break;
        case STATE_QUEST_WILDFIRERISK_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_WILDFIRERISK);
            AddBagItem(ITEM_QUEST_WILDFIRERISK_REWARD,1);
            break;
    }
}

// ***********************************************************************
// Quest: Hang 20
// ***********************************************************************
// * take index from the overall list
// * get the species Id from that index
// * create the pokemon in the opposing party
// * create the object sprite from that pokemon
// * depending on encounter type, the pokemon will do a series of movmement and attack the player

struct WildGauntletData
{
    enum WildPokemonArea encounterType;
    u8 index;
    enum Species species;
    s16 x;
    s16 y;
    u8 elevation;
};

const struct WildGauntletData cresaltaGauntletData[CRESALTA_MON_COUNT] =
{
    [CRESALTA_MON_BERRY_0_1] =
    {
        .encounterType = WILD_AREA_BERRY_TREES,
        .index = 0,
        .x = 22,
        .y = 9,
        .elevation = 3,

    },
    [CRESALTA_MON_BERRY_0_2] =
    {
        .encounterType = WILD_AREA_BERRY_TREES,
        .index = 0,
        .x = 26,
        .y = 8,
        .elevation = 3,

    },
    [CRESALTA_MON_BERRY_10_3] =
    {
        .encounterType = WILD_AREA_BERRY_TREES,
        .index = 10,
        .x = 18,
        .y = 9,
        .elevation = 3,

    },
    [CRESALTA_MON_WATER_0_4] =
    {
        .encounterType = WILD_AREA_WATER,
        .index = 0,
        .x = 29,
        .y = 1,
        .elevation = 1,

    },
    [CRESALTA_MON_PHENOMENON_0_5] =
    {
        .encounterType = WILD_AREA_PHENOMENON,
        .index = 0,
        .x = 17,
        .y = 2,
        .elevation = 3,

    },
    [CRESALTA_MON_LAND_0_6] =
    {
        .encounterType = WILD_AREA_LAND,
        .index = 0,
        .x = 26,
        .y = 8,
        .elevation = 3,

    },
    [CRESALTA_MON_LAND_12_7] =
    {
        .encounterType = WILD_AREA_LAND,
        .index = 12,
        .x = 22,
        .y = 9,
        .elevation = 3,

    },
    [CRESALTA_MON_WATER_0_8] =
    {
        .encounterType = WILD_AREA_WATER,
        .index = 0,
        .x = 22,
        .y = 0,
        .elevation = 1,

    },
    [CRESALTA_MON_ROCK_SMASH_0_9] =
    {
        .encounterType = WILD_AREA_ROCKS,
        .index = 0,
        .x = 25,
        .y = 6,
        .elevation = 3,

    },
    [CRESALTA_MON_FISHING_0_10] =
    {
        .encounterType = WILD_AREA_FISHING,
        .index = 0,
        .x = 20,
        .y = 2,
        .elevation = 1,

    },
    [CRESALTA_MON_FLYING_17_11] =
    {
        .encounterType = WILD_AREA_FLY_MONS,
        .index = 17,
        .x = 22,
        .y = 6,
        .elevation = 3,

    },
    [CRESALTA_MON_FLYING_19_12] =
    {
        .encounterType = WILD_AREA_FLY_MONS,
        .index = 19,
        .x = 22,
        .y = 6,
        .elevation = 3,

    },
    [CRESALTA_MON_FISHING_14_13] =
    {
        .encounterType = WILD_AREA_FISHING,
        .index = 14,
        .x = 20,
        .y = 2,
        .elevation = 1,

    },
    [CRESALTA_MON_WATER_0_14] =
    {
        .encounterType = WILD_AREA_WATER,
        .index = 0,
        .x = 20,
        .y = 2,
        .elevation = 1,

    },
    [CRESALTA_MON_WATER_16_15] =
    {
        .species = SPECIES_PALAFIN_HERO,
        .encounterType = WILD_AREA_WATER,
        .index = 16,
        .x = 20,
        .y = 2,
        .elevation = 1,
    },
};

static enum Species Quest_Hang20_GetWildSpecies(const struct WildPokemonInfo *wildMonInfo, enum CresaltaMonProgress progress, enum WildPokemonArea area, u32 index)
{
    if (cresaltaGauntletData[progress].species != SPECIES_NONE)
        return cresaltaGauntletData[progress].species;

    return wildMonInfo->wildPokemon[index].species;
}

void Quest_Hang20_GenerateWildBattle(void)
{
    u32 progress = min(VarGet(VAR_DEFEATED_CRESALTA_VISTA_COUNT),CRESALTA_MON_COUNT);
    enum WildPokemonArea area = cresaltaGauntletData[progress].encounterType;
    u32 index = cresaltaGauntletData[progress].index;

    const struct WildPokemonInfo *wildMonInfo = GetWildPokemonInfoFromHeaderId(area);
    enum Species species = Quest_Hang20_GetWildSpecies(wildMonInfo, progress, area, index);
    u32 level = min((ChooseWildMonLevel(wildMonInfo->wildPokemon, index, area) +  progress),MAX_LEVEL);

    CreateWildMon(species,level);
};

void ResetDefeatedCresaltaVista(void)
{
    VarSet(VAR_DEFEATED_CRESALTA_VISTA_COUNT,0);
}

void CountDefeatedCresaltaVista(void)
{
    if (GetCurrentMap() != MAP_CRESALTA_VISTA)
        return;

    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        return;

    if (IsQuestActiveState(QUEST_HANG20) == FALSE)
        return;

    u32 defeatedCresaltaVistaCount = VarGet(VAR_DEFEATED_CRESALTA_VISTA_COUNT);
    VarSet(VAR_DEFEATED_CRESALTA_VISTA_COUNT,++defeatedCresaltaVistaCount);

    if (defeatedCresaltaVistaCount >=QUEST_HANG20_REQUIRED_WINS)
        QuestMenu_ScriptSetReward(QUEST_HANG20);
}

void Quest_Hang20_SetObjectId(void)
{
    enum Species species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0],MON_DATA_SPECIES);
    u32 modifier = 0, objectIdGfx = 0;

    if (IsOverworldMonShiny())
        modifier += OBJ_EVENT_MON_SHINY;

    if (IsOverworldMonFemale())
        modifier += OBJ_EVENT_MON_FEMALE;

    objectIdGfx = (species + modifier + OBJ_EVENT_MON);
    VarSet(VAR_OBJ_GFX_ID_0,objectIdGfx);
}

void Quest_Hang20_MoveObject(void)
{
    u32 progress = min(VarGet(VAR_DEFEATED_CRESALTA_VISTA_COUNT),CRESALTA_MON_COUNT);
    u32 x = cresaltaGauntletData[progress].x + 0;
    u32 y = cresaltaGauntletData[progress].y + 0;
    u32 elevation = cresaltaGauntletData[progress].elevation;

    VarSet(VAR_0x8009,x);
    VarSet(VAR_0x8008,y);
    VarSet(VAR_0x8007,elevation);
}

void Quest_Hang20_PlayMonCry(void)
{
    enum Species species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0],MON_DATA_SPECIES);
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

void Quest_Hang20_BufferLastSpecies(void)
{
    u32 progress = min(VarGet(VAR_DEFEATED_CRESALTA_VISTA_COUNT),CRESALTA_MON_COUNT);
    progress--;

    enum WildPokemonArea area = cresaltaGauntletData[progress].encounterType;
    u32 index = cresaltaGauntletData[progress].index;
    const struct WildPokemonInfo *wildMonInfo = GetWildPokemonInfoFromHeaderId(area);
    enum Species species = Quest_Hang20_GetWildSpecies(wildMonInfo, progress, area, index);
    StringCopy(gStringVar1,GetSpeciesName(species));
}

static bool8 Quest_Hang20_IsEnemyFromWater(void)
{
    u32 progress = min(VarGet(VAR_DEFEATED_CRESALTA_VISTA_COUNT),CRESALTA_MON_COUNT);
    enum WildPokemonArea area = cresaltaGauntletData[progress].encounterType;
    return (area == WILD_AREA_WATER || area == WILD_AREA_FISHING || area == WILD_AREA_PHENOMENON);
}

void Script_Quest_Hang20_IsEnemyFromWater(void)
{
    gSpecialVar_Result = Quest_Hang20_IsEnemyFromWater();
}

void DebugQuest_Hang20(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_HANG20_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            break;
        case STATE_QUEST_HANG20_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_HANG20);
            AddBagItem(ITEM_QUEST_HANG20_TM,1);
            break;
        case STATE_QUEST_HANG20_REWARD:
            VarSet(VAR_DEFEATED_CRESALTA_VISTA_COUNT,QUEST_HANG20_REQUIRED_WINS);
            QuestMenu_ScriptSetReward(QUEST_HANG20);
            break;
        case STATE_QUEST_HANG20_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_HANG20);
            AddBagItem(ITEM_QUEST_HANG20_REWARD,1);
            break;
    }
}

// ***********************************************************************
// Quest: Cultural Purity
// ***********************************************************************

bool8 Quest_CulturalPurity_IsPlayerReadyForLevelA(void)
{
    if (gPartiesCount[B_TRAINER_PLAYER] == 1)
        return TRUE;

    bool32 typesList[NUMBER_OF_MON_TYPES];
    u32 typeCount = 0;

    for (u32 typeIndex = 0; typeIndex < NUMBER_OF_MON_TYPES; typeIndex++)
        typesList[typeIndex] = FALSE;

    for (u32 partyIndex = 0; partyIndex < PARTY_SIZE; partyIndex++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][partyIndex];
        enum Species species = GetMonData(mon,MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_EGG)
            continue;

        if (species == SPECIES_NONE)
            continue;

        for (u32 slot = 0; slot < TYPES_PER_MON; slot++)
            typesList[GetSpeciesType(species,slot)] = TRUE;
    }

    for (u32 typeIndex = 0; typeIndex < NUMBER_OF_MON_TYPES; typeIndex++)
    {
        if (typesList[typeIndex] == TRUE)
            typeCount++;
    }

    return (typeCount < 3);
}

void Script_Quest_CulturalPurity_IsPlayerReadyForLevelA(void)
{
    gSpecialVar_Result = Quest_CulturalPurity_IsPlayerReadyForLevelA();
}

bool8 Quest_CulturalPurity_HasDefeatedAllPeonsLevelA(void)
{
    if (FlagGet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERA1) == FALSE)
        return FALSE;

    if (FlagGet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERA2) == FALSE)
        return FALSE;

    if (FlagGet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERA3) == FALSE)
        return FALSE;

    return TRUE;
}

void Script_Quest_CulturalPurity_HasDefeatedAllPeonsLevelA(void)
{
    gSpecialVar_Result = Quest_CulturalPurity_HasDefeatedAllPeonsLevelA();
}

bool8 Quest_CulturalPurity_IsPlayerReadyForLevelB(void)
{
    if (Quest_CulturalPurity_IsPlayerReadyForLevelA() == FALSE)
        return FALSE;

    for (u32 partyIndex = 0; partyIndex < PARTY_SIZE; partyIndex++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][partyIndex];
        enum Species species = GetMonData(mon,MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_EGG)
            continue;

        if (species == SPECIES_NONE)
            continue;

        enum Item item = GetMonData(mon,MON_DATA_HELD_ITEM);
        if (item != ITEM_NONE)
            return FALSE;
    }
    return TRUE;
}

void Script_Quest_CulturalPurity_IsPlayerReadyForLevelB(void)
{
    gSpecialVar_Result = Quest_CulturalPurity_IsPlayerReadyForLevelB();
}

void Quest_CulturalPurity_LoadShinzoMon(void)
{
    u32 trainerId = PARTNER_SHINZO;
    u32 index = SHINZO_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);

    Quest_Generic_LoadTrainersMonToOWVar(trainerId,index,VAR_OBJ_GFX_ID_0,&gBattlePartners[0][0],PARTNER_COUNT);
}

void Quest_CulturalPurity_BufferShinzoMonName(void)
{
    u32 trainerId = PARTNER_SHINZO;
    u32 index = SHINZO_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);

    StringCopy(gStringVar1,GetSpeciesName(mon.species));
}

void Quest_CulturalPurity_GetShinzoMonCry(void)
{
    u32 trainerId = PARTNER_SHINZO;
    u32 index = SHINZO_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

void Quest_CulturalPurity_BufferCostLevelB(void)
{
    ConvertIntToDecimalStringN(gStringVar2, COST_QUEST_CULTURAL_PURITY_B, STR_CONV_MODE_LEFT_ALIGN, CountDigits(COST_QUEST_CULTURAL_PURITY_B));
}

bool8 Quest_CulturalPurity_HasDefeatedAllPeonsLevelB(void)
{
    if (FlagGet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERB1) == FALSE)
        return FALSE;

    if (FlagGet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERB2) == FALSE)
        return FALSE;

    return TRUE;
}

void Script_Quest_CulturalPurity_HasDefeatedAllPeonsLevelB(void)
{
    gSpecialVar_Result = Quest_CulturalPurity_HasDefeatedAllPeonsLevelB();
}

void Quest_CulturalPurity_BufferCostLevelC(void)
{
    ConvertIntToDecimalStringN(gStringVar2, COST_QUEST_CULTURAL_PURITY_C, STR_CONV_MODE_LEFT_ALIGN, CountDigits(COST_QUEST_CULTURAL_PURITY_C));
}

bool8 Quest_CulturalPurity_IsPlayerReadyForLevelC(void)
{
    if (Quest_CulturalPurity_IsPlayerReadyForLevelA() == FALSE)
        return FALSE;

    if (Quest_CulturalPurity_IsPlayerReadyForLevelB() == FALSE)
        return FALSE;

    for (u32 partyIndex = 0; partyIndex < PARTY_SIZE; partyIndex++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][partyIndex];
        enum Species species = GetMonData(mon,MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_EGG)
            continue;

        if (species == SPECIES_NONE)
            continue;

        u32 matchingMoves = 0;

        for (u32 typeIndex = 0; typeIndex < TYPES_PER_MON; typeIndex++)
        {
            enum Type type = GetSpeciesType(species,typeIndex);

            for (u32 moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
            {
                enum Move move = GetMonData(mon,MON_DATA_MOVE1 + moveIndex);

                if (GetMoveType(move) == type)
                    matchingMoves++;
            }
        }
        if (matchingMoves < 2)
            return FALSE;
    }
    return TRUE;
}

void Script_Quest_CulturalPurity_IsPlayerReadyForLevelC(void)
{
    gSpecialVar_Result = Quest_CulturalPurity_IsPlayerReadyForLevelC();
}

void Quest_CulturalPurity_BufferCostRacks(void)
{
    ConvertIntToDecimalStringN(gStringVar1, COST_QUEST_CULTURAL_PURITY_C_TRUNCATED, STR_CONV_MODE_LEFT_ALIGN, CountDigits(COST_QUEST_CULTURAL_PURITY_C_TRUNCATED));
}

bool8 Quest_CulturalPurity_IsPlayerReadyForLevelD(void)
{
    if (Quest_CulturalPurity_IsPlayerReadyForLevelA() == FALSE)
        return FALSE;

    if (Quest_CulturalPurity_IsPlayerReadyForLevelB() == FALSE)
        return FALSE;

    if (Quest_CulturalPurity_IsPlayerReadyForLevelC() == FALSE)
        return FALSE;

    struct Pokemon tempMon;

    for (u32 boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (u32 boxPosition = 0; boxPosition < IN_BOX_COUNT; boxPosition++)
        {
            BoxMonAtToMon(boxId, boxPosition, &tempMon);

            if (GetMonData(&tempMon,MON_DATA_SPECIES_OR_EGG) == SPECIES_NONE)
                continue;

            return FALSE;
        }
    }
    return TRUE;
}

void Script_Quest_CulturalPurity_IsPlayerReadyForLevelD(void)
{
    gSpecialVar_Result = Quest_CulturalPurity_IsPlayerReadyForLevelD();
}

void DebugQuest_CulturalPurity(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_CULTURAL_PURITY_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            break;
        case STATE_QUEST_CULTURAL_PURITY_STARTED_QUEST:
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_QUEST_1_NOT_STARTED);
            Buzzr_MarkZapAsRead(ZAP_QUEST_CULTURAL_PURITY_AD3);
            AddBagItem(ITEM_QUEST_CULTURALPURITY_1,1);
            QuestMenu_ScriptSetActive(QUEST_CULTURALPURITY);
            break;
        case STATE_QUEST_CULTURAL_PURITY_ASKED_DONATE_LEVEL_A:
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_PAYWALL_A);
            break;
        case STATE_QUEST_CULTURAL_PURITY_STARTED_LEVEL_A:
            RemoveMoney(&gSaveBlock1Ptr->money,COST_QUEST_CULTURAL_PURITY_A);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_OPEN_A);
            break;
        case STATE_QUEST_CULTURAL_PURITY_DEFEATED_A1:
            FlagSet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERA1);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_DEFEATED_A1);
            break;
        case STATE_QUEST_CULTURAL_PURITY_DEFEATED_A2:
            FlagSet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERA2);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_DEFEATED_A2);
            break;
        case STATE_QUEST_CULTURAL_PURITY_DEFEATED_A3:
            FlagSet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERA3);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_DEFEATED_A3);
            break;
        case STATE_QUEST_CULTURAL_PURITY_CLEARED_LEVEL_A:
            FlagSet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERA4);
            RemoveBagItem(ITEM_QUEST_CULTURALPURITY_1,1);
            AddBagItem(ITEM_QUEST_CULTURALPURITY_2,1);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_READY_FOR_B);
            break;
        case STATE_QUEST_CULTURAL_PURITY_ASKED_DONATE_LEVEL_B:
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_PAYWALL_B);
            break;
        case STATE_QUEST_CULTURAL_PURITY_STARTED_LEVEL_B:
            RemoveMoney(&gSaveBlock1Ptr->money,COST_QUEST_CULTURAL_PURITY_B);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_OPEN_B);
            RemoveBagItem(ITEM_QUEST_CULTURALPURITY_2,1);
            AddBagItem(ITEM_QUEST_CULTURALPURITY_3,1);
            break;
        case STATE_QUEST_CULTURAL_PURITY_DEFEATED_B1:
            FlagSet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERB1);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_DEFEATED_B1);
            break;
        case STATE_QUEST_CULTURAL_PURITY_DEFEATED_B2:
            FlagSet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERB2);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_DEFEATED_B2);
            break;
        case STATE_QUEST_CULTURAL_PURITY_CLEARED_LEVEL_B:
            FlagSet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERB3);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_READY_FOR_C);
            break;
        case STATE_QUEST_CULTURAL_PURITY_ASKED_DONATE_LEVEL_C:
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_PAYWALL_C);
            break;
        case STATE_QUEST_CULTURAL_PURITY_STARTED_LEVEL_C:
            RemoveMoney(&gSaveBlock1Ptr->money,COST_QUEST_CULTURAL_PURITY_C);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_OPEN_C);
            RemoveBagItem(ITEM_QUEST_CULTURALPURITY_3,1);
            AddBagItem(ITEM_QUEST_CULTURALPURITY_4,1);
            break;
        case STATE_QUEST_CULTURAL_PURITY_CLEARED_LEVEL_C:
            FlagSet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERC1);
            FlagSet(TRAINER_FLAGS_START + TRAINER_BACKROOMTRAINERC2);
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_READY_FOR_D);
            break;
        case STATE_QUEST_CULTURAL_PURITY_CHALLENGED_LEADER:
            VarSet(VAR_CULTURAL_PURITY,CULTURAL_PURITY_CHALLENGED_LEADER);
            SetTrainerDiscovered(TRAINER_CULTHOUSEGUARD);
            SetTrainerDiscovered(TRAINER_CULTLEADER);
            break;
        case STATE_QUEST_CULTURAL_PURITY_REWARD:
            FlagSet(TRAINER_FLAGS_START + TRAINER_CULTHOUSEGUARD);
            FlagSet(TRAINER_FLAGS_START + TRAINER_CULTLEADER);
            QuestMenu_ScriptSetReward(QUEST_CULTURALPURITY);
            break;
        case STATE_QUEST_CULTURAL_PURITY_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_CULTURALPURITY);
            RemoveBagItem(ITEM_QUEST_CULTURALPURITY_4,1);
            break;
    }
}

void Quest_HybridCulture_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_HYBRIDCULTURE);
}

static bool8 Quest_HybridCulture_IsSunset(void)
{
    return GetTime_IsBetweenHours(DAY_HOUR_END,NIGHT_HOUR_BEGIN);
}

static bool8 Quest_HybridCulture_IsSunrise(void)
{
    return GetTime_IsBetweenHours(NIGHT_HOUR_END,MORNING_HOUR_MIDDLE);
}

void Script_Quest_HybridCulture_IsSunset(void)
{
    gSpecialVar_Result = Quest_HybridCulture_IsSunset();
}

void Script_Quest_HybridCulture_IsSunrise(void)
{
    gSpecialVar_Result = Quest_HybridCulture_IsSunrise();
}

static void BufferSunTimes(u32 begin, u32 end)
{
    FormatGivenTimeForOutput(gStringVar1,begin,0);
    FormatGivenTimeForOutput(gStringVar2,end,0);
}

void BufferSunriseTimes(void)
{
    BufferSunTimes(NIGHT_HOUR_END,MORNING_HOUR_MIDDLE);
}

void BufferSunsetTimes(void)
{
    BufferSunTimes(DAY_HOUR_END,NIGHT_HOUR_BEGIN);
}

static bool8 Quest_HybridCulture_ShouldStartAttraction(enum HybridCultureAttractions attractionIndex)
{
    enum QuestIdList quest = QUEST_HYBRIDCULTURE;
    if (QuestMenu_GetSetQuestState(quest,FLAG_GET_ACTIVE) == FALSE)
        return FALSE;

    return (QuestMenu_GetSetSubquestState(quest,FLAG_GET_COMPLETED,attractionIndex) == FALSE);
}

void Script_Quest_HybridCulture_ShouldStartAttraction1(enum HybridCultureAttractions attractionIndex)
{
    gSpecialVar_Result = Quest_HybridCulture_ShouldStartAttraction(ATTRACTION_PIOCA_BRIDGE_SUNRISE);
}
void Script_Quest_HybridCulture_ShouldStartAttraction2(enum HybridCultureAttractions attractionIndex)
{
    gSpecialVar_Result = Quest_HybridCulture_ShouldStartAttraction(ATTRACTION_ROUTE12_BIRDS);
}
void Script_Quest_HybridCulture_ShouldStartAttraction3(enum HybridCultureAttractions attractionIndex)
{
    gSpecialVar_Result = Quest_HybridCulture_ShouldStartAttraction(ATTRACTION_MERMEREZA_TACO);
}
void Script_Quest_HybridCulture_ShouldStartAttraction4(enum HybridCultureAttractions attractionIndex)
{
    gSpecialVar_Result = Quest_HybridCulture_ShouldStartAttraction(ATTRACTION_CHAPEL_OF_CHIMES);
}
void Script_Quest_HybridCulture_ShouldStartAttraction5(enum HybridCultureAttractions attractionIndex)
{
    gSpecialVar_Result = Quest_HybridCulture_ShouldStartAttraction(ATTRACTION_SUNSET_HIKE);
}

void CulturalPurity_BufferMonAndAttack(void)
{
    enum ResidoTrainerIds trainer = TRAINER_SHINZO_2;
    u32 index = 2;
    u32 rows = TRAINERS_COUNT;
    const struct Trainer *trainers = &gTrainers[0][0];

    index = Quest_Generic_GetIndexForMonTrainer(trainer,index,trainers,rows);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainer,index,trainers,rows);

    enum Species species = mon.species;
    enum Move move = mon.moves[0];
    s32 movePower = -1;

    for (u32 moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
    {
        enum Move tempMove = mon.moves[moveIndex];
        u32 tempMovePower = GetMovePower(tempMove);

        if (tempMovePower <= movePower)
            continue;

        move = tempMove;
        movePower = tempMovePower;
    }

    Quest_Generic_LoadTrainersMonToOWVar(trainer,index,VAR_OBJ_GFX_ID_0,&gTrainers[0][0],TRAINERS_COUNT);
    VarSet(VAR_0x8007,species);
    StringCopy(gStringVar1,GetSpeciesName(species));
    StringCopy(gStringVar2,GetMoveName(move));
}

void DebugQuest_HybridCulture(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_HYBRID_CULTURE_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            QuestMenu_SetupQuestState(QUEST_HYBRIDCULTURE,STATE_QUEST_CULTURAL_PURITY_COMPLETE);
            break;
        case STATE_QUEST_HYBRID_CULTURE_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_HYBRIDCULTURE);
            Buzzr_MarkZapAsRead(ZAP_QUEST_HYBRID_CULTURE_LISTICLE_INTRO);
            break;
        case STATE_QUEST_HYBRID_CULTURE_BEFORE_SUNRISE:
            FakeRtc_ForwardTimeTo(NIGHT_HOUR_END, 0, 0);
            break;
        case STATE_QUEST_HYBRID_CULTURE_AFTER_SUNRISE:
            QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE, FLAG_SET_COMPLETED, SUB_QUEST_1);
            Quest_HybridCulture_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_HYBRID_CULTURE_BEFORE_BIRDS:
            break;
        case STATE_QUEST_HYBRID_CULTURE_DURING_BIRDS:
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_QUEST_HYBRID_CULTURE), FLAG_SET_SEEN);
            VarSet(VAR_HYBRID_CULTURE,HYBRID_CULTURE_HAS_CHALLENGED_POKEMON);
            break;
        case STATE_QUEST_HYBRID_CULTURE_AFTER_BIRDS:
            VarSet(VAR_HYBRID_CULTURE,HYBRID_CULTURE_HAS_DEFEATED_POKEMON);
            QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE, FLAG_SET_COMPLETED, SUB_QUEST_2);
            Quest_HybridCulture_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_HYBRID_CULTURE_BEFORE_LUNCH:
            break;
        case STATE_QUEST_HYBRID_CULTURE_AFTER_LUNCH:
            AddMoney(&gSaveBlock1Ptr->money,COST_QUEST_CULTURAL_PURITY_TOTAL);
            QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE, FLAG_SET_COMPLETED, SUB_QUEST_3);
            Quest_HybridCulture_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_HYBRID_CULTURE_BEFORE_EXPLORATION:
            break;
        case STATE_QUEST_HYBRID_CULTURE_AFTER_EXPLORATION:
            QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE, FLAG_SET_COMPLETED, SUB_QUEST_4);
            Quest_HybridCulture_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_HYBRID_CULTURE_BEFORE_HIKING:
            FakeRtc_ForwardTimeTo(DAY_HOUR_END, 0, 0);
            break;
        case STATE_QUEST_HYBRID_CULTURE_AFTER_HIKING:
            QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE, FLAG_SET_COMPLETED, SUB_QUEST_5);
            Quest_HybridCulture_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_CULTURAL_PURITY_REWARD:
            QuestMenu_ScriptSetReward(QUEST_HYBRIDCULTURE);
            break;
        case STATE_QUEST_CULTURAL_PURITY_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_HYBRIDCULTURE);
            break;
    }
}

// ***********************************************************************
// Cutscene: And We March On
// ***********************************************************************

void AndWeMarchOn_LoadTalaMon0(void)
{
    u32 trainerId = TRAINER_TALA;
    u32 index = 0;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    Quest_Generic_LoadTrainersMonToOWVar(trainerId,index,VAR_OBJ_GFX_ID_2,&gTrainers[0][0],TRAINERS_COUNT);
}

void AndWeMarchOn_LoadTalaMon1(void)
{
    u32 trainerId = TRAINER_TALA;
    u32 index = 1;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    Quest_Generic_LoadTrainersMonToOWVar(trainerId,index,VAR_OBJ_GFX_ID_3,&gTrainers[0][0],TRAINERS_COUNT);
}

void AndWeMarchOn_PlayTalaMon1Cry(void)
{
    u32 trainerId = TRAINER_TALA;
    u32 index = 0;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

void AndWeMarchOn_PlayTalaMon0Cry(void)
{
    u32 trainerId = TRAINER_TALA;
    u32 index = 1;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

void AndWeMarchOn_LoadParadeKidMon0(void)
{
    u32 trainerId = TRAINER_1A2CA162;
    u32 index = 0;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    Quest_Generic_LoadTrainersMonToOWVar(trainerId,index,VAR_OBJ_GFX_ID_0,&gTrainers[0][0],TRAINERS_COUNT);
}

void AndWeMarchOn_LoadParadeKidMon1(void)
{
    u32 trainerId = TRAINER_1A2CA162;
    u32 index = 1;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    Quest_Generic_LoadTrainersMonToOWVar(trainerId,index,VAR_OBJ_GFX_ID_1,&gTrainers[0][0],TRAINERS_COUNT);
}

void AndWeMarchOn_PlayParadeKidMon1Cry(void)
{
    u32 trainerId = TRAINER_1A2CA162;
    u32 index = 0;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

void AndWeMarchOn_PlayParadeKidMon0Cry(void)
{
    u32 trainerId = TRAINER_1A2CA162;
    u32 index = 0;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

void AndWeMarchOn_BufferAttacks(void)
{
    enum ResidoTrainerIds trainer = TRAINER_TALA;
    u32 rows = TRAINERS_COUNT;
    const struct Trainer *trainers = &gTrainers[0][0];
    enum Move move[2];

    for (u32 index = 0; index < 2; index++)
    {
        u32 calcIndex = Quest_Generic_GetIndexForMonTrainer(trainer,index,trainers,rows);
        const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainer,calcIndex,trainers,rows);

        move[index] = mon.moves[0];
        s32 movePower = -1;

        for (u32 moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
        {
            enum Move tempMove = mon.moves[moveIndex];
            u32 tempMovePower = GetMovePower(tempMove);

            if (tempMovePower <= movePower)
                continue;

            move[index] = tempMove;
            movePower = tempMovePower;
        }
    }

    StringCopy(gStringVar1,GetMoveName(move[0]));
    StringCopy(gStringVar2,GetMoveName(move[1]));
}

// ***********************************************************************
// Cutscene: Manhunt
// ***********************************************************************

void Manhunt_LoadCharlotteMon(void)
{
    u32 trainerId = PARTNER_CHARLOTTE;
    u32 index = CHARLOTTE_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);

    Quest_Generic_LoadTrainersMonToOWVar(trainerId,index,VAR_OBJ_GFX_ID_0,&gBattlePartners[0][0],PARTNER_COUNT);
}

void Manhunt_BufferCharlotteMonName(void)
{
    u32 trainerId = PARTNER_CHARLOTTE;
    u32 index = CHARLOTTE_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);

    StringCopy(gStringVar1,GetSpeciesName(mon.species));
}

void Manhunt_GetCharlotteMonCry(void)
{
    u32 trainerId = PARTNER_CHARLOTTE;
    u32 index = CHARLOTTE_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

// ***********************************************************************
// Cutscene: Player Sleep
// ***********************************************************************

static bool8 ShouldPlayerSkipWakeUpTimeSelect(void)
{
    u32 storyline = VarGet(VAR_STORYLINE_STATE);

    if (storyline == STORY_NEED_SLEEP_BEFORE_FRANK)
        return TRUE;

    if (storyline == STORY_PRE_EARTHQUAKE)
        return TRUE;

    return FALSE;
}

void Script_ShouldPlayerSkipWakeUpTimeSelect(void)
{
    gSpecialVar_Result = ShouldPlayerSkipWakeUpTimeSelect();
}

// ***********************************************************************
// Cutscene: Let's Finish This
// ***********************************************************************

void Script_BufferNumberOfCompletedTakedownQuests(void)
{
    u32 count = 1;

    if (IsQuestCompletedState(QUEST_BREAKTHEINTERNET))
        count++;
    if (IsQuestCompletedState(QUEST_WAREHOUSEWARFARE))
        count++;
    if (IsQuestCompletedState(QUEST_PERSUASIVEPASSENGER))
        count++;

    switch (count)
    {
        default:StringCopy(gStringVar1,COMPOUND_STRING("Some"));
                break;
        case 2: StringCopy(gStringVar1,COMPOUND_STRING("Two"));
                break;
        case 3: StringCopy(gStringVar1,COMPOUND_STRING("Three"));
                break;
        case 4: StringCopy(gStringVar1,COMPOUND_STRING("Four"));
                break;
    }
}

// ***********************************************************************
// Cutscene: There Can Only Be One
// ***********************************************************************

void BufferFavoriteFood(void)
{
    const u8* foods[] =
    {
        [PLAYER_FAVORITE_FOOD_PIZZA] = gText_MascarponePizza,
        [PLAYER_FAVORITE_FOOD_BURGER] = gText_GreenChiliBurger,
        [PLAYER_FAVORITE_FOOD_EGGS] = gText_ChilaquilesEgg,
        [PLAYER_FAVORITE_FOOD_BAGEL] = gText_BaconAsiagoBagel,
        [PLAYER_FAVORITE_FOOD_SORBET] = gText_SavorySorbet,
    };

    enum PlayerFavoriteFoods food = VarGet(VAR_PLAYER_FAVORITE_FOOD);

    StringCopy(gStringVar1,foods[food]);
}

// ***********************************************************************
// Cutscene: Warehouse Rave
// ***********************************************************************

static bool32 WarehouseRave_IsRaveHappening(void)
{
    u32 raveVar = VarGet(VAR_WAREHOUSE_RAVE_STATE);

    if (raveVar < GOT_RAVE_MESSAGE)
        return FALSE;

    if (raveVar >= DEFEATED_KEIYING_WAREHOUSE)
        return FALSE;

    return TRUE;
}

void Script_WarehouseRave_IsRaveHappening(void)
{
    gSpecialVar_Result = WarehouseRave_IsRaveHappening();
}

static bool32 WarehouseRave_IsRaveMusicPlaying(void)
{
    return (GetCurrentMapMusic() == MUS_WAREHOUSE_RAVE);
}

void Script_WarehouseRave_IsRaveMusicPlaying(void)
{
    gSpecialVar_Result = WarehouseRave_IsRaveMusicPlaying();
}

static u32 WarehouseRave_GetDistanceFromBuilding(void)
{
    s32 playerLocation[AXIS_COUNT];
    s32 doorLocation[AXIS_COUNT];
    u32 delta[AXIS_COUNT];
    u32 distance = 0;

    playerLocation[AXIS_X] = gSaveBlock1Ptr->pos.x;
    playerLocation[AXIS_Y] = gSaveBlock1Ptr->pos.y;

    doorLocation[AXIS_X] = gMapHeader.events->warps[WARP_ID_CURENO_TO_WAREHOUSE].x;
    doorLocation[AXIS_Y] = gMapHeader.events->warps[WARP_ID_CURENO_TO_WAREHOUSE].y;

   for (u32 axisIndex = 0; axisIndex < AXIS_COUNT; axisIndex++)
   {
        delta[axisIndex] = abs(doorLocation[axisIndex] - playerLocation[axisIndex]);
        distance += delta[axisIndex];
   }

   return distance;
}

bool32 ShouldUpdateMusicForRave(void)
{
    if (WarehouseRave_IsRaveHappening() == FALSE)
        return FALSE;

    u32 distance = WarehouseRave_GetDistanceFromBuilding();
    return (distance < 10);
}

void Script_ShouldUpdateMusicForRave(void)
{
    gSpecialVar_Result = ShouldUpdateMusicForRave();
}

void UpdateMusicForRave(void)
{
    if (GetCurrentMap() == MAP_HALAI_ISLAND_BAIYA2F && IsHalaiIslandUnderCrisis() == FALSE)
    {
        SetMediumLowPassFilter();
        return;
    }

    if (GetCurrentMap() != MAP_CURENO_PORT)
        return;

    if (ShouldUpdateMusicForRave() == FALSE)
    {
        if (WarehouseRave_IsRaveMusicPlaying() == FALSE)
            return;

        Overworld_ChangeMusicToDefault();
        ResetLowPassFilter();
        return;
    }

    u32 distance = WarehouseRave_GetDistanceFromBuilding();
    switch (distance)
    {
        case 0:        ResetLowPassFilter();
            break;
        case 1 ... 3:  SetLightLowPassFilter();
            break;
        case 4 ... 8:  SetMediumLowPassFilter();
            break;
        case 9 ... 10: SetDarkLowPassFilter();
            break;
    }

    if (WarehouseRave_IsRaveMusicPlaying())
        return;

    PlayNewMapMusic(MUS_WAREHOUSE_RAVE);
}

// ***********************************************************************
// Cutscene: Enter The Master
// ***********************************************************************

void EnterTheMaster_BufferStarterMonName(void)
{
    enum Species species = VarGet(VAR_STARTER_MON);
    StringCopy(gStringVar3,GetSpeciesName(species));
}

void EnterTheMaster_BufferPlayerPronouns(void)
{
    StringCopy(gStringVar2,COMPOUND_STRING(""));
    StringAppend(gStringVar2,gSaveBlock3Ptr->playerSubjectPronoun);
    StringAppend(gStringVar2,COMPOUND_STRING(" / "));
    StringAppend(gStringVar2,gSaveBlock3Ptr->playerObjectPronoun);
    StringAppend(gStringVar2,COMPOUND_STRING(" / "));
    StringAppend(gStringVar2,gSaveBlock3Ptr->playerPosesivePronoun);
}

// ***********************************************************************
// Cutscene: Lets Burn This Mother Down
// ***********************************************************************

void LetsBurnThisMotherDown_BufferMostPowerfulAttack(void)
{
    enum Move move = MOVE_NONE;
    u32 movePower = GetMovePower(move), trainer = PARTNER_CHARLOTTE;

    for (u32 index = 0; index < PARTY_SIZE; index++)
    {
        const struct TrainerMon mon = gBattlePartners[GetCurrentDifficultyLevel()][trainer].party[index];

        if (SanitizeSpeciesId(mon.species) == SPECIES_NONE)
            break;

        for (u32 moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
        {
            u32 tempMove = mon.moves[moveIndex];
            u32 tempMovePower = GetMovePower(tempMove);

            if (tempMovePower <= movePower)
                continue;

            move = tempMove;
            movePower = tempMovePower;
        }
    }
    StringCopy(gStringVar1,GetMoveName(move));
}

// ***********************************************************************
// Cutscene: A New Strike
// ***********************************************************************

bool32 ShouldStartANewStrike(void)
{
    if (GetNumberOfBadges() < 6)
        return FALSE;

    if (FlagGet(FLAG_CONSTRUCTION_BREAKING_NEWS) == FALSE)
        return FALSE;

    ++(*GetVarPointer(VAR_ANEWSTRIKE_STEP_COUNTER));

    switch (gMapHeader.mapType)
    {
        case MAP_TYPE_TOWN:
        case MAP_TYPE_CITY:
        case MAP_TYPE_ROUTE:
        case MAP_TYPE_OCEAN_ROUTE:
            return ((VarGet(VAR_ANEWSTRIKE_STEP_COUNTER)) > 250);
            break;
        default:
            return FALSE;
    }
    return FALSE;
}

// ***********************************************************************
// Cutscene: Group Stages / Finals
// ***********************************************************************

bool8 IsPlayerInSharpriseArena(void)
{
    return (GetCurrentMap() == MAP_SHARPRISE_STADIUM_ARENA);
}

// ***********************************************************************
// Cutscene: Old Asshole Appears
// ***********************************************************************

void BufferArribaDiscount(void)
{
    u32 difference = (FARE_DISCOUNT_ARRIBA_DENOMINATOR - FARE_DISCOUNT_ARRIBA_NUMERATOR);
    ConvertIntToDecimalStringN(gStringVar1, difference, STR_CONV_MODE_LEFT_ALIGN, CountDigits(difference));
}
// ***********************************************************************
// Cutscene: The Story So Far
// ***********************************************************************

u8 CountArantrazExhibitDefeated(void)
{
    u32 count = 0;
    for(u32 trainerFlag = 0; trainerFlag < STORY_ARANTRAZ_EXHIBIT_TRAINERS_COUNT; trainerFlag++)
        if (FlagGet(TRAINER_FLAGS_START + TRAINER_0D416B2C + trainerFlag))
            count++;

    return count;
}

void Script_CountArantrazExhibitDefeated(void)
{
    gSpecialVar_Result = CountArantrazExhibitDefeated();
}

void TryIncrementArantrazVariable(void)
{
    if (VarGet(VAR_ARANTRAZ_EXHIBIT_STATE) != ARANTRAZ_EXHIBIT_START)
        return;

    if (CountArantrazExhibitDefeated() == STORY_ARANTRAZ_EXHIBIT_TRAINERS_COUNT)
        VarSet(VAR_ARANTRAZ_EXHIBIT_STATE,ARANTRAZ_EXHIBIT_FINISH);
}

void BufferNumberArantrazExhibitDefeated(void)
{
    u32 count = (STORY_ARANTRAZ_EXHIBIT_TRAINERS_COUNT - CountArantrazExhibitDefeated());
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, CountDigits(count));
}

// ***********************************************************************
// Cutscene: Kei-Ying's Raison detre
// ***********************************************************************

void BufferTitleFromPossessivePronouns(void)
{
    StringCopy(gStringVar1,COMPOUND_STRING(""));
    switch(gSaveBlock3Ptr->customizationValues[CUSTOMIZATION_POSSESIVE_PRONOUN])
    {
        case PRONOUN_POSSESSIVE_HIS: StringCopy(gStringVar1,COMPOUND_STRING("Lord"));
                                     break;
        case PRONOUN_POSSESSIVE_HER: StringCopy(gStringVar1,COMPOUND_STRING("Lady"));
                                     break;
        default:
                                     break;
    }
}

// ***********************************************************************
// Cutscene: I Guess We Should Be Nice Now
// ***********************************************************************

void IGuessWeShouldBeNiceNow_LoadOverworldMons(void)
{
    enum Species species[] = {SPECIES_FRANK_MON_LEAD, SPECIES_FRANK_MON_PARTNER};
    u32 level[] = {LEVEL_FRANK_MON_LEAD, LEVEL_FRANK_MON_PARTNER};
    enum Item item[] = {ITEM_FRANK_MON_LEAD, ITEM_FRANK_MON_PARTNER};

    FlagSet(FLAG_FORCE_NO_SHINY);
    CreateScriptedDoubleWildMon(species[0], level[0], item[0], species[1], level[1], item[1]);
    FlagClear(FLAG_FORCE_NO_SHINY);

    for (u32 monIndex = 0; monIndex < 2; monIndex++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][monIndex];
        u32 female = (GetGenderFromSpeciesAndPersonality(species[monIndex],GetMonData(mon,MON_DATA_PERSONALITY)) == MON_FEMALE) ? OBJ_EVENT_MON_FEMALE : 0;
        u32 shiny = GetMonData(mon,MON_DATA_IS_SHINY) ? OBJ_EVENT_MON_SHINY : 0;
        VarSet((VAR_OBJ_GFX_ID_0+monIndex),(OBJ_EVENT_MON + species[monIndex] + female + shiny));
    }
}

// ***********************************************************************
// Cutscene: Congrats You're An Asshole
// ***********************************************************************

bool8 FalseTimeline_CheckRewardStatus(void)
{
    if (IsQuestRewardState(QUEST_LETSBURNTHISMOTHERDOWN))
        return FALSE;

    if (IsQuestRewardState(QUEST_HOWDISAPPOINTING))
        return FALSE;

    if (IsQuestRewardState(QUEST_MANHUNT))
        return FALSE;

    return TRUE;
}

void Script_FalseTimeline_CheckRewardStatus(void)
{
    gSpecialVar_Result = FalseTimeline_CheckRewardStatus();
}

// ***********************************************************************
// Sharprise Elevator
// ***********************************************************************

void Script_SetCurrentSpireFloor(void)
{
    u32 currentMapGroup = gSaveBlock1Ptr->dynamicWarp.mapGroup;
    u32 currentMapNum = gSaveBlock1Ptr->dynamicWarp.mapNum;

    if ((currentMapNum | (currentMapGroup << 8)) == MAP_SHARPRISE_SPIRE_1F)
        gSpecialVar_0x8005 = SHARPRISE_FLOOR_FOYER;
    else if ((currentMapNum | (currentMapGroup << 8)) == MAP_SHARPRISE_SPIRE_LOBBY)
        gSpecialVar_0x8005 = SHARPRISE_FLOOR_LOBBY;
    else if ((currentMapNum | (currentMapGroup << 8)) == MAP_SHARPRISE_SPIRE_PARK)
        gSpecialVar_0x8005 = SHARPRISE_FLOOR_PARK;
    else if ((currentMapNum | (currentMapGroup << 8)) == MAP_SHARPRISE_SPIRE_GIFTSHOP)
        gSpecialVar_0x8005 = SHARPRISE_FLOOR_GIFTSHOP;
    else if ((currentMapNum | (currentMapGroup << 8)) == MAP_SHARPRISE_SPIRE_PRODUCTION)
        gSpecialVar_0x8005 = SHARPRISE_FLOOR_PRODUCTION;
    else
        gSpecialVar_0x8005 = SHARPRISE_FLOOR_LEAGUEOPS;
}

// ***********************************************************************
// Cutscene: I'm In
// ***********************************************************************

void ImIn_LoadBaiyaMon(void)
{
    u32 trainerId = TRAINER_BAIYA_LETSBURNTHISMOTHERDOWN;
    u32 index = BAIYA_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    Quest_Generic_LoadTrainersMonToOWVar(trainerId,index,VAR_OBJ_GFX_ID_0,&gTrainers[0][0],TRAINERS_COUNT);
}

void ImIn_BufferBaiyaMonName(void)
{
    u32 trainerId = TRAINER_BAIYA_LETSBURNTHISMOTHERDOWN;
    u32 index = BAIYA_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    StringCopy(gStringVar1,GetSpeciesName(mon.species));
}

void ImIn_GetBaiyaMonCry(void)
{
    u32 trainerId = TRAINER_BAIYA_LETSBURNTHISMOTHERDOWN;
    u32 index = BAIYA_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

void ImIn_BufferMostPowerfulAttackAndMove(void)
{
    enum Move move = MOVE_BRICK_BREAK;
    u32 movePower = GetMovePower(MOVE_NONE), usedIndex = 0, species = SPECIES_LOPUNNY, trainer = TRAINER_BAIYA_LETSBURNTHISMOTHERDOWN;

    for (u32 index = 0; index < PARTY_SIZE; index++)
    {
        const struct TrainerMon mon = gTrainers[GetCurrentDifficultyLevel()][trainer].party[index];

        if (SanitizeSpeciesId(mon.species) == SPECIES_NONE)
            break;

        for (u32 moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
        {
            u32 tempMove = mon.moves[moveIndex];
            u32 tempMovePower = GetMovePower(tempMove);

            if (GetMoveCategory(tempMove) != DAMAGE_CATEGORY_PHYSICAL)
                continue;

            if (tempMovePower <= movePower)
                continue;

            move = tempMove;
            movePower = tempMovePower;
            species = mon.species;
            usedIndex = index;
        }
    }

    VarSet(VAR_TEMP_0,species);
    Quest_Generic_LoadTrainersMonToOWVar(trainer,usedIndex,VAR_OBJ_GFX_ID_0,&gTrainers[0][0],TRAINERS_COUNT);
    StringCopy(gStringVar1,GetSpeciesName(species));
    StringCopy(gStringVar2,GetMoveName(move));
}

// ***********************************************************************
// Cutscene: Why Are You Helping Them
// ***********************************************************************

void WhyAreYouHelpingThem_GetAdaoraMonCry(void)
{
    u32 trainerId = TRAINER_ADAORA_HOWDISAPPOINTING;
    u32 index = CHARLOTTE_ADAORA_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gTrainers[0][0],TRAINERS_COUNT);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

void WhyAreYouHelpingThem_GetCharlotteMonCry(void)
{
    u32 trainerId = PARTNER_CHARLOTTE;
    u32 index = CHARLOTTE_ADAORA_MON_INDEX;
    index = Quest_Generic_GetIndexForMonTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);
    const struct TrainerMon mon = Quest_Generic_GetMonFromTrainer(trainerId,index,&gBattlePartners[0][0],PARTNER_COUNT);

    enum Species species = (index == PARTY_SIZE) ? SPECIES_NONE : mon.species;
    PlayCry_Script(species, CRY_MODE_ENCOUNTER);
}

void WhyAreYouHelpingThem_LoadAdaoraMon(void)
{
    Quest_Generic_LoadTrainersMonToOWVar(TRAINER_ADAORA_HOWDISAPPOINTING,CHARLOTTE_ADAORA_MON_INDEX,VAR_OBJ_GFX_ID_1,&gTrainers[0][0],TRAINERS_COUNT);
}

void WhyAreYouHelpingThem_LoadCharlotteMon(void)
{
    Quest_Generic_LoadTrainersMonToOWVar(PARTNER_CHARLOTTE,CHARLOTTE_ADAORA_MON_INDEX,VAR_OBJ_GFX_ID_0,&gBattlePartners[0][0],PARTNER_COUNT);
}

void WhyAreYouHelpingThemTimeJump(void)
{
    FakeRtc_AdvanceTimeBy(3,0,0,0);
}

// ***********************************************************************
// Quest: Wallace Army
// ***********************************************************************

bool8 HasSharpriseRaidStarted(void)
{
    u32 state = VarGet(VAR_STORYLINE_STATE);
    return ((state >= STORY_WARP_TILE_ACCESSIBLE) && (state < STORY_CLEAR));
}

void Script_HasSharpriseRaidStarted(void)
{
    gSpecialVar_Result = HasSharpriseRaidStarted();
}

bool8 HasSharpriseRaidCompleted(void)
{
    u32 state = VarGet(VAR_STORYLINE_STATE);
    return (state >= STORY_CLEAR);
}

void Script_HasSharpriseRaidCompleted(void)
{
    gSpecialVar_Result = HasSharpriseRaidCompleted();
}

bool8 WallaceArmy_OnlyOneStanRemains(void)
{
    u32 count = Quest_Generic_CountRemainingSubquests(QUEST_WALLACEARMY);
    return (count == 1);
}

void Script_WallaceArmy_OnlyOneStanRemains(void)
{
    gSpecialVar_Result = WallaceArmy_OnlyOneStanRemains();
}

void Quest_WallaceArmy_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_WALLACEARMY);
}

void DebugQuest_WallaceArmy(u8 state)
{
    switch (state)
    {
        default:
        case STATE_QUEST_WALLACE_ARMY_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_SpeechSpeechSpeech(JUMP_DEBUG);
            JumpPlayerTo_WarehouseRave(JUMP_DEBUG);
            break;
        case STATE_QUEST_WALLACE_ARMY_STARTED_QUEST:
            QuestMenu_ScriptSetActive(QUEST_WALLACEARMY);
            break;
        case STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_B:
            break;
        case STATE_QUEST_WALLACE_ARMY_AFTER_STAN_B:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_WALLACEARMY_STANB);
            QuestMenu_GetSetSubquestState(QUEST_WALLACEARMY, FLAG_SET_COMPLETED, SUB_QUEST_1);
            break;
        case STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_C:
            break;
        case STATE_QUEST_WALLACE_ARMY_AFTER_STAN_C:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_WALLACEARMY_STANC);
            QuestMenu_GetSetSubquestState(QUEST_WALLACEARMY, FLAG_SET_COMPLETED, SUB_QUEST_2);
            break;
        case STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_D:
            break;
        case STATE_QUEST_WALLACE_ARMY_AFTER_STAN_D:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_WALLACEARMY_STAND);
            QuestMenu_GetSetSubquestState(QUEST_WALLACEARMY, FLAG_SET_COMPLETED, SUB_QUEST_3);
            break;
        case STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_E:
            break;
        case STATE_QUEST_WALLACE_ARMY_AFTER_STAN_E:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_WALLACEARMY_STANE);
            FlagSet(FLAG_QUEST_WALLACEARMY_WALLACEARMYSTANF_READY);
            QuestMenu_GetSetSubquestState(QUEST_WALLACEARMY, FLAG_SET_COMPLETED, SUB_QUEST_4);
            break;
        case STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_F:
            break;
        case STATE_QUEST_WALLACE_ARMY_AFTER_STAN_F:
            FlagSet(TRAINER_FLAGS_START + TRAINER_QUEST_WALLACEARMY_STANF);
            QuestMenu_GetSetSubquestState(QUEST_WALLACEARMY, FLAG_SET_COMPLETED, SUB_QUEST_5);
            Quest_WallaceArmy_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_WALLACE_ARMY_REWARD:
            break;
        case STATE_QUEST_WALLACE_ARMY_COMPLETE:
            AddBagItem(ITEM_QUEST_WALLACEARMY_REWARD,1);
            QuestMenu_ScriptSetComplete(QUEST_WALLACEARMY);
            break;
    }
}

// ***********************************************************************
// Quest: Alola from Alola
// ***********************************************************************

void DebugQuest_AlohaFromAlola_GiveMon(void)
{
    struct PokemonTemplate monTemplate =
    {
        .level = 50,
        .nature = NATURE_RANDOM,
        .abilityNum = NUM_ABILITY_PERSONALITY,
        .gender = MON_GENDER_RANDOM,
        .isShiny = SHINY_MODE_RANDOM,
        .moves= {MOVE_CELEBRATE,MOVE_NONE,MOVE_NONE,MOVE_NONE},
        .evs = {85,85,85,85,85,85},
        .ivs = {0,0,0,0,0,0},
        .origin = GIFTMON_ORIGIN,
    };

    for (u32 monIndex = 0; monIndex < ALOHAFROMALOLA_PARTY_REQUIREMENT; monIndex++)
    {
        u32 species = SPECIES_MEWTWO;
        while (IsSpeciesFromAlola(species) == FALSE)
            species = Random() % RESIDO_DEX_COUNT;

        monTemplate.species = species;
        ScriptGiveMonParameterized(B_SIDE_PLAYER,PARTY_SIZE,&monTemplate);
    }
}

void AlolaFromAlola_ChangeAllOverworldZCrystals(bool32 shouldHide)
{
    for (u32 crystalIndex = 0; crystalIndex < NUMBER_OF_MON_TYPES; crystalIndex++)
    {
        u32 flag = gTypesInfo[crystalIndex].zCrystalItemFlag;

        if (flag == 0)
            continue;

        if (shouldHide)
            FlagSet(flag);
        else
            FlagClear(flag);
    }
}

void AlolaFromAlola_HideAllOverworldZCrystals(void)
{
    AlolaFromAlola_ChangeAllOverworldZCrystals(TRUE);
}

void AlolaFromAlola_ShowAllOverworldZCrystals(void)
{
    AlolaFromAlola_ChangeAllOverworldZCrystals(FALSE);
}


void DebugQuest_AlohaFromAlola(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_ALOHAFROMALOLA_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            break;
        case STATE_QUEST_ALOHAFROMALOLA_STARTED:
            VarSet(VAR_EMRYS_STATE,EMRYS_QUEST_PROGRESS_LOST_EMRYS_Z_RING);
            SetTrainerDiscovered(TRAINER_EMRYS_ALOHAFROMALOLA_1);
            QuestMenu_ScriptSetActive(QUEST_ALOHAFROMALOLA);
            break;
        case STATE_QUEST_ALOHAFROMALOLA_NOT_READY:
            VarSet(VAR_EMRYS_STATE,EMRYS_QUEST_PROGRESS_USED_Z_MOVE);
            break;
        case STATE_QUEST_ALOHAFROMALOLA_HAS_MONS:
            DebugQuest_AlohaFromAlola_GiveMon();
            break;
        case STATE_QUEST_ALOHAFROMALOLA_REWARD:
            VarSet(VAR_EMRYS_STATE,EMRYS_QUEST_PROGRESS_EXHIBITION_BATTLE_END);
            SetTrainerDiscovered(TRAINER_EMRYS_ALOHAFROMALOLA_2);
            AddMoney(&gSaveBlock1Ptr->money,MONEY_QUEST_ALOHA_FROM_ALOLA_REWARD);
            QuestMenu_ScriptSetReward(QUEST_ALOHAFROMALOLA);
            break;
        case STATE_QUEST_ALOHAFROMALOLA_COMPLETE:
            AlolaFromAlola_ShowAllOverworldZCrystals();
            AddBagItem(ITEM_QUEST_ALOHA_FROM_ALOLA_REWARD,1);
            QuestMenu_ScriptSetComplete(QUEST_ALOHAFROMALOLA);
            break;
    }
}
bool8 AlohaFromAlola_GetPartyStatus(void)
{
    u32 partyCount = gPartiesCount[B_TRAINER_PLAYER];
    u32 alolaCount = 0;

    for (u32 partySlot = 0; partySlot < partyCount; partySlot++)
    {
        struct Pokemon *pokemon = &gParties[B_TRAINER_PLAYER][partySlot];

        if (!GetMonData(pokemon, MON_DATA_SANITY_HAS_SPECIES))
            continue;

        if (GetMonData(pokemon, MON_DATA_IS_EGG))
            continue;

        enum Species species = (GetMonData(pokemon,MON_DATA_SPECIES));

        if (IsSpeciesFromAlola(species) == FALSE)
            continue;

        alolaCount++;
    }

    return (alolaCount >= ALOHAFROMALOLA_PARTY_REQUIREMENT);
}

void Script_AlohaFromAlola_GetPartyStatus(void)
{
    gSpecialVar_Result = AlohaFromAlola_GetPartyStatus();
}

void AlolaFromAlolaGenerateMon(void)
{
    enum Species species = SPECIES_QUEST_ALOHA_FROM_ALOLA;
    u32 level = LEVEL_QUEST_ALOHA_FROM_ALOLA;
    u32 power = 0;
    enum Move generatedMove = MOVE_NONE;

    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].level > level)
            break;

        enum Move move = learnset[i].move;
        u32 tempPower = GetMovePower(move);

        if (tempPower <= power)
            continue;

        generatedMove = move;
        power = tempPower;
    }

    const u16 *teachableLearnset = GetSpeciesTeachableLearnset(species);
    for (u32 i = 0; teachableLearnset[i] != MOVE_UNAVAILABLE; i++)
    {
        enum Move move = teachableLearnset[i];
        u32 tempPower = GetMovePower(move);

        if (tempPower <= power)
            continue;

        generatedMove = move;
        power = tempPower;
    }

    enum Item generatedItem = gTypesInfo[GetMoveType(generatedMove)].zCrystal;

    struct PokemonTemplate monTemplate =
    {
        .species = SPECIES_QUEST_ALOHA_FROM_ALOLA,
        .level = level,
        .heldItem = generatedItem,
        .ball = BALL_TIMER,
        .nature = NATURE_RANDOM,
        .abilityNum = NUM_ABILITY_PERSONALITY,
        .gender = MON_GENDER_RANDOM,
        .isShiny = SHINY_MODE_RANDOM,
        .moves= {generatedMove,MOVE_NONE,MOVE_NONE,MOVE_NONE},
        .evs = {6,252,0,252,0,0},
        .ivs = {31,31,31,31,31,31},
        .origin = GIFTMON_ORIGIN,
    };

    ScriptGiveMonParameterized(B_SIDE_PLAYER,PARTY_SIZE,&monTemplate);
}

void TryIncrementAlohaFromAlolaQuestState(enum BattlerId battler)
{
    if (GetBattlerAtPosition(B_POSITION_PLAYER_LEFT) != battler)
        return;

    if (IsQuestActiveState(QUEST_ALOHAFROMALOLA) == FALSE)
        return;

    if (TRAINER_BATTLE_PARAM.opponentA != TRAINER_EMRYS_ALOHAFROMALOLA_1 && TRAINER_BATTLE_PARAM.opponentB != TRAINER_EMRYS_ALOHAFROMALOLA_1)
        return;

    if (VarGet(VAR_EMRYS_STATE) >= EMRYS_QUEST_PROGRESS_USED_Z_MOVE)
        return;

    VarSet(VAR_EMRYS_STATE,EMRYS_QUEST_PROGRESS_USED_Z_MOVE);
}

bool32 IsCurrentBattleAlolaExhibition(void)
{
    return (FlagGet(FLAG_ALOLA_BATTLE));
}

// ***********************************************************************
// Quest: Building an Exhibit
// ***********************************************************************

void Quest_BuildingAnExhibit_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_BUILDINGANEXHIBIT);
}

void BuildingAExhibit_BufferUsulMostPowerfulAttackAndMove(void)
{
    enum Move move = MOVE_NONE;
    u32 movePower = GetMovePower(MOVE_NONE), species = SPECIES_NONE, trainer = TRAINER_CHAMPION_USUL;

    for (u32 index = 0; index < PARTY_SIZE; index++)
    {
        const struct TrainerMon mon = gTrainers[GetCurrentDifficultyLevel()][trainer].party[index];

        if (SanitizeSpeciesId(mon.species) == SPECIES_NONE)
            break;

        for (u32 moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
        {
            u32 tempMove = mon.moves[moveIndex];
            u32 tempMovePower = GetMovePower(tempMove);

            if (tempMovePower <= movePower)
                continue;

            move = tempMove;
            movePower = tempMovePower;
            species = mon.species;
        }
    }

    StringCopy(gStringVar1,GetSpeciesName(species));
    StringCopy(gStringVar2,GetMoveName(move));
}

void BuildingAExhibit_BufferTalaMostPowerfulAttackAndMove(void)
{
    enum Move move = MOVE_HEAT_WAVE;
    u32 level = 0;
    u32 movePower = GetMovePower(move), species = SPECIES_NONE, trainer = TRAINER_TALA;

    for (u32 index = 0; index < PARTY_SIZE; index++)
    {
        const struct TrainerMon mon = gTrainers[GetCurrentDifficultyLevel()][trainer].party[index];

        if (SanitizeSpeciesId(mon.species) == SPECIES_NONE)
            break;

        if (mon.lvl <= level)
            continue;

        level = mon.lvl;

        for (u32 moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
        {
            u32 tempMove = mon.moves[moveIndex];

            if (GetMoveType(tempMove) != TYPE_FIRE)
                continue;

            u32 tempMovePower = GetMovePower(tempMove);

            if (tempMovePower < movePower)
                continue;

            move = tempMove;
            movePower = tempMovePower;
            species = mon.species;
        }
    }

    StringCopy(gStringVar1,GetSpeciesName(species));
    StringCopy(gStringVar2,GetMoveName(move));
}

void DebugQuest_BuildingAExhibit(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_BUILDINGANEXHIBIT_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_YoungPadawan(JUMP_DEBUG);
            QuestMenu_SetupQuestState(QUEST_ALOHAFROMALOLA,STATE_QUEST_ALOHAFROMALOLA_COMPLETE);
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_STARTED:
            AddMoney(&gSaveBlock1Ptr->money,MONEY_QUEST_BUILDINGANEXHIBIT);
            QuestMenu_ScriptSetActive(QUEST_BUILDINGANEXHIBIT);
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_BEFORE_EXHIBITITEMHOLDERA:
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_AFTER_EXHIBITITEMHOLDERA:
            QuestMenu_GetSetSubquestState(QUEST_BUILDINGANEXHIBIT, FLAG_SET_COMPLETED, SUB_QUEST_1);
            Quest_BuildingAnExhibit_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_BEFORE_EXHIBITITEMHOLDERB:
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_AFTER_EXHIBITITEMHOLDERB:
            QuestMenu_GetSetSubquestState(QUEST_BUILDINGANEXHIBIT, FLAG_SET_COMPLETED, SUB_QUEST_2);
            Quest_BuildingAnExhibit_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_BEFORE_EXHIBITITEMHOLDERC:
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_AFTER_EXHIBITITEMHOLDERC:
            QuestMenu_GetSetSubquestState(QUEST_BUILDINGANEXHIBIT, FLAG_SET_COMPLETED, SUB_QUEST_3);
            Quest_BuildingAnExhibit_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_BEFORE_EXHIBITITEMHOLDERD:
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_AFTER_EXHIBITITEMHOLDERD:
            QuestMenu_GetSetSubquestState(QUEST_BUILDINGANEXHIBIT, FLAG_SET_COMPLETED, SUB_QUEST_4);
            Quest_BuildingAnExhibit_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_REWARD:
            QuestMenu_ScriptSetReward(QUEST_BUILDINGANEXHIBIT);
            break;
        case STATE_QUEST_BUILDINGANEXHIBIT_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_BUILDINGANEXHIBIT);
            break;
            break;
    }
}

// ***********************************************************************
// Quest: Shutdown Medicine Man
// ***********************************************************************

void Quest_ShutdownMedicineMan_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_SHUTDOWNMEDICINEMAN);
}

void DebugQuest_ShutdownMedicineMan(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_OffYouGo_Phone(JUMP_DEBUG);
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_STARTED:
            QuestMenu_ScriptSetActive(QUEST_SHUTDOWNMEDICINEMAN);
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_BEFORE_SHUTDOWNMEDICINEMANDEALERA:
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_AFTER_SHUTDOWNMEDICINEMANDEALERA:
            RemoveMoney(&gSaveBlock1Ptr->money,MONEY_QUEST_SHUTDOWNMEDICINEMAN_PRICE_ENHANCED);
            QuestMenu_GetSetSubquestState(QUEST_SHUTDOWNMEDICINEMAN, FLAG_SET_COMPLETED, SUB_QUEST_1);
            Quest_ShutdownMedicineMan_CountRemainingSubquestsTryProgressReward();
            AddBagItem(ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_A,1);
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_BEFORE_SHUTDOWNMEDICINEMANDEALERB:
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_AFTER_SHUTDOWNMEDICINEMANDEALERB:
            RemoveMoney(&gSaveBlock1Ptr->money,MONEY_QUEST_SHUTDOWNMEDICINEMAN_PRICE_ENHANCED);
            QuestMenu_GetSetSubquestState(QUEST_SHUTDOWNMEDICINEMAN, FLAG_SET_COMPLETED, SUB_QUEST_2);
            Quest_ShutdownMedicineMan_CountRemainingSubquestsTryProgressReward();
            AddBagItem(ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_B,1);
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_BEFORE_SHUTDOWNMEDICINEMANDEALERC:
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_AFTER_SHUTDOWNMEDICINEMANDEALERC:
            RemoveMoney(&gSaveBlock1Ptr->money,MONEY_QUEST_SHUTDOWNMEDICINEMAN_PRICE_ENHANCED);
            QuestMenu_GetSetSubquestState(QUEST_SHUTDOWNMEDICINEMAN, FLAG_SET_COMPLETED, SUB_QUEST_3);
            Quest_ShutdownMedicineMan_CountRemainingSubquestsTryProgressReward();
            AddBagItem(ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_C,1);
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_BEFORE_SHUTDOWNMEDICINEMANDEALERD:
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_AFTER_SHUTDOWNMEDICINEMANDEALERD:
            RemoveMoney(&gSaveBlock1Ptr->money,MONEY_QUEST_SHUTDOWNMEDICINEMAN_PRICE_ENHANCED);
            QuestMenu_GetSetSubquestState(QUEST_SHUTDOWNMEDICINEMAN, FLAG_SET_COMPLETED, SUB_QUEST_4);
            Quest_ShutdownMedicineMan_CountRemainingSubquestsTryProgressReward();
            AddBagItem(ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_D,1);
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_REWARD:
            QuestMenu_ScriptSetReward(QUEST_SHUTDOWNMEDICINEMAN);
            break;
        case STATE_QUEST_SHUTDOWNMEDICINEMAN_COMPLETE:
            RemoveBagItem(ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_A,1);
            RemoveBagItem(ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_B,1);
            RemoveBagItem(ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_C,1);
            RemoveBagItem(ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_D,1);
            QuestMenu_ScriptSetComplete(QUEST_SHUTDOWNMEDICINEMAN);
            break;
            break;
    }
}

// ***********************************************************************
// Quest: Franchise Drag
// ***********************************************************************

void Quest_FranchiseDrag_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_FRANCHISEDRAG);
}

void DebugQuest_FranchiseDrag(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_FRANCHISEDRAG_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_OffYouGo_Phone(JUMP_DEBUG);
            break;
        case STATE_QUEST_FRANCHISEDRAG_STARTED:
            QuestMenu_ScriptSetActive(QUEST_FRANCHISEDRAG);
            break;
        case STATE_QUEST_FRANCHISEDRAG_BEFORE_FRANCHISEDRAGMANA:
            break;
        case STATE_QUEST_FRANCHISEDRAG_AFTER_FRANCHISEDRAGMANA:
            QuestMenu_GetSetSubquestState(QUEST_FRANCHISEDRAG, FLAG_SET_COMPLETED, SUB_QUEST_1);
            Quest_FranchiseDrag_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_FRANCHISEDRAG_BEFORE_FRANCHISEDRAGMANB:
            QuestMenu_SetupQuestState(QUEST_ANGELDELIVERY,STATE_QUEST_ANGELDELIVERY_COMPLETED_QUEST);
            break;
        case STATE_QUEST_FRANCHISEDRAG_AFTER_FRANCHISEDRAGMANB:
            QuestMenu_GetSetSubquestState(QUEST_FRANCHISEDRAG, FLAG_SET_COMPLETED, SUB_QUEST_2);
            Quest_FranchiseDrag_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_FRANCHISEDRAG_BEFORE_FRANCHISEDRAGMANC:
            break;
        case STATE_QUEST_FRANCHISEDRAG_AFTER_FRANCHISEDRAGMANC:
            QuestMenu_GetSetSubquestState(QUEST_FRANCHISEDRAG, FLAG_SET_COMPLETED, SUB_QUEST_3);
            Quest_FranchiseDrag_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_FRANCHISEDRAG_BEFORE_FRANCHISEDRAGMAND:
            break;
        case STATE_QUEST_FRANCHISEDRAG_AFTER_FRANCHISEDRAGMAND:
            QuestMenu_GetSetSubquestState(QUEST_FRANCHISEDRAG, FLAG_SET_COMPLETED, SUB_QUEST_4);
            Quest_FranchiseDrag_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_FRANCHISEDRAG_REWARD:
            QuestMenu_ScriptSetReward(QUEST_FRANCHISEDRAG);
            break;
        case STATE_QUEST_FRANCHISEDRAG_COMPLETE:
            QuestMenu_ScriptSetComplete(QUEST_FRANCHISEDRAG);
            break;
    }
}

// ***********************************************************************
// Cutscene: Baiya Knowledge
// ***********************************************************************

static const u16 baiyaKnowledgeFlagList[] =
{
    FLAG_BAIYA_KNOWLEDGE_BAND,
    FLAG_BAIYA_KNOWLEDGE_VOLUNTEER_HALERBA,
    FLAG_BAIYA_KNOWLEDGE_PINTILLION,
    FLAG_BAIYA_KNOWLEDGE_TRASH_CLEAN_UP,
    FLAG_BAIYA_KNOWLEDGE_JANITOR,
    FLAG_BAIYA_KNOWLEDGE_OLD_LADIES,
    FLAG_BAIYA_KNOWLEDGE_BOBA_TRANSPLANT,
};

static u32 CountBaiyaKnowledgeFlags(void)
{
    u32 flagCompleteCount = 0;
    for (u32 flagIndex = 0; flagIndex < ARRAY_COUNT(baiyaKnowledgeFlagList); flagIndex++)
    {
        if (FlagGet(baiyaKnowledgeFlagList[flagIndex]) == FALSE)
            continue;

        flagCompleteCount++;
    }
    return flagCompleteCount;
}

#define BAIYA_KNOWLEDGE_MIN_COUNT 5

static bool32 ShouldPlayBaiyaKnowledgeCutscene(void)
{
    u32 numKnowldgeFlags = CountBaiyaKnowledgeFlags();

    if (numKnowldgeFlags > BAIYA_KNOWLEDGE_MIN_COUNT)
        return FALSE;

    if (numKnowldgeFlags < BAIYA_KNOWLEDGE_MIN_COUNT)
        return FALSE;

    return TRUE;
}

void Script_ShouldPlayBaiyaKnowledgeCutscene(void)
{
    gSpecialVar_Result = ShouldPlayBaiyaKnowledgeCutscene();
}

// ***********************************************************************
// Quest: Whirlpool Ferry
// ***********************************************************************

void DebugQuest_WhirlpoolFerry(void)
{
    QuestMenu_ScriptSetComplete(QUEST_HANG20);
    QuestMenu_ScriptSetComplete(QUEST_WHIRLPOOLFERRY);
}

// ***********************************************************************
// Quest: Ecosystem Impact Study
// ***********************************************************************

void Quest_EcosystemImpactStudy_CountRemainingSubquestsTryProgressReward(void)
{
    Quest_Generic_CountRemainingSubquestsTryProgressReward(QUEST_ECOSYSTEMIMPACTSTUDY);
}

u32 Quest_EcosystemImpactStudy_CountRemainingSubquests(void)
{
    return Quest_Generic_CountRemainingSubquests(QUEST_ECOSYSTEMIMPACTSTUDY);
}

void Script_Quest_EcosystemImpactStudy_CountRemainingSubquests(void)
{
    gSpecialVar_Result = Quest_Generic_CountRemainingSubquests(QUEST_ECOSYSTEMIMPACTSTUDY);
}

void DebugQuest_EcosystemImpactStudy(u8 state)
{
    switch (state)
    {
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_NOT_STARTED:
            FlagSet(FLAG_SYS_STARTER_APPS_GET);
            JumpPlayerTo_OffYouGo_Phone(JUMP_DEBUG);
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_STARTED:
            QuestMenu_ScriptSetActive(QUEST_ECOSYSTEMIMPACTSTUDY);
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_CLEARED_1:
            DebugQuest_WhirlpoolFerry();
            FlagSet(FLAG_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_A);
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_CLEARED_2:
            FlagSet(FLAG_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_B);
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_CLEARED_3:
            FlagSet(FLAG_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_C);
            QuestMenu_GetSetSubquestState(QUEST_ECOSYSTEMIMPACTSTUDY, FLAG_SET_COMPLETED, SUB_QUEST_1);
            Quest_EcosystemImpactStudy_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW_GIVEN_BEFORE:
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW_GIVEN_AFTER:
            AddBagItem(ITEM_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW,1);
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW_PLANT_BEFORE:
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW_PLANT_AFTER:
            RemoveBagItem(ITEM_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW,1);
            QuestMenu_GetSetSubquestState(QUEST_ECOSYSTEMIMPACTSTUDY, FLAG_SET_COMPLETED, SUB_QUEST_2);
            Quest_EcosystemImpactStudy_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_INTERACT_BEFORE:
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_INTERACT_ONCE:
            VarSet(VAR_DIMU_STATE,DIMU_QUEST_PROGRESS_TALKED_PET_1);
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_INTERACT_TWICE:
            VarSet(VAR_DIMU_STATE,DIMU_QUEST_PROGRESS_TALKED_PET_2);
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_INTERACT_THRICE:
            VarSet(VAR_DIMU_STATE,DIMU_QUEST_PROGRESS_TALKED_PET_3);
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_BATTLE_BEFORE:
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_BATTLE_AFTER:
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_QUEST_ECOSYSTEMIMPACTSTUDY_PET), FLAG_SET_SEEN);
            QuestMenu_GetSetSubquestState(QUEST_ECOSYSTEMIMPACTSTUDY, FLAG_SET_COMPLETED, SUB_QUEST_3);
            Quest_EcosystemImpactStudy_CountRemainingSubquestsTryProgressReward();
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_REWARD:
            QuestMenu_ScriptSetReward(QUEST_ECOSYSTEMIMPACTSTUDY);
            break;
        case STATE_QUEST_ECOSYSTEMIMPACTSTUDY_COMPLETE:
            AddBagItem(ITEM_QUEST_ECOSYSTEMIMPACTSTUDY_REWARD,1);
            QuestMenu_ScriptSetComplete(QUEST_ECOSYSTEMIMPACTSTUDY);
            break;
    }
}

static const u16 trashFlagList[] =
{
    FLAG_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_A,
    FLAG_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_B,
    FLAG_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_C,
};

static u32 CountTrashFlags(void)
{
    u32 flagCompleteCount = 0;
    for (u32 flagIndex = 0; flagIndex < ARRAY_COUNT(trashFlagList); flagIndex++)
    {
        if (FlagGet(trashFlagList[flagIndex]) == FALSE)
            continue;

        flagCompleteCount++;
    }
    return flagCompleteCount;
}

static bool32 ShouldPlayTrashCutscene(void)
{
    u32 numKnowldgeFlags = CountTrashFlags();

    if (numKnowldgeFlags != ARRAY_COUNT(trashFlagList))
        return FALSE;

    return TRUE;
}

void Script_ShouldPlayTrashCutscene(void)
{
    gSpecialVar_Result = ShouldPlayTrashCutscene();
}

void Quest_EcosystemImpactStudy_LoadNonNativeMon(u32 map, enum WildPokemonArea area)
{
    for (u32 bugIndex = 1; bugIndex < MAX_u8; bugIndex++)
    {
        u32 graphicsId = GetGraphicsIdFromLocalId(bugIndex);

        if (graphicsId == 0)
            break;

        if (graphicsId < OBJ_EVENT_GFX_VAR_0)
            continue;

        if (graphicsId > OBJ_EVENT_GFX_VAR_F)
            continue;

        u32 headerId = GetWildMonHeaderIndexFromMapId(map);
        enum TimeOfDay timeOfDay = GetTimeOfDayForEncounters(headerId, area);
        u32 monIndex = Random() % ENCOUNTER_SLOT_MAX;
        enum Species species = 0;

        switch (area)
        {
            default:
            case WILD_AREA_LAND:
                species = gWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo->wildPokemon[monIndex].species;
                break;
            case WILD_AREA_WATER:
                species = gWildMonHeaders[headerId].encounterTypes[timeOfDay].waterMonsInfo->wildPokemon[monIndex].species;
                break;
            case WILD_AREA_ROCKS:
                species = gWildMonHeaders[headerId].encounterTypes[timeOfDay].rockSmashMonsInfo->wildPokemon[monIndex].species;
                break;
            case WILD_AREA_FISHING:
                species = gWildMonHeaders[headerId].encounterTypes[timeOfDay].fishingMonsInfo->wildPokemon[monIndex].species;
                break;
            case WILD_AREA_HIDDEN:
                species = gWildMonHeaders[headerId].encounterTypes[timeOfDay].hiddenMonsInfo->wildPokemon[monIndex].species;
                break;
            case WILD_AREA_BERRY_TREES:
                species = gWildMonHeaders[headerId].encounterTypes[timeOfDay].berryMonsInfo->wildPokemon[monIndex].species;
                break;
            case WILD_AREA_FLY_MONS:
                species = gWildMonHeaders[headerId].encounterTypes[timeOfDay].flyMonsInfo->wildPokemon[monIndex].species;
                break;
            case WILD_AREA_PHENOMENON:
                species = gWildMonHeaders[headerId].encounterTypes[timeOfDay].phenomenonMonsInfo->wildPokemon[monIndex].species;
                break;
        }

        u32 objectIdGfx = OBJ_EVENT_MON + species;
        u32 diff = (graphicsId - OBJ_EVENT_GFX_VAR_0);

        VarSet((VAR_OBJ_GFX_ID_0 + diff),objectIdGfx);
    }
}

void Quest_EcosystemImpactStudy_LoadBug(void)
{
    Quest_EcosystemImpactStudy_LoadNonNativeMon(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_B2,WILD_AREA_BERRY_TREES);
}

void Quest_EcosystemImpactStudy_LoadBird(void)
{
    Quest_EcosystemImpactStudy_LoadNonNativeMon(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_C2,WILD_AREA_FLY_MONS);
}

enum Species Quest_EcosystemImpactStudy_GetSpeciesFromVariableGfx(void)
{
    u32 localId = VarGet(VAR_LAST_TALKED);
    u32 graphicsId = GetGraphicsIdFromLocalId(localId);
    u32 diff = (graphicsId - OBJ_EVENT_GFX_VAR_0);

    u32 varValue = VarGet(VAR_OBJ_GFX_ID_0 + diff);
    return (varValue - OBJ_EVENT_MON);
}

void Quest_EcosystemImpactStudy_PlaySpeciesCryFromVariable(u32 cryMode)
{
    enum Species species = Quest_EcosystemImpactStudy_GetSpeciesFromVariableGfx();
    PlayCry_Script(species, cryMode);
}

void Quest_EcosystemImpactStudy_PlaySpeciesCryFromVariableEncounter(void)
{
    Quest_EcosystemImpactStudy_PlaySpeciesCryFromVariable(CRY_MODE_ENCOUNTER);
}

void Quest_EcosystemImpactStudy_PlaySpeciesCryFromVariableWeak(void)
{
    Quest_EcosystemImpactStudy_PlaySpeciesCryFromVariable(CRY_MODE_WEAK);
}

void Quest_EcosystemImpactStudy_LoadSpeciesNameFromVariable(void)
{
    enum Species species = Quest_EcosystemImpactStudy_GetSpeciesFromVariableGfx();
    StringCopy(gStringVar1,GetSpeciesName(species));
}

bool32 Quest_EcosystemImpactStudy_IsPlayerNorthOfLocalId(void)
{
    u16 target[AXIS_COUNT] = {0,0};
    u16 player[AXIS_COUNT] = {gSaveBlock1Ptr->pos.x,gSaveBlock1Ptr->pos.y};

    GetObjectPosition(&target[AXIS_X], &target[AXIS_Y], LOCALID_ROUTE4_QUEST_ECOSYSTEMIMPACTSTUDY_LOST_PET, FALSE);

    return (player[AXIS_Y] < target[AXIS_Y]);
}

void Script_Quest_EcosystemImpactStudy_IsPlayerNorthOfLocalId(void)
{
    gSpecialVar_Result = Quest_EcosystemImpactStudy_IsPlayerNorthOfLocalId();
}

bool32 EcosystemImpactStudy_ShouldSupressFlyEncounters(void)
{
    if (GetCurrentMap() != MAP_ROUTE4)
        return FALSE;

    return (Quest_EcosystemImpactStudy_CountRemainingSubquests() > 0);
}

bool32 EcosystemImpactStudy_ShouldUseAlternateEncounters(void)
{
    bool32 checkComplete[QUEST_ECOSYSTEMIMPACTSTUDY_SUB_COUNT];
    for (u32 subquest = 0; subquest < QUEST_ECOSYSTEMIMPACTSTUDY_SUB_COUNT; subquest++)
    {
        checkComplete[subquest] = QuestMenu_GetSetSubquestState(QUEST_ECOSYSTEMIMPACTSTUDY,FLAG_GET_COMPLETED,subquest) ? TRUE : FALSE;
    }

    u32 currentMapGroup = gSaveBlock1Ptr->location.mapGroup;
    u32 currentMapNum = gSaveBlock1Ptr->location.mapNum;
    u32 currentMap = (currentMapNum | (currentMapGroup << 8));

    switch (currentMap)
    {
        case MAP_ROUTE99:
            return (checkComplete[SUB_QUEST_3] == FALSE);
        case MAP_ROUTE98:
            return ((checkComplete[SUB_QUEST_1] == TRUE) && (checkComplete[SUB_QUEST_2] == FALSE));
        case MAP_HODOU_CITY:
            return ((checkComplete[SUB_QUEST_2] == TRUE) && (checkComplete[SUB_QUEST_3] == FALSE));
        default:
            return FALSE;
    }
}


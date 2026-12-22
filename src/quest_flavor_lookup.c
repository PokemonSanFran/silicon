#include "global.h"
#include "strings.h"
#include "bg.h"
#include "quest_logic.h"
#include "data.h"
#include "region_map.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "item.h"
#include "item_icon.h"
#include "item_menu.h"
#include "item_menu_icons.h"
#include "list_menu.h"
#include "item_use.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "party_menu.h"
#include "scanline_effect.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text_window.h"
#include "tv.h"
#include "quests.h"
#include "overworld.h"
#include "event_data.h"
#include "constants/items.h"
#include "constants/field_weather.h"
#include "constants/songs.h"
#include "constants/quests.h"
#include "constants/rgb.h"
#include "constants/event_objects.h"
#include "event_object_movement.h"
#include "pokemon_icon.h"
#include "quest_flavor_lookup.h"
#include "quest_strings.h"
#include "battle_main.h"
#include "random.h"
#include "data/playerQuestText.h"

static void ExpandStringsForQuestFlavor(s32 flavorText);

static u32 VarGet_Cast(u32 dataAddress)
{
    return VarGet((u16)dataAddress);
}
static u32 FlagGet_Cast(u32 dataAddress)
{
    return FlagGet((u16)dataAddress);
}
static u32 ReturnQuestState_Cast(u32 dataAddress)
{
    return ReturnQuestState((enum QuestIdList)dataAddress);
}

static u32 (* sGetFuncs[])(u32 dataAddress) =
{
    [QUEST_FLAVOR_COMPARE_FLAG] = FlagGet_Cast,
    [QUEST_FLAVOR_COMPARE_VAR] = VarGet_Cast,
    [QUEST_FLAVOR_COMPARE_QUEST] = ReturnQuestState_Cast,
};

const u8 *GetQuestDesc_PlayersAdventure(void)
{
    StringCopy(gStringVar4,COMPOUND_STRING(""));

    for (s32 flavorText = (ARRAY_COUNT(playerAdventureText)-1); (flavorText != -1); flavorText--)
    {
        u32 numPassingTests = 0, numTests = 0;

        for (u32 condition = 0; condition < ARRAY_COUNT(playerAdventureText[flavorText].textCondition); condition++)
        {
            u32 dataAddress = playerAdventureText[flavorText].textCondition[condition].dataAddress;

            if (dataAddress == 0)
                continue;

            numTests++;

            u32 targetValue = playerAdventureText[flavorText].textCondition[condition].targetValue;
            enum QuestFlavorDataType dataType = playerAdventureText[flavorText].textCondition[condition].dataType;
            u32 observedValue = sGetFuncs[dataType](dataAddress);
            u32 comparisonOperator = playerAdventureText[flavorText].textCondition[condition].compareOp;
            bool32 compareResult;

            switch(comparisonOperator)
            {
                default:
                case EQUAL:
                    compareResult = (observedValue == targetValue);
                    break;
                case LESS_THAN:
                    compareResult = (observedValue < targetValue);
                    break;
                case GREATER_THAN:
                    compareResult = (observedValue > targetValue);
                    break;
                case LESS_THAN_OR_EQUAL:
                    compareResult = (observedValue <= targetValue);
                    break;
                case GREATER_THAN_OR_EQUAL:
                    compareResult = (observedValue >= targetValue);
                    break;
                case NOT_EQUAL:
                    compareResult = (observedValue != targetValue);
                    break;
            }

            if (compareResult == FALSE)
                break;

            numPassingTests++;
        }
        if (numPassingTests == numTests)
        {
            ExpandStringsForQuestFlavor(flavorText);
            StringExpandPlaceholders(gStringVar4,playerAdventureText[flavorText].text);
            break;
        }
    }
    return gStringVar4;
}

static void ExpandStringsForQuestFlavor(s32 flavorText)
{
    static u8 *const stringVariables[NUM_STRING_VARIABLES] = {gStringVar1, gStringVar2, gStringVar3 };

    for (u32 stringIndex = 0; stringIndex < NUM_STRING_VARIABLES; stringIndex++)
    {
        enum QuestFlavorGetNameType type = playerAdventureText[flavorText].textComponent[stringIndex].textTargetType;

        if (type == QUEST_FLAVOR_GET_NOTHING)
            continue;

        u32 target = playerAdventureText[flavorText].textComponent[stringIndex].textTargetValue;

        switch(type)
        {
            default:
                break;
            case QUEST_FLAVOR_GET_NAME_MAP:
                GetMapName(stringVariables[stringIndex],Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(target),MAP_NUM(target))->regionMapSectionId,0);
                break;
            case QUEST_FLAVOR_GET_NAME_SPECIES:
                StringCopy(stringVariables[stringIndex],GetSpeciesName(target));
                break;
            case QUEST_FLAVOR_GET_NAME_ITEM:
                StringCopy(stringVariables[stringIndex],GetItemName(target));
                break;
            case QUEST_FLAVOR_GET_NAME_ITEM_PLURAL:
                CopyItemNameHandlePlural(target,stringVariables[stringIndex],3);
                break;
            case QUEST_FLAVOR_GET_NAME_ABILITY:
                StringCopy(stringVariables[stringIndex],GetAbilityName(target));
                break;
            case QUEST_FLAVOR_GET_NAME_MOVE:
                StringCopy(stringVariables[stringIndex],GetMoveName(target));
                break;
            case QUEST_FLAVOR_GET_NAME_QUEST:
                StringCopy(stringVariables[stringIndex],GetQuestName(target));
                break;
        }
    }
}

const u8 *GetQuestDesc_RabiesOutbreak(void)
{
    u8 defeatedGlameowCount = VarGet(VAR_DEFEATED_GLAMEOW_COUNT);
    StringCopy(gStringVar1,GetSpeciesName(QUEST_RABIES_OUTBREAK_SPECIES));
    GetMapName(gStringVar2,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(QUEST_RABIES_OUTBREAK_MAP),MAP_NUM(QUEST_RABIES_OUTBREAK_MAP))->regionMapSectionId,0);
    ConvertIntToDecimalStringN(gStringVar3, (QUEST_RABIES_OUTBREAK_COUNT - defeatedGlameowCount), STR_CONV_MODE_LEFT_ALIGN, CountDigits(QUEST_RABIES_OUTBREAK_COUNT));
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_RABIESOUTBREAK].desc[FLAG_GET_ACTIVE]);
    return gStringVar4;
}

const u8  *GetQuestDesc_BetweenAStoneAndAHardPlace(void)
{
    u32 numRemainingTrolleyRides = (NUM_QUEST_BETWEENASTONEANDAHARDPLACE_TROLLEY_RIDES- GetGameStat(GAME_STAT_TROLLEY_RIDES));

    ConvertIntToDecimalStringN(gStringVar1, numRemainingTrolleyRides, STR_CONV_MODE_LEFT_ALIGN, CountDigits(numRemainingTrolleyRides));

    u32 flag = ReturnQuestState(QUEST_BETWEENASTONEANDAHARDPLACE);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_PSYOP].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_FreshwaterEvolution(void)
{
    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(QUEST_FRESHWATER_EVOLUTION_MAP),MAP_NUM(QUEST_FRESHWATER_EVOLUTION_MAP))->regionMapSectionId,0);
    StringCopy(gStringVar2,GetSpeciesName(QUEST_FRESHWATER_EVOLUTION_SPECIES));
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_FRESHWATEREVOLUTION].desc[FLAG_GET_ACTIVE]);
    return gStringVar4;
}

const u8 *GetQuestDesc_SmoothieCrafting(void)
{
    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(QUEST_SMOOTHIE_CRAFTING_MAP),MAP_NUM(QUEST_SMOOTHIE_CRAFTING_MAP))->regionMapSectionId,0);
    CopyItemNameHandlePlural(QUEST_SMOOTHIE_CRAFTING_PRODUCT,gStringVar3,1);
    Quest_SmoothieCrafting_BufferRecipe();

    u32 flag = ReturnQuestState(QUEST_SMOOTHIECRAFTING);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_SMOOTHIECRAFTING].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_Hodoutunnels(void)
{
    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_HODOUTUNNELS),MAP_NUM(MAP_QUEST_HODOUTUNNELS))->regionMapSectionId,0);

    bool32 talkedToElder = Quest_Hodoutunnels_GetVariable_TalkedToElder();
    u32 flag = ReturnQuestState(QUEST_HODOUTUNNELS);

    if (CheckBagHasItem(ITEM_QUEST_HODOUTUNNELS_TREASURE,1))
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Bring the treasure back to the elder in {STR_VAR_1}."));
    else if (talkedToElder == TRUE && (flag != FLAG_GET_COMPLETED))
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("There’s a red scroll in {STR_VAR_1} that guards the elder’s treasure. Find it!"));
    else
        StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_HODOUTUNNELS].desc[flag]);

    return gStringVar4;
}

const u8 *GetQuestDesc_Psyop(void)
{
    StringCopy(gStringVar1,GetSpeciesName(SPECIES_SINISTEA_PHONY));
    GetMapName(gStringVar2,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_PSYOP),MAP_NUM(MAP_QUEST_PSYOP))->regionMapSectionId,0);
    StringCopy(gStringVar3,GetItemName(ITEM_QUEST_PSYOP_TARGET_BALL));

    u32 flag = ReturnQuestState(QUEST_PSYOP);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_PSYOP].desc[flag]);
    return gStringVar4;
}

const u8  *GetQuestDesc_RockCollector(void)
{
    CopyItemName(ITEM_QUEST_ROCKCOLLECTOR_KIT,gStringVar1);
    Quest_RockCollector_ComposeList();
    u32 flag = ReturnQuestState(QUEST_ROCKCOLLECTOR);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_ROCKCOLLECTOR].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_BodegaBurnout(void)
{
    u32 flag = ReturnQuestState(QUEST_BODEGABURNOUT);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_BODEGABURNOUT].desc[flag]);

    if (QuestMenu_GetSetQuestState(QUEST_WAREHOUSEWARFARE,FLAG_GET_COMPLETED) == FALSE)
        return gStringVar4;

    if (flag != FLAG_GET_COMPLETED)
        return gStringVar4;

    StringAppend(gStringVar4,COMPOUND_STRING(" With Presto’s operations paused, the PokéMart delivery service can now finally start to take off."));
    return gStringVar4;
}

const u8 *GetQuestDesc_GetTheBandBackTogether(void)
{
    CopyItemName(ITEM_MACH_BIKE,gStringVar1);
    u32 flag = ReturnQuestState(QUEST_GETTHEBANDBACKTOGETHER);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_GETTHEBANDBACKTOGETHER].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_RestaurantExpansion1(void)
{
    u32 remaining = Quest_Generic_CountRemainingSubquests(QUEST_RESTAURANTEXPANSION1);

    static const u16 sQuestItems[] =
    {
        ITEM_QUEST_RESTAURANTEXPANSION1_4,
        ITEM_QUEST_RESTAURANTEXPANSION1_3,
        ITEM_QUEST_RESTAURANTEXPANSION1_2,
        ITEM_QUEST_RESTAURANTEXPANSION1_1
    };

    static const u16 sQuestMaps[] =
    {
        MAP_QUEST_RESTAURANTEXPANSION1_4,
        MAP_QUEST_RESTAURANTEXPANSION1_3,
        MAP_QUEST_RESTAURANTEXPANSION1_2,
        MAP_QUEST_RESTAURANTEXPANSION1_1,
    };


    if (remaining >= 1 && remaining <= 4)
    {
        u32 index = remaining - 1;
        u32 item = sQuestItems[index];

        if (!CheckBagHasItem(item, 1))
        {
            GetMapName(gStringVar2, Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_RESTAURANTEXPANSION1_0),MAP_NUM(MAP_QUEST_RESTAURANTEXPANSION1_0))->regionMapSectionId, 0);
            StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Head to {STR_VAR_2} Gym to get the delivery from Belen!"));
            return gStringVar4;
        }

        CopyItemName(item, gStringVar1);
        GetMapName(gStringVar2, Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(sQuestMaps[index]),MAP_NUM(sQuestMaps[index]))->regionMapSectionId, 0);
    }

    u32 flag = ReturnQuestState(QUEST_RESTAURANTEXPANSION1);
    StringExpandPlaceholders(gStringVar4, sSideQuests[QUEST_RESTAURANTEXPANSION1].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_Freetheinnocent(void)
{
    if (!QuestMenu_GetSetQuestState(QUEST_FREETHEINNOCENT,FLAG_GET_ACTIVE))
    {
        u32 flag = ReturnQuestState(QUEST_FREETHEINNOCENT);
        StringExpandPlaceholders(gStringVar4, sSideQuests[QUEST_FREETHEINNOCENT].desc[flag]);
    }
    else if (Quest_Freetheinnocent_CashierSpoken())
    {
        CopyItemNameHandlePlural(ITEM_QUEST_FREETHEINNOCENT_ALIBI,gStringVar1,2);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("If you can find the source of {STR_VAR_1}, you might be able to find an alibi for FindtheguiltyvictimB."));

    }
    else if (Quest_Freetheinnocent_CupFound())
    {
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Does FindtheguiltyvictimB’s empty boba cup have a clue?"));
    }
    else if (Quest_Freetheinnocent_FactsLearned())
    {
        GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_FREETHEINNOCENT_HIKE_STOP_1),MAP_NUM(MAP_QUEST_FREETHEINNOCENT_HIKE_STOP_1))->regionMapSectionId,0);
        GetMapName(gStringVar2,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_FREETHEINNOCENT_HIKE_STOP_2),MAP_NUM(MAP_QUEST_FREETHEINNOCENT_HIKE_STOP_2))->regionMapSectionId,0);
        GetMapName(gStringVar3,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_FREETHEINNOCENT_HIKE_STOP_3),MAP_NUM(MAP_QUEST_FREETHEINNOCENT_HIKE_STOP_3))->regionMapSectionId,0);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("FindtheguiltyvictimB started with a boba in {STR_VAR_1}, stopped in {STR_VAR_2}, and finished at {STR_VAR_3}."));
    }
    else
    {
        u32 flag = ReturnQuestState(QUEST_FREETHEINNOCENT);
        StringExpandPlaceholders(gStringVar4, sSideQuests[QUEST_FREETHEINNOCENT].desc[flag]);
    }

    return gStringVar4;
}

const u8 *GetQuestDesc_RestoreEspuleeOutskirts(void)
{
    CopyItemName(ITEM_QUEST_RESTOREESPULEEGYM_START,gStringVar1);
    GetMapName(gStringVar2,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),MAP_NUM(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN))->regionMapSectionId,0);
    StringCopy(gStringVar3,GetSpeciesName(SPECIES_QUEST_RESTOREESPULEEGYM_TARGET));
    u32 flag = ReturnQuestState(QUEST_RESTOREESPULEEGYM);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_RESTOREESPULEEGYM].desc[flag]);

    if (CheckBagHasItem(ITEM_QUEST_RESTOREESPULEEGYM_A,1))
    {
        CopyItemName(ITEM_QUEST_RESTOREESPULEEGYM_A,gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Find somebody in Resido who wants {STR_VAR_1}!"));
    }
    else if (CheckBagHasItem(ITEM_QUEST_RESTOREESPULEEGYM_B,1))
    {
        CopyItemName(ITEM_QUEST_RESTOREESPULEEGYM_B,gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Find somebody in Resido who wants {STR_VAR_1}!"));
    }
    else if (CheckBagHasItem(ITEM_QUEST_RESTOREESPULEEGYM_C,1))
    {
        CopyItemName(ITEM_QUEST_RESTOREESPULEEGYM_C,gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Find somebody in Resido who wants {STR_VAR_1}!"));
    }
    else if (CheckBagHasItem(ITEM_QUEST_RESTOREESPULEEGYM_E,1))
    {
        CopyItemName(ITEM_QUEST_RESTOREESPULEEGYM_E,gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Find somebody in Resido who wants a {STR_VAR_1}!"));
    }
    else if (QuestMenu_GetSetSubquestState(QUEST_RESTOREESPULEEGYM,FLAG_GET_COMPLETED,SUB_QUEST_6))
    {
        StringCopy(gStringVar1,GetSpeciesName(SPECIES_QUEST_RESTOREESPULEEGYM_TARGET));
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Show Imelda your {STR_VAR_1}!"));
    }
    else if (QuestMenu_GetSetSubquestState(QUEST_RESTOREESPULEEGYM,FLAG_GET_COMPLETED,SUB_QUEST_4))
    {
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("You received an Odd Egg, but will somebody want it?"));
    }
    return gStringVar4;
}

const u8 *GetQuestDesc_Improvbattling(void)
{
    u32 flag = ReturnQuestState(QUEST_IMPROVBATTLING);
    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_IMPROVBATTLING),MAP_NUM(MAP_QUEST_IMPROVBATTLING))->regionMapSectionId,0);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_IMPROVBATTLING].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_Teachatrainertofish(void)
{
    u32 flag = ReturnQuestState(QUEST_TEACHATRAINERTOFISH);
    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_TEACHATRAINERTOFISH),MAP_NUM(MAP_QUEST_TEACHATRAINERTOFISH))->regionMapSectionId,0);
    StringCopy(gStringVar2,GetSpeciesName(VarGet(VAR_QUEST_TEACHATRAINERTOFISH)));
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_TEACHATRAINERTOFISH].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_Wildfirerisk(void)
{
    u32 flag = ReturnQuestState(QUEST_WILDFIRERISK);
    StringCopy(gStringVar1,GetItemName(ITEM_QUEST_WILDFIRERISK_REWARD));
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_WILDFIRERISK].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_Hang20(void)
{
    u32 flag = ReturnQuestState(QUEST_HANG20);
    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_HANG20),MAP_NUM(MAP_QUEST_HANG20))->regionMapSectionId,0);
    ConvertIntToDecimalStringN(gStringVar2, QUEST_HANG20_REQUIRED_WINS, STR_CONV_MODE_LEFT_ALIGN, CountDigits(QUEST_HANG20_REQUIRED_WINS));
    StringCopy(gStringVar3,GetMoveName(MOVE_SURF));
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_HANG20].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_CulturalPurity(void)
{
    u32 flag = ReturnQuestState(QUEST_CULTURALPURITY);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_CULTURALPURITY].desc[flag]);

    if (flag != FLAG_GET_ACTIVE)
        return gStringVar4;

    StringCopy(gStringVar1,GetSpeciesName(SPECIES_QUEST_CULTURAL_PURITY_MASCOT));

    switch (VarGet(VAR_CULTURAL_PURITY))
    {
        case CULTURAL_PURITY_QUEST_1_NOT_STARTED:
        case CULTURAL_PURITY_READY_FOR_A:
        case CULTURAL_PURITY_PAYWALL_A:
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Narrow your party to only two types, and bring the tile to the northeastern bird in the tea leaves."));
            break;
        case CULTURAL_PURITY_OPEN_A:
        case CULTURAL_PURITY_DEFEATED_A1:
        case CULTURAL_PURITY_DEFEATED_A2:
        case CULTURAL_PURITY_DEFEATED_A3:
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Train with the Level A of the Seafoam {STR_VAR_1} Society."));
            break;
        case CULTURAL_PURITY_READY_FOR_B:
        case CULTURAL_PURITY_PAYWALL_B:
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Bring the tile to the southeastern birds of flour and sugar."));
            break;
        case CULTURAL_PURITY_OPEN_B:
        case CULTURAL_PURITY_DEFEATED_B1:
        case CULTURAL_PURITY_DEFEATED_B2:
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Train with the Level B of the Seafoam {STR_VAR_1} Society."));
            break;
        case CULTURAL_PURITY_READY_FOR_C:
        case CULTURAL_PURITY_PAYWALL_C:
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Bring the tile to the bird in the south western passage between two kingdoms."));
            break;
        case CULTURAL_PURITY_OPEN_C:
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Train with the Level C of the Seafoam {STR_VAR_1} Society."));
            break;
        case CULTURAL_PURITY_DEFEATED_C:
        case CULTURAL_PURITY_READY_FOR_D:
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Bring the tile to the northeastern bird’s nest."));
            break;
        default:
        case CULTURAL_PURITY_CHALLENGED_LEADER:
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Help show Shinzo what true strength means. Defeat the Leader of the Seafoam {STR_VAR_1} Society!"));
            break;
    }

    return gStringVar4;
}

const u8 *GetQuestDesc_HybridCulture(void)
{
    u32 flag = ReturnQuestState(QUEST_HYBRIDCULTURE);

    if (flag == FLAG_GET_REWARD)
        GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_HYBRID_CULTURE_START),MAP_NUM(MAP_QUEST_HYBRID_CULTURE_START))->regionMapSectionId,0);

    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_HYBRIDCULTURE].desc[flag]);

    if (flag != FLAG_GET_ACTIVE)
        return gStringVar4;

    if (QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE,FLAG_GET_COMPLETED,SUB_QUEST_1) == FALSE)
    {
        BufferSunriseTimes();
        GetMapName(gStringVar3,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_HYBRID_CULTURE_1),MAP_NUM(MAP_QUEST_HYBRID_CULTURE_1))->regionMapSectionId,0);
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Watch the sun rise from the center of {STR_VAR_3}! Go between {STR_VAR_1} and {STR_VAR_2}."));
    }
    else if (QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE,FLAG_GET_COMPLETED,SUB_QUEST_2) == FALSE)
    {
        GetMapName(gStringVar3,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_HYBRID_CULTURE_2),MAP_NUM(MAP_QUEST_HYBRID_CULTURE_2))->regionMapSectionId,0);
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Go bird watching with Shinzo on {STR_VAR_3}."));
    }
    else if (QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE,FLAG_GET_COMPLETED,SUB_QUEST_3) == FALSE)
    {
        GetMapName(gStringVar3,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_HYBRID_CULTURE_3),MAP_NUM(MAP_QUEST_HYBRID_CULTURE_3))->regionMapSectionId,0);
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Get lunch with Shinzo at {STR_VAR_3} Taco."));
    }
    else if (QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE,FLAG_GET_COMPLETED,SUB_QUEST_4) == FALSE)
    {
        GetMapName(gStringVar3,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_HYBRID_CULTURE_4),MAP_NUM(MAP_QUEST_HYBRID_CULTURE_4))->regionMapSectionId,0);
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Find the deepest room of the {STR_VAR_3}."));
    }
    else if (QuestMenu_GetSetSubquestState(QUEST_HYBRIDCULTURE,FLAG_GET_COMPLETED,SUB_QUEST_5) == FALSE)
    {
        BufferSunsetTimes();
        GetMapName(gStringVar3,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_HYBRID_CULTURE_5),MAP_NUM(MAP_QUEST_HYBRID_CULTURE_5))->regionMapSectionId,0);
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Make the hike up {STR_VAR_3} and watch the sunset. Go between {STR_VAR_1} and {STR_VAR_2}."));
    }

    return gStringVar4;
}

const u8 *GetQuestDesc_InstallNatureProbes(void)
{
    u32 flag = ReturnQuestState(QUEST_INSTALLNATUREPROBES);
    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_INSTALLNATUREPROBES_TARGET),MAP_NUM(MAP_QUEST_INSTALLNATUREPROBES_TARGET))->regionMapSectionId,0);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_INSTALLNATUREPROBES].desc[flag]);

    bool32 probeSet1 = QuestMenu_GetSetSubquestState(QUEST_INSTALLNATUREPROBES,FLAG_GET_COMPLETED,SUB_QUEST_1);
    bool32 probeSet2 = QuestMenu_GetSetSubquestState(QUEST_INSTALLNATUREPROBES,FLAG_GET_COMPLETED,SUB_QUEST_2);
    bool32 probeSet3 = QuestMenu_GetSetSubquestState(QUEST_INSTALLNATUREPROBES,FLAG_GET_COMPLETED,SUB_QUEST_3);

    if (probeSet2 && probeSet3)
    {
        StringAppend(gStringVar4,COMPOUND_STRING(" The last one goes to the deepest part of forest."));
    }
    else if (probeSet1 && probeSet3)
    {
        StringAppend(gStringVar4,COMPOUND_STRING(" The last one goes atop the tallest hill."));
    }
    else if (probeSet1 && probeSet2)
    {
        StringAppend(gStringVar4,COMPOUND_STRING(" The last one goes by the bridge."));
    }
    else if (probeSet1)
    {
        StringAppend(gStringVar4,COMPOUND_STRING(" One goes atop the tallest hill, the other by the bridge."));
    }
    else if (probeSet2)
    {
        StringAppend(gStringVar4,COMPOUND_STRING(" One goes in the deepest forest section, and one by the bridge."));
    }
    else if (probeSet3)
    {
        StringAppend(gStringVar4,COMPOUND_STRING(" One goes in the deepest forest section, the other atop the tallest hill."));
    }
    else
    {
        StringAppend(gStringVar4,COMPOUND_STRING(" One goes in the deepest forest section, one atop the tallest hill, and one by the bridge."));
    }

    return gStringVar4;
}

const u8 *GetQuestDesc_Manhunt(void)
{
    enum QuestCases flag = ReturnQuestState(QUEST_MANHUNT);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_MANHUNT].desc[flag]);

    if ((flag == FLAG_GET_COMPLETED) && FlagGet(FLAG_TIMELINE_TIMETRAVEL))
    {
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Beating up civilizations to hunt down and arrest Vigrim...? What a crazy dream."));
        return gStringVar4;
    }
    else if (flag == FLAG_GET_ACTIVE)
    {
        if ((FlagGet(TRAINER_FLAGS_START + TRAINER_QUEST_MANHUNT_CIVILIAN_1) == FALSE))
        {
            GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_MANHUNT_STOP_1),MAP_NUM(MAP_QUEST_MANHUNT_STOP_1))->regionMapSectionId,0);
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Ramesh believes the {STR_VAR_1} Newspaper might have a lead on where to find Vigrim."));
        }
        else if ((FlagGet(TRAINER_FLAGS_START + TRAINER_QUEST_MANHUNT_CIVILIAN_2) == FALSE))
        {
            GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_MANHUNT_STOP_2),MAP_NUM(MAP_QUEST_MANHUNT_STOP_2))->regionMapSectionId,0);
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("There's a financial tie between The Tide and {STR_VAR_1} Consulting. Go investigate."));
        }
        else if ((FlagGet(TRAINER_FLAGS_START + TRAINER_QUEST_MANHUNT_CIVILIAN_3) == FALSE))
        {
            GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_MANHUNT_STOP_3),MAP_NUM(MAP_QUEST_MANHUNT_STOP_3))->regionMapSectionId,0);
            CopyItemNameHandlePlural(ITEM_DUSK_BALL,gStringVar2,3);
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("The Tide used to buy {STR_VAR_2} in bulk from the {STR_VAR_1} Ball Shop. Go investigate."));
        }
        else if ((FlagGet(TRAINER_FLAGS_START + TRAINER_QUEST_MANHUNT_CIVILIAN_4) == FALSE))
        {
            GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_MANHUNT_STOP_4),MAP_NUM(MAP_QUEST_MANHUNT_STOP_4))->regionMapSectionId,0);
            CopyItemNameHandlePlural(ITEM_DUSK_BALL,gStringVar2,3);
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("The Tide once got a bulk shipment of {STR_VAR_2} sent to {STR_VAR_1}. Go investigate."));
        }
        else if ((FlagGet(TRAINER_FLAGS_START + TRAINER_VIGRIM) == FALSE))
        {
            GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_MANHUNT_STOP_5),MAP_NUM(MAP_QUEST_MANHUNT_STOP_5))->regionMapSectionId,0);
            StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Vigrim has challenged you to a battle at {STR_VAR_1} at night. Defeat them and remove the Tide's leadership!"));
        }
        return gStringVar4;
    }
    return gStringVar4;
}

const u8 *GetQuestDesc_HowDisappointing(void)
{
    enum QuestCases flag = ReturnQuestState(QUEST_HOWDISAPPOINTING);
    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_HOWDISAPPOINTING),MAP_NUM(MAP_QUEST_HOWDISAPPOINTING))->regionMapSectionId,0);

    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_HOWDISAPPOINTING].desc[flag]);

    if ((flag == FLAG_GET_COMPLETED) && FlagGet(FLAG_TIMELINE_TIMETRAVEL))
    {
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Raiding the {STR_VAR_1} Gym, brutalizing Adaora and other comrades...? What a crazy dream."));
        return gStringVar4;
    }

    if ((flag == FLAG_GET_ACTIVE))
    {
        switch (VarGet(VAR_HOWDISAPPOINTING_STATE))
        {
            default:
            case MISSION_ASSIGNED:
                break;
            case GYM_RAID_STARTED:
                StringCopy(gStringVar2,COMPOUND_STRING("east and west sides"));
                StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Don't let The Tide get away! They're hiding somewhere in the {STR_VAR_2} of {STR_VAR_1}."));
                break;
            case GRUNT1_ARRESTED:
                if (FlagGet(TRAINER_FLAGS_START + TRAINER_HOWDISAPPOINTING_GRUNT1))
                {
                    StringCopy(gStringVar2,COMPOUND_STRING("west"));
                }
                else
                {
                    StringCopy(gStringVar2,COMPOUND_STRING("east"));
                }
                StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Don't let The Tide get away! They're hiding somewhere in the {STR_VAR_2} side of {STR_VAR_1}."));
                break;
            case GRUNT2_ARRESTED:
                StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("The police have a read on the leader of The Tide's operation trying to escape near the {STR_VAR_1} entrance. Don't let them escape!"));
                break;
            case SAVED_BEFORE_ADAORA:
                StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Defeat and arrest Adaora in {STR_VAR_1}!"));
                break;
        }
    }

    return gStringVar4;
}

const u8 *GetQuestDesc_Letsburnthismotherdown(void)
{
    enum QuestCases flag = ReturnQuestState(QUEST_LETSBURNTHISMOTHERDOWN);
    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_LETSBURNTHISMOTHERDOWN),MAP_NUM(MAP_QUEST_LETSBURNTHISMOTHERDOWN))->regionMapSectionId,0);

    if ((flag == FLAG_GET_ACTIVE) && IsTrainerDiscovered(TRAINER_BAIYA_LETSBURNTHISMOTHERDOWN))
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Return to {STR_VAR_1} to finally defeat Baiya!"));
    else if ((flag == FLAG_GET_COMPLETED) && FlagGet(FLAG_TIMELINE_TIMETRAVEL))
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Arresting Baiya at {STR_VAR_1} and shutting down The Tide's new base....? What a crazy dream."));
    else
        StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_LETSBURNTHISMOTHERDOWN].desc[flag]);

    return gStringVar4;
}

const u8 *GetQuestDesc_Manofmanyhats(void)
{
    enum QuestCases flag = ReturnQuestState(QUEST_MANOFMANYHATS);
    if (flag == FLAG_GET_ACTIVE)
    {
        GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_ESPULEE_OUTSKIRTS_RANGER),MAP_NUM(MAP_ESPULEE_OUTSKIRTS_RANGER))->regionMapSectionId,0);

        u32 map = 0;
        if (Quest_ManOfManyHats_ShouldStayBoba())
        {
            map = MAP_QUEST_MANOFMANYHATS_RESTAURANT;
            GetMapName(gStringVar2,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map),MAP_NUM(map))->regionMapSectionId,0);
            StringAppend(gStringVar2,COMPOUND_STRING(" Boba Shop"));
        }
        else if (Quest_ManOfManyHats_ShouldStayFish())
        {
            map = MAP_QUEST_MANOFMANYHATS_LAKE;
            GetMapName(gStringVar2,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map),MAP_NUM(map))->regionMapSectionId,0);
        }
        else
        {
            map = MAP_QUEST_MANOFMANYHATS_ARCADE;
            GetMapName(gStringVar2,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map),MAP_NUM(map))->regionMapSectionId,0);
            StringAppend(gStringVar2,COMPOUND_STRING(" Arcade"));
        }

    }

    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_MANOFMANYHATS].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_AngelDelivery(void)
{
    enum QuestCases flag = ReturnQuestState(QUEST_ANGELDELIVERY);

    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_ANGELDELIVERY_ORIGIN),MAP_NUM(MAP_QUEST_ANGELDELIVERY_ORIGIN))->regionMapSectionId,0);
    GetMapName(gStringVar2,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_ANGELDELIVERY_DELIVERY),MAP_NUM(MAP_QUEST_ANGELDELIVERY_DELIVERY))->regionMapSectionId,0);
    GetMapName(gStringVar3,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_ANGELDELIVERY_TARGET),MAP_NUM(MAP_QUEST_ANGELDELIVERY_TARGET))->regionMapSectionId,0);

    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_ANGELDELIVERY].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_AlohaFromAlola(void)
{
    enum QuestCases flag = ReturnQuestState(QUEST_ALOHAFROMALOLA);

    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_ALOHAFROMALOLA_REWARD),MAP_NUM(MAP_QUEST_ALOHAFROMALOLA_REWARD))->regionMapSectionId,0);
    ConvertIntToDecimalStringN(gStringVar2, ALOHAFROMALOLA_PARTY_REQUIREMENT, STR_CONV_MODE_LEFT_ALIGN, CountDigits(ALOHAFROMALOLA_PARTY_REQUIREMENT));

    if ((flag == FLAG_GET_ACTIVE) && (VarGet(VAR_EMRYS_STATE) > EMRYS_QUEST_PROGRESS_LOST_EMRYS_Z_RING))
    {
        StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Assemble a party of {STR_VAR_2} Pokémon that are all found in the Alola region, and meet Emrys in the {STR_VAR_1} Museum lobby."));
        return gStringVar4;
    }

    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_ALOHAFROMALOLA].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_BuildingAnExhibit(void)
{
    enum QuestCases flag = ReturnQuestState(QUEST_BUILDINGANEXHIBIT);

    GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_BUILDINGANEXHIBIT_SUBJECT),MAP_NUM(MAP_QUEST_BUILDINGANEXHIBIT_SUBJECT))->regionMapSectionId,0);

    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_BUILDINGANEXHIBIT].desc[flag]);
    return gStringVar4;
}

const u8 *GetQuestDesc_EcosystemImpactStudy(void)
{
    u32 flag = ReturnQuestState(QUEST_ECOSYSTEMIMPACTSTUDY);
    StringExpandPlaceholders(gStringVar4,sSideQuests[QUEST_ECOSYSTEMIMPACTSTUDY].desc[flag]);

    if (flag == FLAG_GET_COMPLETED)
    {
        StringCopy(gStringVar3,GetSpeciesName(SPECIES_QUEST_ECOSYSTEMIMPACTSTUDY_PET));
    }
    else if ((flag == FLAG_GET_ACTIVE) && QuestMenu_GetSetSubquestState(QUEST_ECOSYSTEMIMPACTSTUDY,FLAG_GET_COMPLETED,SUB_QUEST_2))
    {
        GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_B1),MAP_NUM(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_C1))->regionMapSectionId,0);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Help Dimu to stop {STR_VAR_1} from being overrun by bird Pokemon."));
    }
    else if ((flag == FLAG_GET_ACTIVE) && QuestMenu_GetSetSubquestState(QUEST_ECOSYSTEMIMPACTSTUDY,FLAG_GET_COMPLETED,SUB_QUEST_1))
    {
        GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_B1),MAP_NUM(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_B1))->regionMapSectionId,0);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Help Dimu to stop the bugs swarming {STR_VAR_1}."));
    }
    else if (flag == FLAG_GET_ACTIVE)
    {
        GetMapName(gStringVar1,Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_ORIGIN),MAP_NUM(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_ORIGIN))->regionMapSectionId,0);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Help Dimu restore water to the river on {STR_VAR_1}!"));
    }
    return gStringVar4;
}

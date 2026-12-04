#include "global.h"
#include "clock.h"
#include "new_game.h"
#include "random.h"
#include "quest_logic.h" // siliconQuests
#include "clock.h"
#include "pokemon.h"
#include "roamer.h"
#include "pokemon_size_record.h"
#include "script.h"
#include "lottery_corner.h"
#include "play_time.h"
#include "mauville_old_man.h"
#include "match_call.h"
#include "lilycove_lady.h"
#include "load_save.h"
#include "pokeblock.h"
#include "dewford_trend.h"
#include "berry.h"
#include "rtc.h"
#include "easy_chat.h"
#include "event_data.h"
#include "money.h"
#include "trainer_hill.h"
#include "trainer_tower.h"
#include "tv.h"
#include "coins.h"
#include "text.h"
#include "overworld.h"
#include "mail.h"
#include "battle_records.h"
#include "item.h"
#include "pokedex.h"
#include "apprentice.h"
#include "frontier_util.h"
#include "pokedex.h"
#include "save.h"
#include "link_rfu.h"
#include "main.h"
#include "contest.h"
#include "item_menu.h"
#include "pokemon_storage_system.h"
#include "pokemon_jump.h"
#include "decoration_inventory.h"
#include "secret_base.h"
#include "string_util.h"
#include "player_pc.h"
#include "field_specials.h"
#include "berry_powder.h"
#include "mystery_gift.h"
#include "union_room_chat.h"
#include "constants/items.h" // siliconMerge
#include "ui_options_menu.h" // bootSequence
#include "quests.h" // bootSequence
#include "buzzr.h" // bootSequence
#include "glass.h" // bootSequence
#include "debug.h" // bootSequence
#include "constants/map_groups.h"
#include "constants/items.h"
#include "difficulty.h"
#include "siliconDaycare.h" // siliconDaycare
#include "ui_character_customization_menu.h" // playerCustom
#include "follower_npc.h"
#include "hidden_grotto.h" // hiddenGrotto

extern const u8 EventScript_ResetAllMapFlags[];
extern const u8 EventScript_ResetAllMapFlagsFrlg[];

static void ClearFrontierRecord(void);
static void WarpToTruck(void);
static void ResetMiniGamesRecords(void);
static void ResetItemFlags(void);
static void ResetDexNav(void);

EWRAM_DATA bool8 gDifferentSaveFile = FALSE;
EWRAM_DATA bool8 gEnableContestDebugging = FALSE;

static const struct ContestWinner sContestWinnerPicDummy =
{
    .monName = _(""),
    .trainerName = _("")
};

void SetTrainerId(u32 trainerId, u8 *dst)
{
    dst[0] = trainerId;
    dst[1] = trainerId >> 8;
    dst[2] = trainerId >> 16;
    dst[3] = trainerId >> 24;
}

u32 GetTrainerId(u8 *trainerId)
{
    return (trainerId[3] << 24) | (trainerId[2] << 16) | (trainerId[1] << 8) | (trainerId[0]);
}

void CopyTrainerId(u8 *dst, u8 *src)
{
    s32 i;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        dst[i] = src[i];
}

// Start siliconStarter
//static void InitPlayerTrainerId(void)
//{
void InitPlayerTrainerId(void)
{
    SeedRngAndSetTrainerId();
// End siliconStarter
    u32 trainerId = (Random() << 16) | GetGeneratedTrainerIdLower();
    SetTrainerId(trainerId, gSaveBlock2Ptr->playerTrainerId);
}

// L=A isnt set here for some reason.
static void SetDefaultOptions(void)
{
    // Start bootSequence
    OptionMenu_ResetAllToDefault();
    /*
	gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_MID;
    gSaveBlock2Ptr->optionsWindowFrameType = 0;
    gSaveBlock2Ptr->optionsSound = OPTIONS_SOUND_MONO;
    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
    gSaveBlock2Ptr->regionMapZoom = FALSE;
	*/
    // End bootSequence
}

static void ClearPokedexFlags(void)
{
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    memset(&gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));
    memset(&gSaveBlock2Ptr->pokedex, 0, sizeof(gSaveBlock2Ptr->pokedex)); // pokedex
}

void ClearAllContestWinnerPics(void)
{
    s32 i;

    ClearContestWinnerPicsInContestHall();

    // Clear Museum paintings
    for (i = MUSEUM_CONTEST_WINNERS_START; i < NUM_CONTEST_WINNERS; i++)
        gSaveBlock1Ptr->contestWinners[i] = sContestWinnerPicDummy;
}

static void ClearFrontierRecord(void)
{
    CpuFill32(0, &gSaveBlock2Ptr->frontier, sizeof(gSaveBlock2Ptr->frontier));
#if FREE_EMERALD_BATTLE_FRONTIER == FALSE

    gSaveBlock2Ptr->frontier.opponentNames[0][0] = EOS;
    gSaveBlock2Ptr->frontier.opponentNames[1][0] = EOS;
#endif // siliconFrontier
}

static void WarpToTruck(void)
{
    // Start bootSequence
    // SetWarpDestination(MAP_GROUP(MAP_INSIDE_OF_TRUCK), MAP_NUM(MAP_INSIDE_OF_TRUCK), WARP_ID_NONE, -1, -1);
    FlagSet(FLAG_SPAWN_INVISIBLE);
    SetWarpDestination(MAP_GROUP(MAP_OROLAND_COLISEUM_HALLWAY), MAP_NUM(MAP_OROLAND_COLISEUM_HALLWAY), WARP_ID_NONE, 5, 18);
    /*
    if (IS_FRLG)
        SetWarpDestination(MAP_GROUP(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), MAP_NUM(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), WARP_ID_NONE, 6, 6);
    else
        SetWarpDestination(MAP_GROUP(MAP_INSIDE_OF_TRUCK), MAP_NUM(MAP_INSIDE_OF_TRUCK), WARP_ID_NONE, -1, -1);
    */
    // End bootSequence
    WarpIntoMap();
}

void Sav2_ClearSetDefault(void)
{
    ClearSav2();
    SetDefaultOptions();
}

void ResetMenuAndMonGlobals(void)
{
    gDifferentSaveFile = FALSE;
    ResetPokedexScrollPositions();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetBagScrollPositions();
    ResetPokeblockScrollPositions();
}

void NewGameInitData(void)
{
#if IS_FRLG
    u8 rivalName[PLAYER_NAME_LENGTH + 1];
#endif
    if (gSaveFileStatus == SAVE_STATUS_EMPTY || gSaveFileStatus == SAVE_STATUS_CORRUPT)
    {
        RtcReset();
        gDifferentSaveFile = FALSE;
    }
    else
    {
        gDifferentSaveFile = TRUE;
    }

    StartMenu_HoldPreviousSave();
    StartMenu_ResetAppData();
    memset(gSaveBlock3Ptr->shopBuyAgainItems, ITEM_NONE, MAX_PRESTO_BUY_AGAIN_ITEMS * sizeof(u16));
#if IS_FRLG
    StringCopy(rivalName, gSaveBlock1Ptr->rivalName);
#endif
    gDifferentSaveFile = TRUE;
    gSaveBlock2Ptr->encryptionKey = 0;
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetPokedex();
    ClearFrontierRecord();
    ClearSav1();
    ClearSav3();
    ClearAllMail();
    gSaveBlock2Ptr->specialSaveWarpFlags = 0;
#if FREE_GCNLINKFLAGS == FALSE
    gSaveBlock2Ptr->gcnLinkFlags = 0;
#endif // FREE_GCNLINKFLAGS
    // Start siliconStarter
    //InitPlayerTrainerId();
    InitPlayerTrainerId();
    // End siliconStarter
    PlayTimeCounter_Reset();
    ClearPokedexFlags();
    InitEventData();
    ClearTVShowData();
    ResetGabbyAndTy();
    ClearSecretBases();
    ClearBerryTrees();
    //SetMoney(&gSaveBlock1Ptr->money, 3000); // bootSequence
    SetInitalMoney(); // bootSequence
    SetCoins(0);
    ResetLinkContestBoolean();
    ResetGameStats();
    ClearAllContestWinnerPics();
    ClearPlayerLinkBattleRecords();
    InitSeedotSizeRecord();
    InitLotadSizeRecord();
    gPartiesCount[B_TRAINER_PLAYER] = 0;
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    DeactivateAllRoamers();
    gSaveBlock1Ptr->registeredItem = ITEM_NONE;
    ClearBag();
    // NewGameInitPCItems(); // bootSequence
    ClearPokeblocks();
    ClearDecorationInventories();
    InitEasyChatPhrases();
    SetMauvilleOldMan();
    InitDewfordTrend();
    ResetFanClub();
    ResetLotteryCorner();
    UpdateDailySeed();
    WarpToTruck();
    if (IS_FRLG)
        RunScriptImmediately(EventScript_ResetAllMapFlagsFrlg);
    else
        //RunScriptImmediately(EventScript_ResetAllMapFlags); // storyActionItems
#if IS_FRLG
        StringCopy(gSaveBlock1Ptr->rivalName, rivalName);
#endif
    ResetMiniGamesRecords();
    InitUnionRoomChatRegisteredTexts();
    InitLilycoveLady();
    ResetAllApprenticeData();
    ClearRankingHallRecords();
    InitMatchCallCounters();
    ClearMysteryGift();
    WipeTrainerNameRecords();
    ResetTrainerHillResults();
    ResetTrainerTowerResults();
    ResetContestLinkResults();
    // Start bootSequence
    QuestMenu_ResetMenuSaveData();
    OptionMenu_ResetAllToDefault();
    Buzzr_ResetSaveData();
    Glass_ResetSaveData();
    SetPlayerAvatarToChampion(); // playerCustom
    // End bootSequence
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    ResetItemFlags();
    ResetDexNav();
    ClearSiliconDaycareData(); // siliconDaycare
    ClearFollowerNPCData();
    HiddenGrotto_SetAllSecretFlags(); // hiddenGrotto
    ResetSavedGrottoMon();
    AlolaFromAlola_HideAllOverworldZCrystals(); //siliconQuests
}

static void ResetMiniGamesRecords(void)
{
#if FREE_BERRY_CRUSH == FALSE
    CpuFill16(0, &gSaveBlock2Ptr->berryCrush, sizeof(struct BerryCrush));
    SetBerryPowder(&gSaveBlock2Ptr->berryCrush.berryPowderAmount, 0);
    ResetPokemonJumpRecords();
#endif // FREE_BERRY_CRUSH == FALSE
#if FREE_BERRY_PICK == FALSE
    CpuFill16(0, &gSaveBlock2Ptr->berryPick, sizeof(struct BerryPickingResults));
#endif // FREE_BERRY_PICK == FALSE
// Start siliconMerge
}

void GivePlayerAllTechnicalMachines(void)
{
    DebugAction_PCBag_Fill_PocketTMHM(0);
}

void GivePlayerHealingItems(void)
{
    u32 healingIndex;

    const u32 healingItems[] =
    {
        ITEM_MAX_REVIVE,
        ITEM_MAX_POTION,
        ITEM_MAX_ELIXIR,
    };

    for (healingIndex = 0; healingIndex < ARRAY_COUNT(healingItems); healingIndex++)
        if (CheckBagHasSpace(healingItems[healingIndex],1))
            AddBagItem(healingItems[healingIndex], 1);
}

void SetInitalMoney(void)
{
    SetMoney(&gSaveBlock1Ptr->money, STARTING_MONEY);
// End siliconMerge
}

static void ResetItemFlags(void)
{
#if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_FIRST_TIME
    memset(&gSaveBlock3Ptr->itemFlags, 0, sizeof(gSaveBlock3Ptr->itemFlags));
#endif
}

// Start dexNav
/*
static void ResetDexNav(void)
{
#if USE_DEXNAV_SEARCH_LEVELS == TRUE
    memset(gSaveBlock3Ptr->dexNavSearchLevels, 0, sizeof(gSaveBlock3Ptr->dexNavSearchLevels));
#endif
    gSaveBlock3Ptr->dexNavChain = 0;
}
*/
static void ResetDexNav(void)
{
    memset(gSaveBlock2Ptr->dexNavSearchLevels, 0, sizeof(gSaveBlock2Ptr->dexNavSearchLevels));
    gSaveBlock3Ptr->dexNavChain = 0;
}
// End dexNav

// Start bootSequence
void ResetBagAndParty(void)
{
    ZeroPlayerPartyMons();
    ResetItemFlags();
    ClearBag();
}
// End bootSequence

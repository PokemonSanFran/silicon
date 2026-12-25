#include "quest_logic.h"
#include "quest_flavor_lookup.h"
#include "constants/maps.h"
///////////////////////////////////////////////////////////////////////////////
//////////////////////BEGIN SUBQUEST CUSTOMIZATION/////////////////////////////

//Declaration of subquest structures. Edits to subquests are made here.
#define sub_quest(i, n, d, m, s, st, t) {.id = i, .name = n, .desc = d, .map = m, .sprite = s, .spritetype = st, .type = t}

static const struct SubQuest sBreakTheInternet_Sub[QUEST_BREAKTHEINTERNET_SUB_COUNT] = {

    sub_quest(0,
            gText_Quest_BreakTheInternet_Sub1_Name,
            gText_Quest_BreakTheInternet_Sub1_Desc,
            gText_Quest_BreakTheInternet_Sub1_Map,
            OBJ_EVENT_GFX_REPORTER_F,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Debunked")
            ),
    sub_quest(1,
            gText_Quest_BreakTheInternet_Sub2_Name,
            gText_Quest_BreakTheInternet_Sub2_Desc,
            gText_Quest_BreakTheInternet_Sub2_Map,
            OBJ_EVENT_GFX_REPORTER_M,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Debunked")
            ),
    sub_quest(2,
            gText_Quest_BreakTheInternet_Sub3_Name,
            gText_Quest_BreakTheInternet_Sub3_Desc,
            gText_Quest_BreakTheInternet_Sub3_Map,
            SPECIES_SLURPUFF,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Defeated")
            ),
};

static const struct SubQuest sInstallNatureProbes_Sub[QUEST_INSTALLNATUREPROBES_SUB_COUNT] = {
    sub_quest(3,
            COMPOUND_STRING("Forest"),
            COMPOUND_STRING("You installed a probe for tracking Pokemon deep in the forest."),
            COMPOUND_STRING("LeaverraForest"),
            ITEM_NATURE_PROBE_A,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("PutIn")
            ),
    sub_quest(4,
            COMPOUND_STRING("Hill"),
            COMPOUND_STRING("You installed a probe for tracking Pokemon on a hill."),
            COMPOUND_STRING("LeaverraForest"),
            ITEM_NATURE_PROBE_B,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("PutIn")
            ),
    sub_quest(5,
            COMPOUND_STRING("Bridge"),
            COMPOUND_STRING("You installed a probe for tracking Pokemon by the bridge."),
            COMPOUND_STRING("LeaverraForest"),
            ITEM_NATURE_PROBE_C,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("PutIn")
            ),
};

static const struct SubQuest sRestaurantExpansion1_Sub[QUEST_RESTAURANTEXPANSION1_SUB_COUNT] = {
    sub_quest(6,
            COMPOUND_STRING("Che"),
            COMPOUND_STRING("Delivered the food to the Receptionist!"),
            gText_EspuleeOutskirts,
            ITEM_BELEN_CHE,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Distributed")
            ),
    sub_quest(7,
            COMPOUND_STRING("Karioka"),
            COMPOUND_STRING("Delivered the food to the Receptionist!"),
            gText_TirabudinPlace,
            ITEM_BELEN_KARIOKA,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Distributed")
            ),
    sub_quest(8,
            COMPOUND_STRING("Chebureki"),
            COMPOUND_STRING("Delivered the food to the Receptionist!"),
            gText_PerlaciaCity,
            ITEM_BELEN_CHEBUREKI,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Distributed")
            ),
    sub_quest(9,
            COMPOUND_STRING("Jianbing"),
            COMPOUND_STRING("Delivered the food to the Receptionist!"),
            gText_Chasilla,
            ITEM_BELEN_JIANBING,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Distributed")
            ),
};

static const struct SubQuest sRestaurantExpansion2_Sub[QUEST_RESTAURANTEXPANSION2_SUB_COUNT] = {
    sub_quest(10,
            gText_Quest_RestaurantExpansion2_Sub1_Name,
            gText_Quest_RestaurantExpansion2_Sub1_Desc,
            gText_Quest_RestaurantExpansion2_Sub1_Map,
            OBJ_EVENT_GFX_RESTAURANTEXPANSIONHOSTESS,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(11,
            gText_Quest_RestaurantExpansion2_Sub2_Name,
            gText_Quest_RestaurantExpansion2_Sub2_Desc,
            gText_Quest_RestaurantExpansion2_Sub2_Map,
            OBJ_EVENT_GFX_RESTAURANTEXPANSIONCHEF,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(12,
            gText_Quest_RestaurantExpansion2_Sub3_Name,
            gText_Quest_RestaurantExpansion2_Sub3_Desc,
            gText_Quest_RestaurantExpansion2_Sub3_Map,
            OBJ_EVENT_GFX_RESTAURANTEXPANSIONLINECOOK,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(13,
            gText_Quest_RestaurantExpansion2_Sub4_Name,
            gText_Quest_RestaurantExpansion2_Sub4_Desc,
            gText_Quest_RestaurantExpansion2_Sub4_Map,
            OBJ_EVENT_GFX_RESTAURANTEXPANSIONBUSSER,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
};

static const struct SubQuest sHybridCulture_Sub[QUEST_HYBRIDCULTURE_SUB_COUNT] =
{
    sub_quest(14,
            COMPOUND_STRING("Watch Sunrise"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Pioca Bridge"),
            OBJ_EVENT_GFX_SHINZO,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Discovered")
            ),
    sub_quest(15,
            COMPOUND_STRING("Bird Watching"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Route 12"),
            SPECIES_SQUAWKABILLY_WHITE,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Discovered")
            ),
    sub_quest(16,
            COMPOUND_STRING("Lunch"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Mermereza Taco"),
            OBJ_EVENT_GFX_SHINZO,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Discovered")
            ),
    sub_quest(17,
            COMPOUND_STRING("Exploration"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Chapel of Chimes"),
            OBJ_EVENT_GFX_SHINZO,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Discovered")
            ),
    sub_quest(18,
            COMPOUND_STRING("Hiking"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Torgeot Climb"),
            OBJ_EVENT_GFX_SHINZO,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Discovered")
            ),
};

static const struct SubQuest sBuildingAnExhibit_Sub[QUEST_BUILDINGANEXHIBIT_SUB_COUNT] = {
    sub_quest(19,
            COMPOUND_STRING("Bobblehead"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Halerba City"),
            OBJ_EVENT_GFX_EXHIBITITEMHOLDERA,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(20,
            COMPOUND_STRING("Cape"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Irisina Town"),
            OBJ_EVENT_GFX_EXHIBITITEMHOLDERB,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(21,
            COMPOUND_STRING("Glass"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Cresalta Vista"),
            OBJ_EVENT_GFX_EXHIBITITEMHOLDERC,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(22,
            COMPOUND_STRING("Ticket Stub"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Oroland"),
            OBJ_EVENT_GFX_EXHIBITITEMHOLDERD,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
};

static const struct SubQuest sContractorPorygon_Sub[QUEST_CONTRACTORPORYGON_SUB_COUNT] = {
    sub_quest(23,
            gText_Quest_ContractorPorygon_Sub1_Name,
            gText_Quest_ContractorPorygon_Sub1_Desc,
            gText_Quest_ContractorPorygon_Sub1_Map,
            OBJ_EVENT_GFX_RUNNING_TRIATHLETE_F,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Delivered")
            ),
    sub_quest(24,
            gText_Quest_ContractorPorygon_Sub2_Name,
            gText_Quest_ContractorPorygon_Sub2_Desc,
            gText_Quest_ContractorPorygon_Sub2_Map,
            OBJ_EVENT_GFX_TEALA,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Delivered")
            ),
    sub_quest(25,
            gText_Quest_ContractorPorygon_Sub3_Name,
            gText_Quest_ContractorPorygon_Sub3_Desc,
            gText_Quest_ContractorPorygon_Sub3_Map,
            OBJ_EVENT_GFX_COOK,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Delivered")
            ),
};

static const struct SubQuest sGetTheBandBackTogether_Sub[QUEST_GETTHEBANDBACKTOGETHER_SUB_COUNT] = {
    sub_quest(26,
            COMPOUND_STRING("GetthebandbacktogetherbikerA"),
            COMPOUND_STRING("Informed GetthebandbacktogetherbikerA of the house!"),
            gText_Route98,
            OBJ_EVENT_GFX_QUEST_GETTHEBANDBACKTOGETHERBIKERA,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Informed")
            ),
    sub_quest(27,
            COMPOUND_STRING("GetthebandbacktogetherbikerB"),
            COMPOUND_STRING("Informed GetthebandbacktogetherbikerB of the house!"),
            gText_RouteB,
            OBJ_EVENT_GFX_QUEST_GETTHEBANDBACKTOGETHERBIKERB,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Informed")
            ),
    sub_quest(28,
            COMPOUND_STRING("GetthebandbacktogetherbikerC"),
            COMPOUND_STRING("Informed GetthebandbacktogetherbikerC of the house!"),
            gText_HalerbaWilds,
            OBJ_EVENT_GFX_QUEST_GETTHEBANDBACKTOGETHERBIKERC,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Informed")
            ),
    sub_quest(29,
            COMPOUND_STRING("GetthebandbacktogetherbikerD"),
            COMPOUND_STRING("Informed GetthebandbacktogetherbikerD of the house!"),
            gText_Route12,
            OBJ_EVENT_GFX_QUEST_GETTHEBANDBACKTOGETHERBIKERD,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Informed")
            ),
    sub_quest(30,
            COMPOUND_STRING("GetthebandbacktogetherbikerE"),
            COMPOUND_STRING("Informed GetthebandbacktogetherbikerE of the house!"),
            gText_NongyuBridge,
            OBJ_EVENT_GFX_QUEST_GETTHEBANDBACKTOGETHERBIKERE,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Informed")
            ),
    sub_quest(31,
            COMPOUND_STRING("GetthebandbacktogetherbikerF"),
            COMPOUND_STRING("Informed GetthebandbacktogetherbikerF of the house!"),
            gText_Route18,
            OBJ_EVENT_GFX_QUEST_GETTHEBANDBACKTOGETHERBIKERF,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Informed")
            ),
    sub_quest(32,
            COMPOUND_STRING("GetthebandbacktogetherbikerG"),
            COMPOUND_STRING("Informed GetthebandbacktogetherbikerG of the house!"),
            gText_Route10,
            OBJ_EVENT_GFX_QUEST_GETTHEBANDBACKTOGETHERBIKERG,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Informed")
            ),
};

static const struct SubQuest sChallengeOfThe7Sisters_Sub[QUEST_CHALLENGEOFTHE7SISTERS_SUB_COUNT] = {
    sub_quest(33,
            gText_Quest_ChallengeOfThe7Sisters_Sub1_Name,
            gText_Quest_ChallengeOfThe7Sisters_Sub1_Desc,
            gText_Quest_ChallengeOfThe7Sisters_Sub1_Map,
            OBJ_EVENT_GFX_WOMAN_4,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Completed")
            ),
    sub_quest(34,
            gText_Quest_ChallengeOfThe7Sisters_Sub2_Name,
            gText_Quest_ChallengeOfThe7Sisters_Sub2_Desc,
            gText_Quest_ChallengeOfThe7Sisters_Sub2_Map,
            OBJ_EVENT_GFX_WOMAN_4,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Completed")
            ),
    sub_quest(35,
            gText_Quest_ChallengeOfThe7Sisters_Sub3_Name,
            gText_Quest_ChallengeOfThe7Sisters_Sub3_Desc,
            gText_Quest_ChallengeOfThe7Sisters_Sub3_Map,
            OBJ_EVENT_GFX_WOMAN_4,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Completed")
            ),
    sub_quest(36,
            gText_Quest_ChallengeOfThe7Sisters_Sub4_Name,
            gText_Quest_ChallengeOfThe7Sisters_Sub4_Desc,
            gText_Quest_ChallengeOfThe7Sisters_Sub4_Map,
            OBJ_EVENT_GFX_WOMAN_4,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Completed")
            ),
    sub_quest(37,
            gText_Quest_ChallengeOfThe7Sisters_Sub5_Name,
            gText_Quest_ChallengeOfThe7Sisters_Sub5_Desc,
            gText_Quest_ChallengeOfThe7Sisters_Sub5_Map,
            OBJ_EVENT_GFX_WOMAN_4,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Completed")
            ),
    sub_quest(38,
            gText_Quest_ChallengeOfThe7Sisters_Sub6_Name,
            gText_Quest_ChallengeOfThe7Sisters_Sub6_Desc,
            gText_Quest_ChallengeOfThe7Sisters_Sub6_Map,
            OBJ_EVENT_GFX_WOMAN_4,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Completed")
            ),
    sub_quest(39,
            gText_Quest_ChallengeOfThe7Sisters_Sub7_Name,
            gText_Quest_ChallengeOfThe7Sisters_Sub7_Desc,
            gText_Quest_ChallengeOfThe7Sisters_Sub7_Map,
            OBJ_EVENT_GFX_WOMAN_4,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Completed")
            ),
};

static const struct SubQuest sCutePokemon_Sub[QUEST_CUTEPOKEMON_SUB_COUNT] = {
    sub_quest(40,
            gText_Quest_CutePokemon_Sub1_Name,
            gText_Quest_CutePokemon_Sub1_Desc,
            gText_Quest_CutePokemon_Sub1_Map,
            SPECIES_DUSKULL,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(41,
            gText_Quest_CutePokemon_Sub2_Name,
            gText_Quest_CutePokemon_Sub2_Desc,
            gText_Quest_CutePokemon_Sub2_Map,
            SPECIES_SCRAFTY,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(42,
            gText_Quest_CutePokemon_Sub3_Name,
            gText_Quest_CutePokemon_Sub3_Desc,
            gText_Quest_CutePokemon_Sub3_Map,
            SPECIES_TEDDIURSA,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(43,
            gText_Quest_CutePokemon_Sub4_Name,
            gText_Quest_CutePokemon_Sub4_Desc,
            gText_Quest_CutePokemon_Sub4_Map,
            SPECIES_EISCUE,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
};

static const struct SubQuest sWallaceArmy_Sub[QUEST_WALLACEARMY_SUB_COUNT] = {
    sub_quest(
            44,
            COMPOUND_STRING("Wallacearmystanb"),
            COMPOUND_STRING("Wallacearmystanb was defeated and subdued."),
            COMPOUND_STRING("Route 1"),
            OBJ_EVENT_QUEST_WALLACEARMY_STAN_B,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("")
            ),
    sub_quest(
            45,
            COMPOUND_STRING("Wallacearmystanc"),
            COMPOUND_STRING("Wallacearmystanc was defeated and subdued."),
            COMPOUND_STRING("Route 99"),
            OBJ_EVENT_QUEST_WALLACEARMY_STAN_C,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("")
            ),
    sub_quest(
            46,
            COMPOUND_STRING("Wallacearmystand"),
            COMPOUND_STRING("Wallacearmystand was defeated and subdued."),
            COMPOUND_STRING("Route 9"),
            OBJ_EVENT_QUEST_WALLACEARMY_STAN_D,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("")
            ),
    sub_quest(
            47,
            COMPOUND_STRING("Wallacearmystane"),
            COMPOUND_STRING("Wallacearmystane was defeated and subdued."),
            COMPOUND_STRING("Torgeot Climb"),
            OBJ_EVENT_QUEST_WALLACEARMY_STAN_E,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("")
            ),
    sub_quest(
            48,
            COMPOUND_STRING("Wallacearmystanf"),
            COMPOUND_STRING("Wallacearmystanf was defeated and subdued."),
            COMPOUND_STRING("Naval Base Exterior"),
            OBJ_EVENT_QUEST_WALLACEARMY_STAN_F,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("")
            ),
};

static const struct SubQuest sDexCompletion_Sub[QUEST_DEXCOMPLETION_SUB_COUNT] = {
    sub_quest(49,
            gText_Quest_DexCompletion_Sub1_Name,
            gText_Quest_DexCompletion_Sub1_Desc,
            gText_Quest_DexCompletion_Sub1_Map,
            ITEM_OVAL_CHARM,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Completed")
            ),
    sub_quest(50,
            gText_Quest_DexCompletion_Sub2_Name,
            gText_Quest_DexCompletion_Sub2_Desc,
            gText_Quest_DexCompletion_Sub2_Map,
            ITEM_SHINY_CHARM,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Completed")
            ),
};

static const struct SubQuest sKitchenVolunteering_Sub[QUEST_KITCHENVOLUNTEERING_SUB_COUNT] = {
    sub_quest(51,
            COMPOUND_STRING("Rice"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Flowers Basement"),
            ITEM_QUEST_KITCHENVOLUNTEERING_A,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
    sub_quest(52,
            COMPOUND_STRING("Seasoning Mix"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Flowers Basement"),
            ITEM_QUEST_KITCHENVOLUNTEERING_B,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
    sub_quest(53,
            COMPOUND_STRING("Arboliva Oil"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Flowers Basement"),
            ITEM_QUEST_KITCHENVOLUNTEERING_C,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
    sub_quest(54,
            COMPOUND_STRING("Tahini"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Flowers Basement"),
            ITEM_QUEST_KITCHENVOLUNTEERING_D,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
    sub_quest(55,
            COMPOUND_STRING("Lentils"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Flowers Basement"),
            ITEM_QUEST_KITCHENVOLUNTEERING_E,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
};

static const struct SubQuest sArtisanBalls_Sub[QUEST_ARTISANBALLS_SUB_COUNT] = {
    sub_quest(56,
            gText_Quest_ArtisanBalls_Sub1_Name,
            gText_Quest_ArtisanBalls_Sub1_Desc,
            gText_Quest_ArtisanBalls_Sub1_Map,
            ITEM_FAST_BALL,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Tested")
            ),
    sub_quest(57,
            gText_Quest_ArtisanBalls_Sub2_Name,
            gText_Quest_ArtisanBalls_Sub2_Desc,
            gText_Quest_ArtisanBalls_Sub2_Map,
            ITEM_LEVEL_BALL,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Tested")
            ),
    sub_quest(58,
            gText_Quest_ArtisanBalls_Sub3_Name,
            gText_Quest_ArtisanBalls_Sub3_Desc,
            gText_Quest_ArtisanBalls_Sub3_Map,
            ITEM_LURE_BALL,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Tested")
            ),
    sub_quest(59,
            gText_Quest_ArtisanBalls_Sub4_Name,
            gText_Quest_ArtisanBalls_Sub4_Desc,
            gText_Quest_ArtisanBalls_Sub4_Map,
            ITEM_HEAVY_BALL,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Tested")
            ),
    sub_quest(60,
            gText_Quest_ArtisanBalls_Sub5_Name,
            gText_Quest_ArtisanBalls_Sub5_Desc,
            gText_Quest_ArtisanBalls_Sub5_Map,
            ITEM_LOVE_BALL,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Tested")
            ),
    sub_quest(61,
            gText_Quest_ArtisanBalls_Sub6_Name,
            gText_Quest_ArtisanBalls_Sub6_Desc,
            gText_Quest_ArtisanBalls_Sub6_Map,
            ITEM_FRIEND_BALL,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Tested")
            ),
    sub_quest(62,
            gText_Quest_ArtisanBalls_Sub7_Name,
            gText_Quest_ArtisanBalls_Sub7_Desc,
            gText_Quest_ArtisanBalls_Sub7_Map,
            ITEM_MOON_BALL,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Tested")
            ),
};

static const struct SubQuest sArtisanBalls2_Sub[QUEST_ARTISANBALLS2_SUB_COUNT] = {
    sub_quest(63,
            gText_Quest_ArtisanBalls2_Sub1_Name,
            gText_Quest_ArtisanBalls2_Sub1_Desc,
            gText_Quest_ArtisanBalls2_Sub1_Map,
            OBJ_EVENT_GFX_MANIAC,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(64,
            gText_Quest_ArtisanBalls2_Sub2_Name,
            gText_Quest_ArtisanBalls2_Sub2_Desc,
            gText_Quest_ArtisanBalls2_Sub2_Map,
            OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(65,
            gText_Quest_ArtisanBalls2_Sub3_Name,
            gText_Quest_ArtisanBalls2_Sub3_Desc,
            gText_Quest_ArtisanBalls2_Sub3_Map,
            OBJ_EVENT_GFX_MAN_1,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
};

static const struct SubQuest sNeighborhoodCleanUp_Sub[QUEST_NEIGHBORHOODCLEANUP_SUB_COUNT] = {
    sub_quest(66,
            gText_Quest_NeighborhoodCleanUp_Sub1_Name,
            gText_Quest_NeighborhoodCleanUp_Sub1_Desc,
            gText_Quest_NeighborhoodCleanUp_Sub1_Map,
            OBJ_EVENT_GFX_MAN_2,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(67,
            gText_Quest_NeighborhoodCleanUp_Sub2_Name,
            gText_Quest_NeighborhoodCleanUp_Sub2_Desc,
            gText_Quest_NeighborhoodCleanUp_Sub2_Map,
            OBJ_EVENT_GFX_FISHERMAN,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(68,
            gText_Quest_NeighborhoodCleanUp_Sub3_Name,
            gText_Quest_NeighborhoodCleanUp_Sub3_Desc,
            gText_Quest_NeighborhoodCleanUp_Sub3_Map,
            OBJ_EVENT_GFX_CAMPER,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(69,
            gText_Quest_NeighborhoodCleanUp_Sub4_Name,
            gText_Quest_NeighborhoodCleanUp_Sub4_Desc,
            gText_Quest_NeighborhoodCleanUp_Sub4_Map,
            OBJ_EVENT_GFX_BEAUTY,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(70,
            gText_Quest_NeighborhoodCleanUp_Sub5_Name,
            gText_Quest_NeighborhoodCleanUp_Sub5_Desc,
            gText_Quest_NeighborhoodCleanUp_Sub5_Map,
            OBJ_EVENT_GFX_GIRL_1,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
};

static const struct SubQuest sNeighborhoodCleanUp2_Sub[QUEST_NEIGHBORHOODCLEANUP2_SUB_COUNT] = {
    sub_quest(71,
            gText_Quest_NeighborhoodCleanUp2_Sub1_Name,
            gText_Quest_NeighborhoodCleanUp2_Sub1_Desc,
            gText_Quest_NeighborhoodCleanUp2_Sub1_Map,
            OBJ_EVENT_GFX_MAN_2,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(72,
            gText_Quest_NeighborhoodCleanUp2_Sub2_Name,
            gText_Quest_NeighborhoodCleanUp2_Sub2_Desc,
            gText_Quest_NeighborhoodCleanUp2_Sub2_Map,
            OBJ_EVENT_GFX_FISHERMAN,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(73,
            gText_Quest_NeighborhoodCleanUp2_Sub3_Name,
            gText_Quest_NeighborhoodCleanUp2_Sub3_Desc,
            gText_Quest_NeighborhoodCleanUp2_Sub3_Map,
            OBJ_EVENT_GFX_CAMPER,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(74,
            gText_Quest_NeighborhoodCleanUp2_Sub4_Name,
            gText_Quest_NeighborhoodCleanUp2_Sub4_Desc,
            gText_Quest_NeighborhoodCleanUp2_Sub4_Map,
            OBJ_EVENT_GFX_BEAUTY,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
};

static const struct SubQuest sNeighborhoodCleanUp3_Sub[QUEST_NEIGHBORHOODCLEANUP3_SUB_COUNT] = {
    sub_quest(75,
            gText_Quest_NeighborhoodCleanUp3_Sub1_Name,
            gText_Quest_NeighborhoodCleanUp3_Sub1_Desc,
            gText_Quest_NeighborhoodCleanUp3_Sub1_Map,
            OBJ_EVENT_GFX_MAN_2,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(76,
            gText_Quest_NeighborhoodCleanUp3_Sub2_Name,
            gText_Quest_NeighborhoodCleanUp3_Sub2_Desc,
            gText_Quest_NeighborhoodCleanUp3_Sub2_Map,
            OBJ_EVENT_GFX_FISHERMAN,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(77,
            gText_Quest_NeighborhoodCleanUp3_Sub3_Name,
            gText_Quest_NeighborhoodCleanUp3_Sub3_Desc,
            gText_Quest_NeighborhoodCleanUp3_Sub3_Map,
            OBJ_EVENT_GFX_CAMPER,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
};

static const struct SubQuest sRockCollector_Sub[QUEST_ROCKCOLLECTOR_SUB_COUNT] = {
    sub_quest(78,
            COMPOUND_STRING("Fire Stone"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Underground"),
            ITEM_FIRE_STONE,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Delivered")
            ),
    sub_quest(79,
            COMPOUND_STRING("Water Stone"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Underground"),
            ITEM_WATER_STONE,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Delivered")
            ),
    sub_quest(80,
            COMPOUND_STRING("Thunder Stone"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Underground"),
            ITEM_THUNDER_STONE,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Delivered")
            ),
    sub_quest(81,
            COMPOUND_STRING("Leaf Stone"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Underground"),
            ITEM_LEAF_STONE,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Delivered")
            ),
    sub_quest(82,
            COMPOUND_STRING("Moon Stone"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Underground"),
            ITEM_MOON_STONE,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Delivered")
            ),
};

static const struct SubQuest sHiddenGrottoMapping_Sub[QUEST_HIDDENGROTTOMAPPING_SUB_COUNT] = {
    sub_quest(83,
            gText_Quest_HiddenGrottoMapping_Sub1_Name,
            gText_Quest_HiddenGrottoMapping_Sub1_Desc,
            gText_Quest_HiddenGrottoMapping_Sub1_Map,
            OBJ_EVENT_GFX_CAMPER,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Discovered")
            ),
    sub_quest(84,
            gText_Quest_HiddenGrottoMapping_Sub2_Name,
            gText_Quest_HiddenGrottoMapping_Sub2_Desc,
            gText_Quest_HiddenGrottoMapping_Sub2_Map,
            OBJ_EVENT_GFX_CAMPER,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Discovered")
            ),
    sub_quest(85,
            gText_Quest_HiddenGrottoMapping_Sub3_Name,
            gText_Quest_HiddenGrottoMapping_Sub3_Desc,
            gText_Quest_HiddenGrottoMapping_Sub3_Map,
            OBJ_EVENT_GFX_CAMPER,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Discovered")
            ),
};

static const struct SubQuest sUltraWormholeResearch_Sub[QUEST_ULTRAWORMHOLERESEARCH_SUB_COUNT] = {
    sub_quest(86,
            gText_Quest_UltraWormholeResearch_Sub1_Name,
            gText_Quest_UltraWormholeResearch_Sub1_Desc,
            gText_Quest_UltraWormholeResearch_Sub1_Map,
            SPECIES_POIPOLE,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
    sub_quest(87,
            gText_Quest_UltraWormholeResearch_Sub2_Name,
            gText_Quest_UltraWormholeResearch_Sub2_Desc,
            gText_Quest_UltraWormholeResearch_Sub2_Map,
            SPECIES_DUSCLOPS,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
    sub_quest(88,
            gText_Quest_UltraWormholeResearch_Sub3_Name,
            gText_Quest_UltraWormholeResearch_Sub3_Desc,
            gText_Quest_UltraWormholeResearch_Sub3_Map,
            SPECIES_VOLCARONA,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
    sub_quest(89,
            gText_Quest_UltraWormholeResearch_Sub4_Name,
            gText_Quest_UltraWormholeResearch_Sub4_Desc,
            gText_Quest_UltraWormholeResearch_Sub4_Map,
            SPECIES_CAMERUPT,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
    sub_quest(90,
            gText_Quest_UltraWormholeResearch_Sub5_Name,
            gText_Quest_UltraWormholeResearch_Sub5_Desc,
            gText_Quest_UltraWormholeResearch_Sub5_Map,
            SPECIES_DEINO,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
    sub_quest(91,
            gText_Quest_UltraWormholeResearch_Sub6_Name,
            gText_Quest_UltraWormholeResearch_Sub6_Desc,
            gText_Quest_UltraWormholeResearch_Sub6_Map,
            SPECIES_NOIVERN,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
    sub_quest(92,
            gText_Quest_UltraWormholeResearch_Sub7_Name,
            gText_Quest_UltraWormholeResearch_Sub7_Desc,
            gText_Quest_UltraWormholeResearch_Sub7_Map,
            SPECIES_SHUCKLE,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
    sub_quest(93,
            gText_Quest_UltraWormholeResearch_Sub8_Name,
            gText_Quest_UltraWormholeResearch_Sub8_Desc,
            gText_Quest_UltraWormholeResearch_Sub8_Map,
            SPECIES_KINGLER,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
    sub_quest(94,
            gText_Quest_UltraWormholeResearch_Sub9_Name,
            gText_Quest_UltraWormholeResearch_Sub9_Desc,
            gText_Quest_UltraWormholeResearch_Sub9_Map,
            SPECIES_ORBEETLE,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
    sub_quest(95,
            gText_Quest_UltraWormholeResearch_Sub10_Name,
            gText_Quest_UltraWormholeResearch_Sub10_Desc,
            gText_Quest_UltraWormholeResearch_Sub10_Map,
            SPECIES_DONPHAN,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
};

static const struct SubQuest sWildfireRisk_Sub[QUEST_WILDFIRERISK_SUB_COUNT] = {
    sub_quest(96,
            COMPOUND_STRING("Halerba Wilds Brush"),
            COMPOUND_STRING("You cleared some brush in the Halerba Wilds."),
            COMPOUND_STRING("Halerba Wilds"),
            OBJ_EVENT_GFX_CUTTABLE_TREE,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Cut")
            ),
    sub_quest(97,
            COMPOUND_STRING("Halerba Wilds Brush"),
            COMPOUND_STRING("You cleared some brush in the Halerba Wilds."),
            COMPOUND_STRING("Halerba Wilds"),
            OBJ_EVENT_GFX_CUTTABLE_TREE,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Cut")
            ),
    sub_quest(98,
            COMPOUND_STRING("Naval Base Brush"),
            COMPOUND_STRING("You cleared some brush in the Naval Base."),
            COMPOUND_STRING("Naval Base"),
            OBJ_EVENT_GFX_CUTTABLE_TREE,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Cut")
            ),
    sub_quest(99,
            COMPOUND_STRING("Naval Base Brush"),
            COMPOUND_STRING("You cleared some brush in the Naval Base."),
            COMPOUND_STRING("Naval Base"),
            OBJ_EVENT_GFX_CUTTABLE_TREE,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Cut")
            ),
    sub_quest(100,
            COMPOUND_STRING("Naval Base Brush"),
            COMPOUND_STRING("You cleared some brush in the Naval Base."),
            COMPOUND_STRING("Naval Base"),
            OBJ_EVENT_GFX_CUTTABLE_TREE,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Cut")
            ),
    sub_quest(101,
            COMPOUND_STRING("Route 3 Brush"),
            COMPOUND_STRING("You cleared the brush on Route 3"),
            COMPOUND_STRING("Route 3"),
            OBJ_EVENT_GFX_CUTTABLE_TREE,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Cut")
            ),
    sub_quest(102,
            COMPOUND_STRING("Route 3 Brush"),
            COMPOUND_STRING("You cleared the brush on Route 3"),
            COMPOUND_STRING("Route 3"),
            OBJ_EVENT_GFX_CUTTABLE_TREE,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Cut")
            ),
};

static const struct SubQuest sTheBoyWhoCriesWithWolves_Sub[QUEST_THEBOYWHOCRIESWITHWOLVES_SUB_COUNT]
= {
    sub_quest(103,
            COMPOUND_STRING("First Aid Kit"),
            COMPOUND_STRING("You found Boycrieswolvesdoctor's First Aid Kit."),
            COMPOUND_STRING("Lake Wajabi"),
            ITEM_QUEST_THEBOYWHOCRIESWITHWOLVES_FIRSTAIDKIT,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
    sub_quest(104,
            COMPOUND_STRING("Cell Phone"),
            COMPOUND_STRING("You found Boycrieswolvesdoctor's Cell Phone."),
            COMPOUND_STRING("Lake Wajabi"),
            ITEM_QUEST_THEBOYWHOCRIESWITHWOLVES_CELLPHONE,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
    sub_quest(105,
            COMPOUND_STRING("Jeans"),
            COMPOUND_STRING("You found Boycrieswolvesdoctor's Jeans."),
            COMPOUND_STRING("Lake Wajabi"),
            ITEM_QUEST_THEBOYWHOCRIESWITHWOLVES_JEANS,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
};

static const struct SubQuest sTaxicabturnaround_Sub[QUEST_TAXICABTURNAROUND_SUB_COUNT] = {
    sub_quest(112,
            gText_Quest_TaxicabturnaroundSea_Sub1_Name,
            gText_Quest_TaxicabturnaroundSea_Sub1_Desc,
            gText_Quest_TaxicabturnaroundSea_Sub1_Map,
            SPECIES_LAPRAS,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(113,
            gText_Quest_TaxicabturnaroundSea_Sub2_Name,
            gText_Quest_TaxicabturnaroundSea_Sub2_Desc,
            gText_Quest_TaxicabturnaroundSea_Sub2_Map,
            SPECIES_LAPRAS,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(114,
            gText_Quest_TaxicabturnaroundSea_Sub3_Name,
            gText_Quest_TaxicabturnaroundSea_Sub3_Desc,
            gText_Quest_TaxicabturnaroundSea_Sub3_Map,
            SPECIES_LAPRAS,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(115,
            gText_Quest_TaxicabturnaroundSea_Sub4_Name,
            gText_Quest_TaxicabturnaroundSea_Sub4_Desc,
            gText_Quest_TaxicabturnaroundSea_Sub4_Map,
            SPECIES_LAPRAS,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(116,
            gText_Quest_TaxicabturnaroundSea_Sub5_Name,
            gText_Quest_TaxicabturnaroundSea_Sub5_Desc,
            gText_Quest_TaxicabturnaroundSea_Sub5_Map,
            SPECIES_LAPRAS,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(117,
            gText_Quest_TaxicabturnaroundSea_Sub6_Name,
            gText_Quest_TaxicabturnaroundSea_Sub6_Desc,
            gText_Quest_TaxicabturnaroundSea_Sub6_Map,
            SPECIES_LAPRAS,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(118,
            gText_Quest_TaxicabturnaroundAir_Sub1_Name,
            gText_Quest_TaxicabturnaroundAir_Sub1_Desc,
            gText_Quest_TaxicabturnaroundAir_Sub1_Map,
            SPECIES_PIDGEOT,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(119,
            gText_Quest_TaxicabturnaroundAir_Sub2_Name,
            gText_Quest_TaxicabturnaroundAir_Sub2_Desc,
            gText_Quest_TaxicabturnaroundAir_Sub2_Map,
            SPECIES_PIDGEOT,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(120,
            gText_Quest_TaxicabturnaroundAir_Sub3_Name,
            gText_Quest_TaxicabturnaroundAir_Sub3_Desc,
            gText_Quest_TaxicabturnaroundAir_Sub3_Map,
            SPECIES_PIDGEOT,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(121,
            gText_Quest_TaxicabturnaroundAir_Sub4_Name,
            gText_Quest_TaxicabturnaroundAir_Sub4_Desc,
            gText_Quest_TaxicabturnaroundAir_Sub4_Map,
            SPECIES_PIDGEOT,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(122,
            gText_Quest_TaxicabturnaroundAir_Sub5_Name,
            gText_Quest_TaxicabturnaroundAir_Sub5_Desc,
            gText_Quest_TaxicabturnaroundAir_Sub5_Map,
            SPECIES_PIDGEOT,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(123,
            gText_Quest_TaxicabturnaroundAir_Sub6_Name,
            gText_Quest_TaxicabturnaroundAir_Sub6_Desc,
            gText_Quest_TaxicabturnaroundAir_Sub6_Map,
            SPECIES_PIDGEOT,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(124,
            gText_Quest_TaxicabturnaroundLand_Sub1_Name,
            gText_Quest_TaxicabturnaroundLand_Sub1_Desc,
            gText_Quest_TaxicabturnaroundLand_Sub1_Map,
            SPECIES_DODRIO,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(125,
            gText_Quest_TaxicabturnaroundLand_Sub2_Name,
            gText_Quest_TaxicabturnaroundLand_Sub2_Desc,
            gText_Quest_TaxicabturnaroundLand_Sub2_Map,
            SPECIES_DODRIO,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(126,
            gText_Quest_TaxicabturnaroundLand_Sub3_Name,
            gText_Quest_TaxicabturnaroundLand_Sub3_Desc,
            gText_Quest_TaxicabturnaroundLand_Sub3_Map,
            SPECIES_DODRIO,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(127,
            gText_Quest_TaxicabturnaroundLand_Sub4_Name,
            gText_Quest_TaxicabturnaroundLand_Sub4_Desc,
            gText_Quest_TaxicabturnaroundLand_Sub4_Map,
            SPECIES_DODRIO,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(128,
            gText_Quest_TaxicabturnaroundLand_Sub5_Name,
            gText_Quest_TaxicabturnaroundLand_Sub5_Desc,
            gText_Quest_TaxicabturnaroundLand_Sub5_Map,
            SPECIES_DODRIO,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(129,
            gText_Quest_TaxicabturnaroundLand_Sub6_Name,
            gText_Quest_TaxicabturnaroundLand_Sub6_Desc,
            gText_Quest_TaxicabturnaroundLand_Sub6_Map,
            SPECIES_DODRIO,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(130,
            gText_Quest_TaxicabturnaroundLand_Sub7_Name,
            gText_Quest_TaxicabturnaroundLand_Sub7_Desc,
            gText_Quest_TaxicabturnaroundLand_Sub7_Map,
            SPECIES_DODRIO,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Gave")
            ),
};

static const struct SubQuest sPersuasivePassenger_Sub[QUEST_PERSUASIVEPASSENGER_SUB_COUNT] = {
    sub_quest(131,
            gText_Quest_PersuasivePassenger_Sub1_Name,
            gText_Quest_PersuasivePassenger_Sub1_Desc,
            gText_Quest_PersuasivePassenger_Sub1_Map,
            OBJ_EVENT_GFX_GIRL_3,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Helped")
            ),
    sub_quest(132,
            gText_Quest_PersuasivePassenger_Sub2_Name,
            gText_Quest_PersuasivePassenger_Sub2_Desc,
            gText_Quest_PersuasivePassenger_Sub2_Map,
            OBJ_EVENT_GFX_WOMAN_1,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Helped")
            ),
    sub_quest(133,
            gText_Quest_PersuasivePassenger_Sub3_Name,
            gText_Quest_PersuasivePassenger_Sub3_Desc,
            gText_Quest_PersuasivePassenger_Sub3_Map,
            OBJ_EVENT_GFX_HIKER,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
};

static const struct SubQuest sBodegaBurnout_Sub[QUEST_BODEGABURNOUT_SUB_COUNT] = {
    sub_quest(134,
            COMPOUND_STRING("Bodegaburnoutdelivery_Strength_H"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route10,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_CAPHE,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(135,
            COMPOUND_STRING("Bodegaburnoutdelivery_A"),
            gText_ExpandedPlaceholder_Empty,
            gText_PiocaBridge,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_QIU,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(136,
            COMPOUND_STRING("Bodegaburnoutdelivery_B"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route1,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_HALAI,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(137,
            COMPOUND_STRING("Bodegaburnoutdelivery_Cut_C"),
            gText_ExpandedPlaceholder_Empty,
            gText_Navalbase,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_OROLAND,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(138,
            COMPOUND_STRING("Bodegaburnoutdelivery_Strength_I"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route13,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_TORA,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(139,
            COMPOUND_STRING("Bodegaburnoutdelivery_Rock_Smash_F"),
            gText_ExpandedPlaceholder_Empty,
            gText_HalerbaWilds,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_HALERBA,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(140,
            COMPOUND_STRING("Bodegaburnoutdelivery_Whirlpool_J"),
            gText_ExpandedPlaceholder_Empty,
            gText_RouteE,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_CRESALTA,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(141,
            COMPOUND_STRING("Bodegaburnoutdelivery_Rock_Smash_G"),
            gText_ExpandedPlaceholder_Empty,
            gText_Robinwilltunnel,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_IRISINA,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(142,
            COMPOUND_STRING("Bodegaburnoutdelivery_Cut_D"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route100,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_HODOU,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(143,
            COMPOUND_STRING("Bodegaburnoutdelivery_Cut_E"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route3,
            ITEM_QUEST_BODEGABURNOUT_DELIVERY_ZENZU,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Gave")
            ),
    sub_quest(144,
            COMPOUND_STRING("Bodegaburnoutrescue_Rock_Smash_O"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route11,
            OBJ_EVENT_GFX_BODEGABURNOUTRESCUE_ROCK_SMASH_O,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Rescued")
            ),
    sub_quest(145,
            COMPOUND_STRING("Bodegaburnoutrescue_Cut_M"),
            gText_ExpandedPlaceholder_Empty,
            gText_HalerbaWilds,
            OBJ_EVENT_GFX_BODEGABURNOUTRESCUE_CUT_M,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Rescued")
            ),
    sub_quest(146,
            COMPOUND_STRING("Bodegaburnoutrescue_Strength_Q"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route14,
            OBJ_EVENT_GFX_BODEGABURNOUTRESCUE_STRENGTH_Q,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Rescued")
            ),
    sub_quest(147,
            COMPOUND_STRING("Bodegaburnoutrescue_Dive_N"),
            gText_ExpandedPlaceholder_Empty,
            gText_Arantraz,
            OBJ_EVENT_GFX_BODEGABURNOUTRESCUE_DIVE_N,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Rescued")
            ),
    sub_quest(148,
            COMPOUND_STRING("Bodegaburnoutrescue_K"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route2,
            OBJ_EVENT_GFX_BODEGABURNOUTRESCUE_K,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Rescued")
            ),
    sub_quest(149,
            COMPOUND_STRING("Bodegaburnoutrescue_Rock_Smash_P"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route12,
            OBJ_EVENT_GFX_BODEGABURNOUTRESCUE_ROCK_SMASH_P,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Rescued")
            ),
    sub_quest(150,
            COMPOUND_STRING("Bodegaburnoutrescue_L"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route7,
            OBJ_EVENT_GFX_BODEGABURNOUTRESCUE_L,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Rescued")
            ),
    sub_quest(151,
            COMPOUND_STRING("Bodegaburnoutrescue_Whirlpool_S"),
            gText_ExpandedPlaceholder_Empty,
            gText_RouteA,
            OBJ_EVENT_GFX_BODEGABURNOUTRESCUE_WHIRLPOOL_S,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Rescued")
            ),
    sub_quest(152,
            COMPOUND_STRING("Bodegaburnoutrescue_Strength_R"),
            gText_ExpandedPlaceholder_Empty,
            gText_Route4,
            OBJ_EVENT_GFX_BODEGABURNOUTRESCUE_STRENGTH_R,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Rescued")
            ),
};

static const struct SubQuest sWarehouseWarfare_Sub[QUEST_WAREHOUSEWARFARE_SUB_COUNT] = {
    sub_quest(153,
            gText_Quest_WarehouseWarfare_Sub1_Name,
            gText_Quest_WarehouseWarfare_Sub1_Desc,
            gText_Quest_WarehouseWarfare_Sub1_Map,
            OBJ_EVENT_GFX_ARTIST,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(154,
            gText_Quest_WarehouseWarfare_Sub2_Name,
            gText_Quest_WarehouseWarfare_Sub2_Desc,
            gText_Quest_WarehouseWarfare_Sub2_Map,
            OBJ_EVENT_GFX_ROOFTOP_SALE_WOMAN,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
    sub_quest(155,
            gText_Quest_WarehouseWarfare_Sub3_Name,
            gText_Quest_WarehouseWarfare_Sub3_Desc,
            gText_Quest_WarehouseWarfare_Sub3_Map,
            OBJ_EVENT_GFX_MAN_5,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Defeated")
            ),
};

static const struct SubQuest sRestoreHodouCity_Sub[QUEST_RESTOREHODOUGYM_SUB_COUNT] = {
    sub_quest(156,
            gText_Quest_RestoreHodouCity_Sub1_Name,
            gText_Quest_RestoreHodouCity_Sub1_Desc,
            gText_Quest_RestoreHodouCity_Sub1_Map,
            OBJ_EVENT_GFX_BLACK_BELT,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(157,
            gText_Quest_RestoreHodouCity_Sub1_Name,
            gText_Quest_RestoreHodouCity_Sub1_Desc,
            gText_Quest_RestoreHodouCity_Sub1_Map,
            OBJ_EVENT_GFX_BLACK_BELT,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(158,
            gText_Quest_RestoreHodouCity_Sub2_Name,
            gText_Quest_RestoreHodouCity_Sub2_Desc,
            gText_Quest_RestoreHodouCity_Sub2_Map,
            OBJ_EVENT_GFX_BLACK_BELT,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(159,
            gText_Quest_RestoreHodouCity_Sub3_Name,
            gText_Quest_RestoreHodouCity_Sub3_Desc,
            gText_Quest_RestoreHodouCity_Sub3_Map,
            OBJ_EVENT_GFX_BLACK_BELT,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(160,
            gText_Quest_RestoreHodouCity_Sub4_Name,
            gText_Quest_RestoreHodouCity_Sub4_Desc,
            gText_Quest_RestoreHodouCity_Sub4_Map,
            OBJ_EVENT_GFX_BLACK_BELT,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(161,
            gText_Quest_RestoreHodouCity_Sub5_Name,
            gText_Quest_RestoreHodouCity_Sub5_Desc,
            gText_Quest_RestoreHodouCity_Sub5_Map,
            OBJ_EVENT_GFX_BLACK_BELT,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(162,
            gText_Quest_RestoreHodouCity_Sub6_Name,
            gText_Quest_RestoreHodouCity_Sub6_Desc,
            gText_Quest_RestoreHodouCity_Sub6_Map,
            OBJ_EVENT_GFX_BLACK_BELT,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
    sub_quest(163,
            gText_Quest_RestoreHodouCity_Sub7_Name,
            gText_Quest_RestoreHodouCity_Sub7_Desc,
            gText_Quest_RestoreHodouCity_Sub7_Map,
            OBJ_EVENT_GFX_BLACK_BELT,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Recruited")
            ),
};

static const struct SubQuest
sRestoreEspuleeOutskirts_Sub[QUEST_RESTOREESPULEEGYM_SUB_COUNT] = {
    sub_quest(164,
            COMPOUND_STRING("EspuleetradepersonA"),
            COMPOUND_STRING("You traded a Red Scale for Bluesky Mail at Wajabi Lake."),
            COMPOUND_STRING("???"),
            OBJ_EVENT_GFX_ESPULEETRADEPERSONA,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(165,
            COMPOUND_STRING("EspuleetradepersonB"),
            COMPOUND_STRING("You traded a Bluesky Mail for some Tea in Qiu Village."),
            COMPOUND_STRING("???"),
            OBJ_EVENT_GFX_ESPULEETRADEPERSONB,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(166,
            COMPOUND_STRING("EspuleetradepersonC"),
            COMPOUND_STRING("You traded Tea for an Egg Ticket in Hodou City."),
            COMPOUND_STRING("???"),
            OBJ_EVENT_GFX_ESPULEETRADEPERSONC,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(167,
            COMPOUND_STRING("EspuleetradepersonD"),
            COMPOUND_STRING("You traded an Egg Ticket for an Odd Egg at Chasilla Breeding Center."),
            COMPOUND_STRING("???"),
            OBJ_EVENT_GFX_ESPULEETRADEPERSOND,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(168,
            COMPOUND_STRING("EspuleetradepersonE"),
            COMPOUND_STRING("You traded an Odd Egg for a Bottle Cap in Cureno Port."),
            COMPOUND_STRING("???"),
            OBJ_EVENT_GFX_ESPULEETRADEPERSONE,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(169,
            COMPOUND_STRING("EspuleetradepersonF"),
            COMPOUND_STRING("EspuleetradepersonF helped evolved Stantler in exchange for a Bottle Cap in Halerba City."),
            COMPOUND_STRING("???"),
            OBJ_EVENT_GFX_ESPULEETRADEPERSONF,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
};

static const struct SubQuest
sRestoreZenzuIsland_Sub[QUEST_RESTOREZENZUGYM_SUB_COUNT] = {
    sub_quest(170,
            COMPOUND_STRING("Fundraiser"),
            COMPOUND_STRING("Montyopp agreed to help with Doyle's movie efforts."),
            COMPOUND_STRING("Caphe City"),
            OBJ_EVENT_GFX_QUEST_RESTOREZENZUISLAND_1,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(171,
            COMPOUND_STRING("Visual Effects"),
            COMPOUND_STRING("Drughelmettester agreed to help with Doyle's movie efforts."),
            COMPOUND_STRING("Irisina Town"),
            OBJ_EVENT_GFX_QUEST_RESTOREZENZUISLAND_2,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(172,
            COMPOUND_STRING("Actors"),
            COMPOUND_STRING("ImprovtroupeA agreed to help with Doyle's movie efforts."),
            COMPOUND_STRING("Petarosa Borough"),
            OBJ_EVENT_GFX_QUEST_RESTOREZENZUISLAND_3,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(173,
            COMPOUND_STRING("Lighting"),
            COMPOUND_STRING("Arcademini agreed to help with Doyle's movie efforts."),
            COMPOUND_STRING("Popidora Pier"),
            OBJ_EVENT_GFX_QUEST_RESTOREZENZUISLAND_4,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(174,
            COMPOUND_STRING("Producer"),
            COMPOUND_STRING("Stresscuporganizer agreed to help with Doyle's movie efforts."),
            COMPOUND_STRING("Cresalta Vista"),
            OBJ_EVENT_GFX_QUEST_RESTOREZENZUISLAND_5,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
};
static const struct SubQuest
    sRecruitLocalArtists_Sub[QUEST_RECRUITLOCALARTISTS_SUB_COUNT] = {
    sub_quest(175,
            gText_Quest_Recruitlocalartists_Sub1_Name,
            gText_Quest_Recruitlocalartists_Sub1_Desc,
            gText_Quest_Recruitlocalartists_Sub1_Map,
            SPECIES_SMEARGLE,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
	),
    sub_quest(176,
            gText_Quest_Recruitlocalartists_Sub2_Name,
            gText_Quest_Recruitlocalartists_Sub2_Desc,
            gText_Quest_Recruitlocalartists_Sub2_Map,
            SPECIES_SMEARGLE,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
	),
    sub_quest(177,
            gText_Quest_Recruitlocalartists_Sub3_Name,
            gText_Quest_Recruitlocalartists_Sub3_Desc,
            gText_Quest_Recruitlocalartists_Sub3_Map,
            SPECIES_SMEARGLE,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Caught")
            ),
};

static const struct SubQuest sDiggingUpAdaorasDirt_Sub[QUEST_DIGGINGUPADAORASDIRT_SUB_COUNT] =
{
    sub_quest(178, COMPOUND_STRING("Influence"), COMPOUND_STRING("A member of The Tide told us that they were inspired to join The Tide because of Adaora's public work."), gText_Route2, OBJ_EVENT_GFX_DIGGINGTIDEMEMBERA, QUEST_SPRITE_TYPE_OBJECT, COMPOUND_STRING("")),
    sub_quest(179, COMPOUND_STRING("Leadership"), COMPOUND_STRING("Adaora and Vigrim work in intandem to decide how The Tide will act."), gText_Route12, OBJ_EVENT_GFX_DIGGINGTIDEMEMBERB, QUEST_SPRITE_TYPE_OBJECT, COMPOUND_STRING("")),
    sub_quest(180, COMPOUND_STRING("Growing Up"), COMPOUND_STRING("Adaora's mom explained that Adaora always had a passion for battles but they could never afford it. Adaora's mom asked us to keep their identity a secret."), gText_QiuVillage, OBJ_EVENT_GFX_ADAORAPARENT, QUEST_SPRITE_TYPE_OBJECT, COMPOUND_STRING("")),
    sub_quest(181, COMPOUND_STRING("Hodou Gym"), COMPOUND_STRING("Kei-Ying told us about his connection to Adaora."), gText_HodouCity, OBJ_EVENT_GFX_UNKNOWN, QUEST_SPRITE_TYPE_OBJECT, COMPOUND_STRING("")),
};

static const struct SubQuest sFreeTheInnocent_Sub[QUEST_FREETHEINNOCENT_SUB_COUNT] =
{
    sub_quest(182, COMPOUND_STRING("FreetheinnocenthikerC"), COMPOUND_STRING("FreetheinnocenthikerC recalled that FindtheguiltyvictimB was drinking boba the morning of the incident."), gText_Route9, OBJ_EVENT_GFX_FREETHEINNOCENTHIKERC, QUEST_SPRITE_TYPE_OBJECT, COMPOUND_STRING("")),
    sub_quest(183, COMPOUND_STRING("FreetheinnocenthikerD"), COMPOUND_STRING("FreetheinnocenthikerD explained that during the hike, people stopped in Tora Town for a break."), gText_Robinwilltunnel, OBJ_EVENT_GFX_FREETHEINNOCENTHIKERD, QUEST_SPRITE_TYPE_OBJECT, COMPOUND_STRING("")),
    sub_quest(184, COMPOUND_STRING("FreetheinnocenthikerF"), COMPOUND_STRING("FreetheinnocenthikerF doesn't remember much beyond starting at Torgeot Climb."), gText_Route10, OBJ_EVENT_GFX_FREETHEINNOCENTHIKERD, QUEST_SPRITE_TYPE_OBJECT, COMPOUND_STRING("")),
    sub_quest(185, COMPOUND_STRING("FreetheinnocenthikerG"), COMPOUND_STRING("FreetheinnocenthikerG says the hike ended at the top of Anbeh Bend."), gText_Route7, OBJ_EVENT_GFX_FREETHEINNOCENTHIKERD, QUEST_SPRITE_TYPE_OBJECT, COMPOUND_STRING("")),
    sub_quest(186, COMPOUND_STRING("FindtheguiltyplantH"), COMPOUND_STRING("FindtheguiltyplantH remembers that FindtheguiltyvictimB had a boba that day and was really amped the day of the incident."), gText_PiocaBridge, OBJ_EVENT_GFX_FINDTHEGUILTYPLANTH, QUEST_SPRITE_TYPE_OBJECT, COMPOUND_STRING("")),
    sub_quest(187, COMPOUND_STRING("Boba in Trash"), COMPOUND_STRING("FindtheguiltyvictimB's cup of boba was in the trash. It's from the shop in Cresalta Vista!"), COMPOUND_STRING("???"), ITEM_QUEST_FREETHEINNOCENT_BOBA, QUEST_SPRITE_TYPE_ITEM, COMPOUND_STRING("")),
    sub_quest(188, COMPOUND_STRING("Cresalta Boba"), COMPOUND_STRING("Freetheinnocentbobacashier remembers FindtheguiltyvictimB eating a Spiked Concha that day."), COMPOUND_STRING("???"), ITEM_QUEST_FREETHEINNOCENT_ALIBI, QUEST_SPRITE_TYPE_ITEM, COMPOUND_STRING("")),
};

static const struct SubQuest sShutdownMedicineMan_Sub[QUEST_SHUTDOWNMEDICINEMAN_SUB_COUNT] = {
    sub_quest(189,
            COMPOUND_STRING("Chill Out Cone"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Wishaast Lake"),
            ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_A,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
    sub_quest(190,
            COMPOUND_STRING("Chronic Crepe"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Sharprise Stadium"),
            ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_B,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
    sub_quest(191,
            COMPOUND_STRING("Simple Sable"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Oroland"),
            ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_C,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
    sub_quest(192,
            COMPOUND_STRING("Puff Pass Pastry"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Mermereza City"),
            ITEM_QUEST_SHUTDOWNMEDICINEMAN_ENHANCED_D,
            QUEST_SPRITE_TYPE_ITEM,
            COMPOUND_STRING("Found")
            ),
};

static const struct SubQuest sFranchiseDrag_Sub[QUEST_FRANCHISEDRAG_SUB_COUNT] = {
    sub_quest(193,
            COMPOUND_STRING("Gear Grind Gang"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Gear Grind Gang HQ"),
            OBJ_EVENT_GFX_FRANCHISEDRAGMANA,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(194,
            COMPOUND_STRING("Irisina Gym Trainer"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Irisina Town Gym"),
            OBJ_EVENT_GFX_FRANCHISEDRAGMANB,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(195,
            COMPOUND_STRING("Halerba Researchers"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Halerba Research"),
            OBJ_EVENT_GFX_FRANCHISEDRAGMANC,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(196,
            COMPOUND_STRING("Espulee Artist"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Espulee Outskirts"),
            OBJ_EVENT_GFX_FRANCHISEDRAGMAND,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
};

static const struct SubQuest sEcosystemImpactStudy_Sub[QUEST_ECOSYSTEMIMPACTSTUDY_SUB_COUNT] = {
    sub_quest(197,
            COMPOUND_STRING("Clogged Lake"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Wishaast Lake"),
            OBJ_EVENT_GFX_TRASH,
            QUEST_SPRITE_TYPE_OBJECT,
            COMPOUND_STRING("Found")
            ),
    sub_quest(198,
            COMPOUND_STRING("Displaced Bugs"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Route 98"),
            SPECIES_QUEST_ECOSYSTEMIMPACTSTUDYB1,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Found")
            ),
    sub_quest(199,
            COMPOUND_STRING("Displaced Birds"),
            COMPOUND_STRING(""),
            COMPOUND_STRING("Hodou City"),
            SPECIES_QUEST_ECOSYSTEMIMPACTSTUDYC1,
            QUEST_SPRITE_TYPE_PKMN,
            COMPOUND_STRING("Found")
            ),
};

////////////////////////END SUBQUEST CUSTOMIZATION/////////////////////////////
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
////////////////////////BEGIN QUEST CUSTOMIZATION//////////////////////////////

#define side_quest_map(map) .mapGroup = MAP_GROUP(map), .mapNum = MAP_NUM(map)

const struct SideQuest sSideQuests[QUEST_COUNT] =
{
    [QUEST_PLAYERSADVENTURE] =
    {
        .name = COMPOUND_STRING("{PLAYER}'s Adventure"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("!!"),
        .descFunc = GetQuestDesc_PlayersAdventure,
        .map = COMPOUND_STRING("Resido"),
        .sprite = OBJ_EVENT_GFX_BRENDAN_NORMAL,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_MANHUNT] =
    {
        .name = COMPOUND_STRING("Manhunt"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Destablize and weaken The Tide by finding and arresting their leader, Vigrim!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You've arrested Vigrim, leader of The Tide."),
        .descFunc = GetQuestDesc_Manhunt,
        .map = COMPOUND_STRING("Resido Region"),
        .sprite = OBJ_EVENT_GFX_VIGRIM,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .skipQuestWhenCounting = TRUE,
    },
    [QUEST_HOWDISAPPOINTING] =
    {
        .name = COMPOUND_STRING("How Disappointing"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Cut off The Tide's recruitment and training centers - raid the {STR_VAR_1} Gym!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("The Tide's recruitiment and training was shut down, and Adaora was arrested during the raid."),
        .descFunc = GetQuestDesc_HowDisappointing,
        .map = COMPOUND_STRING("Hodou City"),
        .sprite = OBJ_EVENT_GFX_ADAORA,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .skipQuestWhenCounting = TRUE,
    },
    [QUEST_LETSBURNTHISMOTHERDOWN] =
    {
        .name = COMPOUND_STRING("Let's Burn This Mother Down"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Eliminate The Tide's new base of operations, {STR_VAR_1}. Maybe Baiya can be reasoned with..."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Baiya was arrested and The Tide has lost their new headquarters."),
        .descFunc = GetQuestDesc_Letsburnthismotherdown,
        .map = COMPOUND_STRING("Arantraz"),
        .sprite = OBJ_EVENT_GFX_WALLY,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .skipQuestWhenCounting = TRUE,
    },
    [QUEST_RESTOREESPULEEGYM] =
    {
        .name = COMPOUND_STRING("Restore Espulee Outskirts Gym"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Take the {STR_VAR_1} from Imelda and return to her with a {STR_VAR_3}."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("{PLAYER} gave Imelda their {STR_VAR_3}, and the {STR_VAR_2} Swap Meet is in business!"),
        .descFunc = GetQuestDesc_RestoreEspuleeOutskirts,
        .map = COMPOUND_STRING("Espulee Outskirts"),
        .sprite = OBJ_EVENT_GFX_IMELDA,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sRestoreEspuleeOutskirts_Sub,
        .numSubquests = QUEST_RESTOREESPULEEGYM_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_RESTOREESPULEEGYM_NOT_STARTED]=
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 19,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_STARTED_QUEST]=
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 19,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_A]=
            {
                .name = COMPOUND_STRING("Before Trade A"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_A),
                .warpId = WARP_ID_NONE,
                .x = 52,
                .y = 3,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_A]=
            {
                .name = COMPOUND_STRING("After Trade A"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_A),
                .warpId = WARP_ID_NONE,
                .x = 52,
                .y = 3,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_B]=
            {
                .name = COMPOUND_STRING("Before Trade B"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_B),
                .warpId = WARP_ID_NONE,
                .x = 0,
                .y = 1,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_B]=
            {
                .name = COMPOUND_STRING("After Trade B"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_B),
                .warpId = WARP_ID_NONE,
                .x = 0,
                .y = 1,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_C]=
            {
                .name = COMPOUND_STRING("Before Trade C"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_C),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 6,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_C]=
            {
                .name = COMPOUND_STRING("After Trade C"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_C),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 6,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_D]=
            {
                .name = COMPOUND_STRING("Before Trade D"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_D),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 7,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_D]=
            {
                .name = COMPOUND_STRING("After Trade D"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_D),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 7,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_E]=
            {
                .name = COMPOUND_STRING("Before Trade E"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_E),
                .warpId = WARP_ID_NONE,
                .x = 23,
                .y = 22,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_E]=
            {
                .name = COMPOUND_STRING("After Trade E"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_E),
                .warpId = WARP_ID_NONE,
                .x = 23,
                .y = 22,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_BEFORE_TRADE_F]=
            {
                .name = COMPOUND_STRING("Before Trade F"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_F),
                .warpId = WARP_ID_NONE,
                .x = 43,
                .y = 15,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_AFTER_TRADE_F]=
            {
                .name = COMPOUND_STRING("After Trade F"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_F),
                .warpId = WARP_ID_NONE,
                .x = 43,
                .y = 15,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_BEFORE_REWARD]=
            {
                .name = COMPOUND_STRING("Before Reward"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 19,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_BEFORE_BATTLE]=
            {
                .name = COMPOUND_STRING("Before Battle"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 19,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_AFTER_BATTLE]=
            {
                .name = COMPOUND_STRING("After Battle"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 19,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_REWARD]=
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 19,
            },
            [STATE_QUEST_RESTOREESPULEEGYM_COMPLETE]=
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_RestoreEsupleeOutskirtsGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 19,
            },
        },
    },
    [QUEST_RESTOREZENZUGYM] =
    {
        .name = COMPOUND_STRING("Restore Zenzu Island Gym"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Doyle needs to be convinced that Resido is worth fighting for!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Doyle is going to set up his studio in Resido!"),
        .map = COMPOUND_STRING("Zenzu Island"),
        .sprite = OBJ_EVENT_GFX_DOYLE,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sRestoreZenzuIsland_Sub,
        .numSubquests = QUEST_RESTOREZENZUGYM_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_RESTOREZENZUISLANDGYM_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 5,
                .y = 14,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREESPULEEGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 5,
                .y = 14,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_RPS] =
            {
                .name = COMPOUND_STRING("Before Rps"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_1),
                .warpId = WARP_ID_NONE,
                .x = 10,
                .y = 19,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_RPS] =
            {
                .name = COMPOUND_STRING("Complete Rps"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_1),
                .warpId = WARP_ID_NONE,
                .x = 10,
                .y = 19,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_RPS] =
            {
                .name = COMPOUND_STRING("Recruit From Rps"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_1),
                .warpId = WARP_ID_NONE,
                .x = 10,
                .y = 19,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_DRUGHELMET] =
            {
                .name = COMPOUND_STRING("Before Drughelmet"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_2),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 21,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_DRUGHELMET] =
            {
                .name = COMPOUND_STRING("Complete Drughelmet"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_2),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 21,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_DRUGHELMET] =
            {
                .name = COMPOUND_STRING("Recruit From Drughelmet"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_2),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 21,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_IMPROV_BATTLING] =
            {
                .name = COMPOUND_STRING("Before Improv Battling"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_3_OUTSIDE),
                .warpId = WARP_ID_PETAROSA_TO_THEATER,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_IMPROV_BATTLING] =
            {
                .name = COMPOUND_STRING("Complete Improv Battling"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_3),
                .warpId = WARP_ID_THEATER_TO_PETAROSA_BOROUGH_LEFT,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_IMPROV_BATTLING] =
            {
                .name = COMPOUND_STRING("Recruit From Improv Battling"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_3),
                .warpId = WARP_ID_THEATER_TO_PETAROSA_BOROUGH_LEFT,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_MINIARCADE] =
            {
                .name = COMPOUND_STRING("Before Miniarcade"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_4),
                .warpId = WARP_ID_ARCADE_TO_POPIDORA_LEFT,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_MINIARCADE] =
            {
                .name = COMPOUND_STRING("Complete Miniarcade"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_4),
                .warpId = WARP_ID_ARCADE_TO_POPIDORA_LEFT,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_MINIARCADE] =
            {
                .name = COMPOUND_STRING("Recruit From Miniarcade"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_4),
                .warpId = WARP_ID_ARCADE_TO_POPIDORA_LEFT,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_BEFORE_STRESSCUP] =
            {
                .name = COMPOUND_STRING("Before Stresscup"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_5),
                .warpId = WARP_ID_NONE,
                .x = 35,
                .y = 35,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE_STRESSCUP] =
            {
                .name = COMPOUND_STRING("Complete Stresscup"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_5),
                .warpId = WARP_ID_NONE,
                .x = 35,
                .y = 35,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_RECRUIT_FROM_STRESSCUP] =
            {
                .name = COMPOUND_STRING("Recruit From Stresscup"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUISLAND_5),
                .warpId = WARP_ID_NONE,
                .x = 35,
                .y = 35,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 5,
                .y = 14,
            },
            [STATE_QUEST_RESTOREZENZUISLANDGYM_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_RestoreZenzuIslandGym,
                side_quest_map(MAP_QUEST_RESTOREZENZUGYM_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 5,
                .y = 14,
            },
        },
    },
    [QUEST_RESTOREHODOUGYM] =
    {
        .name = gText_Quest_RestoreHodouCity_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_RestoreHodouCity_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_RestoreHodouCity_DoneDesc,
        .map = gText_Quest_RestoreHodouCity_Map,
        .sprite = OBJ_EVENT_GFX_BLACK_BELT,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sRestoreHodouCity_Sub,
        .numSubquests = QUEST_RESTOREHODOUGYM_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_RESTOREHODOUGYM_NOT_STARTED]=
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_OUTSIDE),
                .warpId = WARP_ID_NONE,
                .x = 16,
                .y = 7,
            },
            [STATE_QUEST_RESTOREHODOUGYM_STARTED_QUEST]=
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_OUTSIDE),
                .warpId = WARP_ID_HODOU_CITY_TO_GYM,
            },
            [STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLE]=
            {
                .name = COMPOUND_STRING("After Battle"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_ORIGIN),
                .warpId = WARP_ID_HODOU_GYM_TO_HODOU_CITY_LEFT,
            },
            [STATE_QUEST_RESTOREHODOUGYM_BEFORE_FINDING_JOHNNY]=
            {
                .name = COMPOUND_STRING("Before Finding Johnny"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_1),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 18,
            },
            [STATE_QUEST_RESTOREHODOUGYM_AFTER_FINDING_JOHNNY]=
            {
                .name = COMPOUND_STRING("After Finding Johnny"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_1),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 18,
            },
            [STATE_QUEST_RESTOREHODOUGYM_ASKED_TO_FIND_BLACKBELTS]=
            {
                .name = COMPOUND_STRING("Asked To Find Blackbelts"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_OUTSIDE),
                .warpId = WARP_ID_HODOU_CITY_TO_GYM,
            },
            [STATE_QUEST_RESTOREHODOUGYM_BEFORE_ASKED_TO_FIND_BLACKBELTS]=
            {
                .name = COMPOUND_STRING("Asked To Find Blackbelts"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_ORIGIN),
                .warpId = WARP_ID_HODOU_GYM_TO_HODOU_CITY_LEFT,
            },
            [STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_ADAM]=
            {
                .name = COMPOUND_STRING("Before Battled Adam"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_2),
                .warpId = WARP_ID_NONE,
                .x = 1,
                .y = 14,
            },
            [STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_ADAM]=
            {
                .name = COMPOUND_STRING("After Battled Adam"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_2),
                .warpId = WARP_ID_NONE,
                .x = 1,
                .y = 14,
            },
            [STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_ANDREAS]=
            {
                .name = COMPOUND_STRING("Before Battled Andreas"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_3),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 14,
            },
            [STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_ANDREAS]=
            {
                .name = COMPOUND_STRING("After Battled Andreas"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_3),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 14,
            },
            [STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_JUSTIN]=
            {
                .name = COMPOUND_STRING("Before Battled Justin"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_4),
                .warpId = WARP_ID_NONE,
                .x = 20,
                .y = 3,
            },
            [STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_JUSTIN]=
            {
                .name = COMPOUND_STRING("After Battled Justin"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_4),
                .warpId = WARP_ID_NONE,
                .x = 20,
                .y = 3,
            },
            [STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_JEFFREY]=
            {
                .name = COMPOUND_STRING("Before Battled Jeffrey"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_5),
                .warpId = WARP_ID_NONE,
                .x = 3,
                .y = 17,
            },
            [STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_JEFFREY]=
            {
                .name = COMPOUND_STRING("After Battled Jeffrey"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_5),
                .warpId = WARP_ID_NONE,
                .x = 3,
                .y = 17,
            },
            [STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_DAJUAN]=
            {
                .name = COMPOUND_STRING("Before Battled Dajuan"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_6),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 10,
            },
            [STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_DAJUAN]=
            {
                .name = COMPOUND_STRING("After Battled Dajuan"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_6),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 10,
            },
            [STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_JUAN]=
            {
                .name = COMPOUND_STRING("Before Battled Juan"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_7),
                .warpId = WARP_ID_NONE,
                .x = 23,
                .y = 11,
            },
            [STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_JUAN]=
            {
                .name = COMPOUND_STRING("After Battled Juan"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_7),
                .warpId = WARP_ID_NONE,
                .x = 23,
                .y = 11,
            },
            [STATE_QUEST_RESTOREHODOUGYM_BEFORE_BATTLED_JASON]=
            {
                .name = COMPOUND_STRING("Before Battled Jason"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_8),
                .warpId = WARP_ID_NONE,
                .x = 14,
                .y = 26,
            },
            [STATE_QUEST_RESTOREHODOUGYM_AFTER_BATTLED_JASON]=
            {
                .name = COMPOUND_STRING("After Battled Jason"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_8),
                .warpId = WARP_ID_NONE,
                .x = 14,
                .y = 26,
            },
            [STATE_QUEST_RESTOREHODOUGYM_REWARD]=
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_ORIGIN),
                .warpId = WARP_ID_HODOU_GYM_TO_HODOU_CITY_LEFT,
            },
            [STATE_QUEST_RESTOREHODOUGYM_COMPLETE]=
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_RestoreHodouCityGym,
                side_quest_map(MAP_QUEST_RESTOREHODOUGYM_ORIGIN),
                .warpId = WARP_ID_HODOU_GYM_TO_HODOU_CITY_LEFT,
            },
        },
    },
    [QUEST_RESTORETIRABUDINGYM] =
    {
        .name = gText_Quest_RestoreTirabudinPlace_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_RestoreTirabudinPlace_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_RestoreTirabudinPlace_DoneDesc,
        .map = gText_Quest_RestoreTirabudinPlace_Map,
        .sprite = OBJ_EVENT_GFX_MAN_3,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_RESTORETIRABUDINGYM_NOT_STARTED]=
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_RestoreTirabudinGym,
                side_quest_map(MAP_TIRABUDIN_PLACE),
                .warpId = 1,
            },
            [STATE_QUEST_RESTORETIRABUDINGYM_COMPLETED]=
            {
                .name = COMPOUND_STRING("Completed"),
                .setupFunc = DebugQuest_RestoreTirabudinGym,
                side_quest_map(MAP_TIRABUDIN_PLACE_GYM),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 5,
            },
        },
    },
    [QUEST_IMPROVBATTLING] =
    {
        .name = COMPOUND_STRING("Improv Battling"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Win three battles in a row in the {STR_VAR_1} Improv show without using your own Pokémon!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You joined and conquered the {STR_VAR_1} Improv show!"),
        .descFunc = GetQuestDesc_Improvbattling,
        .map = COMPOUND_STRING("Petarosa Borough Improv"),
        .sprite = OBJ_EVENT_GFX_QUEST_IMPROVBATTLING_A,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_IMPROVBATTLING_NOT_STARTED]=
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_STARTED_QUEST]=
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_DEFEATED_A]=
            {
                .name = COMPOUND_STRING("Defeated A"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_DEFEATED_B]=
            {
                .name = COMPOUND_STRING("Defeated B"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_COMPLETED]=
            {
                .name = COMPOUND_STRING("Completed"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_BEFORE_ZENZU_RECRUIT]=
            {
                .name = COMPOUND_STRING("Before Zenzu Recruit"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_AFTER_ZENZU_RECRUIT]=
            {
                .name = COMPOUND_STRING("After Zenzu Recruit"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_NOT_STARTED]=
            {
                .name = COMPOUND_STRING("Post Quest Battles Not Started"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_STARTED]=
            {
                .name = COMPOUND_STRING("Post Quest Battles Started"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_DEFEATED_X]=
            {
                .name = COMPOUND_STRING("Post Quest Battles Defeated X"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_DEFEATED_Y]=
            {
                .name = COMPOUND_STRING("Post Quest Battles Defeated Y"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
            [STATE_QUEST_IMPROVBATTLING_POST_QUEST_BATTLES_COMPLETED]=
            {
                .name = COMPOUND_STRING("Post Quest Battles Completed"),
                .setupFunc = DebugQuest_ImprovBattling,
                side_quest_map(MAP_PETAROSA_BOROUGH_IMPROV),
                .warpId = 1,
            },
        },
    },
    [QUEST_BATTLEARCADEMINIQUEST] =
    {
        .name = gText_Quest_Battlearcademiniquest_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_Battlearcademiniquest_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_Battlearcademiniquest_DoneDesc,
        .map = gText_Quest_Battlearcademiniquest_Map,
        .sprite = OBJ_EVENT_GFX_MYSTERY_GIFT_MAN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_COMPULSIVEHEALINGPEERSUPPORTGROUP] =
    {
        .name = COMPOUND_STRING("Compulsive Healing Peer Support Group"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("See if you can power up by battling NoPoMod without using Potions."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You were able to beat NoPoMod, and now he’s questioning the entire practice…"),
        .map = COMPOUND_STRING("Leaverra Forest"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_COMPULSIVEHEALINGPEERSUPPORTGROUP_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_CompulsiveHealingPeerSupport,
                side_quest_map(MAP_LEAVERRA_FOREST),
                .warpId = WARP_ID_NONE,
                .x = 22,
                .y = 43,
            },
            [STATE_QUEST_COMPULSIVEHEALINGPEERSUPPORTGROUP_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_CompulsiveHealingPeerSupport,
                side_quest_map(MAP_LEAVERRA_FOREST),
                .warpId = WARP_ID_NONE,
                .x = 22,
                .y = 43,
            },
            [STATE_QUEST_COMPULSIVEHEALINGPEERSUPPORTGROUP_COMPLETE_QUEST] =
            {
                .name = COMPOUND_STRING("Completed Quest"),
                .setupFunc = DebugQuest_CompulsiveHealingPeerSupport,
                side_quest_map(MAP_LEAVERRA_FOREST),
                .warpId = WARP_ID_NONE,
                .x = 22,
                .y = 43,
            },
        }
    },
    [QUEST_CHALLENGEOFTHE7SISTERS] =
    {
        .name = gText_Quest_ChallengeOfThe7Sisters_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_ChallengeOfThe7Sisters_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_ChallengeOfThe7Sisters_DoneDesc,
        .map = gText_Quest_ChallengeOfThe7Sisters_Map,
        .sprite = OBJ_EVENT_GFX_HEX_MANIAC,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sChallengeOfThe7Sisters_Sub,
        .numSubquests = QUEST_CHALLENGEOFTHE7SISTERS_SUB_COUNT
    },
    [QUEST_STRESSCUP] =
    {
        .name = COMPOUND_STRING("Stress Cup"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Help Stresscuporganizer relive the glory days and give them some battles to remember!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Stresscuporganizer has finally calmed down, but still wants some excitement in his life..."),
        .map = COMPOUND_STRING("Cresalta Vista"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_STRESSCUP_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_StressCup,
                side_quest_map(MAP_CRESALTA_VISTA),
                .warpId = WARP_ID_NONE,
                .x = 36,
                .y = 35,
            },
            [STATE_QUEST_STRESSCUP_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_StressCup,
                side_quest_map(MAP_CRESALTA_VISTA),
                .warpId = WARP_ID_NONE,
                .x = 36,
                .y = 35,
            },
            [STATE_QUEST_STRESSCUP_COMPLETE_QUEST] =
            {
                .name = COMPOUND_STRING("Completed Quest"),
                .setupFunc = DebugQuest_StressCup,
                side_quest_map(MAP_CRESALTA_VISTA),
                .warpId = WARP_ID_NONE,
                .x = 36,
                .y = 35,
            },
        }
    },
    [QUEST_DRUGHELMETTEST] =
    {
        .name = COMPOUND_STRING("Drug Helmet Test"),
        .desc[FLAG_GET_ACTIVE] = gText_Quest_DrugHelmetTest_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_DrugHelmetTest_DoneDesc,
        .map = gText_IrisinaTown,
        .sprite = OBJ_EVENT_GFX_YOUNGSTER,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_DRUGHELMETTEST_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_DrugHelmetTest,
                side_quest_map(MAP_IRISINA_TOWN),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_DRUGHELMETTEST_LOST_BATTLE] =
            {
                .name = COMPOUND_STRING("Lost Battle"),
                .setupFunc = DebugQuest_DrugHelmetTest,
                side_quest_map(MAP_IRISINA_TOWN),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_DRUGHELMETTEST_DEFEATED_ALL_THREE] =
            {
                .name = COMPOUND_STRING("Defeated All Three"),
                .setupFunc = DebugQuest_DrugHelmetTest,
                side_quest_map(MAP_IRISINA_TOWN),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_DRUGHELMETTEST_COMPLETED_QUEST] =
            {
                .name = COMPOUND_STRING("Completed Quest"),
                .setupFunc = DebugQuest_DrugHelmetTest,
                side_quest_map(MAP_IRISINA_TOWN),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
        }
    },
    [QUEST_RPS] =
    {
        .name = COMPOUND_STRING("RPS"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Beat Monty in a friendly wager over Mach-Focus-Hand."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Monty admitted to cheating, but you beat him anyways. He still wants to go double or nothing - how much money does Monty have?"),
        .map = gText_CapheCity,
        .sprite = SPECIES_HITMONCHAN,
        .spritetype = QUEST_SPRITE_TYPE_PKMN,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_RPS_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STARTED] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_COMPLETE] =
            {
                .name = COMPOUND_STRING("Quest Complete"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STREAK_0] =
            {
                .name = COMPOUND_STRING("Streak 0"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STREAK_1] =
            {
                .name = COMPOUND_STRING("Streak 1"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STREAK_2] =
            {
                .name = COMPOUND_STRING("Streak 2"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STREAK_3] =
            {
                .name = COMPOUND_STRING("Streak 3"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STREAK_4] =
            {
                .name = COMPOUND_STRING("Streak 4"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STREAK_5] =
            {
                .name = COMPOUND_STRING("Streak 5"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STREAK_6] =
            {
                .name = COMPOUND_STRING("Streak 6"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STREAK_7] =
            {
                .name = COMPOUND_STRING("Streak 7"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_STREAK_8] =
            {
                .name = COMPOUND_STRING("Streak 8"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_REWARD] =
            {
                .name = COMPOUND_STRING("Ready For Dice"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
            [STATE_QUEST_RPS_DICE_GIVEN] =
            {
                .name = COMPOUND_STRING("Dice Given"),
                .setupFunc = DebugQuest_RPS,
                side_quest_map(MAP_CAPHE_CITY),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 19,
            },
        }
    },
    [QUEST_RABIESOUTBREAK] =
    {
        .name = COMPOUND_STRING("Rabies Outbreak"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Feral {STR_VAR_1} are attacking pets and people in {STR_VAR_1}. Subdue 10 of them to help reduce the outbreak. There are {STR_VAR_3} remaining."),
        .descFunc = GetQuestDesc_RabiesOutbreak,
        .desc[FLAG_GET_REWARD] = COMPOUND_STRING("Find the RSPCP staff member!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("There's no rabies outbreak, but the Purrloin found in Glavez Heights are more likely to have Pokérus."),
        .map = COMPOUND_STRING("Glavez Heights"),
        .sprite = QUEST_RABIES_OUTBREAK_SPECIES,
        .spritetype = QUEST_SPRITE_TYPE_PKMN,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_RABIES_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not_Started"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_DEFEATED_1] =
            {
                .name = COMPOUND_STRING("Defeated 1"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_DEFEATED_2] =
            {
                .name = COMPOUND_STRING("Defeated 2"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_DEFEATED_3] =
            {
                .name = COMPOUND_STRING("Defeated 3"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_DEFEATED_4] =
            {
                .name = COMPOUND_STRING("Defeated 4"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_DEFEATED_5] =
            {
                .name = COMPOUND_STRING("Defeated 5"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_DEFEATED_6] =
            {
                .name = COMPOUND_STRING("Defeated 6"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_DEFEATED_7] =
            {
                .name = COMPOUND_STRING("Defeated 7"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_DEFEATED_8] =
            {
                .name = COMPOUND_STRING("Defeated 8"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_DEFEATED_9] =
            {
                .name = COMPOUND_STRING("Defeated 9"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_REWARD] =
            {
                .name = COMPOUND_STRING("Defeated 10"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
            [STATE_QUEST_RABIES_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_RabiesOutbreak,
                side_quest_map(MAP_GLAVEZ_HEIGHTS),
                .warpId = 0,
            },
        }
    },
    [QUEST_VSDEOXYS] =
    {
        .name = gText_Quest_VSDeoxys_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_VSDeoxys_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_VSDeoxys_DoneDesc,
        .map = gText_Quest_VSDeoxys_Map,
        .sprite = SPECIES_DEOXYS_SPEED,
        .spritetype = QUEST_SPRITE_TYPE_PKMN,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_VSDEOXYS_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_VSDeoxys,
                side_quest_map(MAP_ROUTE9),
                .warpId = WARP_ID_NONE,
                .x = 57,
                .y = 22,
            },
            [STATE_QUEST_VSDEOXYS_RECIVED_ROCK_SMASH_TM] =
            {
                .name = COMPOUND_STRING("Recived Rock Smash TM"),
                .setupFunc = DebugQuest_VSDeoxys,
                side_quest_map(MAP_ROUTE9),
                .warpId = WARP_ID_NONE,
                .x = 29,
                .y = 44,
            },
            [STATE_QUEST_VSDEOXYS_AFTER_MINIOR_BATTLE] =
            {
                .name = COMPOUND_STRING("After Minior Battle"),
                .setupFunc = DebugQuest_VSDeoxys,
                side_quest_map(MAP_HALERBA_CITY),
                .warpId = WARP_ID_NONE,
                .x = 29,
                .y = 44,
            },
            [STATE_QUEST_VSDEOXYS_HAS_ENTERED_RESEARCH] =
            {
                .name = COMPOUND_STRING("Has Entered Research"),
                .setupFunc = DebugQuest_VSDeoxys,
                side_quest_map(MAP_GLDNTEPARK_HELEBRA_RESEARCH),
                .warpId = 0,
            },
            [STATE_QUEST_VSDEOXYS_COMPLETE_QUEST] =
            {
                .name = COMPOUND_STRING("Complete Quest"),
                .setupFunc = DebugQuest_VSDeoxys,
                side_quest_map(MAP_GLDNTEPARK_HELEBRA_RESEARCH),
                .warpId = 0,
            },
        },
    },
    [QUEST_FRESHWATEREVOLUTION] =
    {
        .name = COMPOUND_STRING("Freshwater Evolution"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Bring an octopus-like Pokémon to the secret spring in {STR_VAR_1}. Will it transform into a shiny?"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("{STR_VAR_2} changes color when exposed to freshwater, but they don’t turn shiny."),
        .descFunc = GetQuestDesc_FreshwaterEvolution,
        .map = gText_HalerbaWilds,
        .sprite = QUEST_FRESHWATER_EVOLUTION_SPECIES,
        .spritetype = QUEST_SPRITE_TYPE_PKMN,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_FRESHWATER_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not_Started"),
                .setupFunc = DebugQuest_FreshwaterEvolution,
                side_quest_map(MAP_HALERBA_WILDS_SPRING),
                .warpId = 0,
            },
            [STATE_QUEST_FRESHWATER_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_FreshwaterEvolution,
                side_quest_map(MAP_HALERBA_WILDS_SPRING),
                .warpId = 0,
            },
            [STATE_QUEST_FRESHWATER_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_FreshwaterEvolution,
                side_quest_map(MAP_HALERBA_WILDS_SPRING),
                .warpId = 0,
            },
            [STATE_QUEST_FRESHWATER_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_FreshwaterEvolution,
                side_quest_map(MAP_HALERBA_WILDS_SPRING),
                .warpId = 0,
            },
        },
    },
    [QUEST_SMOOTHIECRAFTING] =
    {
        .name = COMPOUND_STRING("Smoothie Crafting"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Bring {STR_VAR_2} to {STR_VAR_1}'s Marble Slab to make a drink to help train Pokémon!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("The {STR_VAR_3} wasn’t all it was hyped up to be, but the Mochi Shop nearby sounds promising."),
        .descFunc = GetQuestDesc_SmoothieCrafting,
        .map = gText_Chasilla,
        .sprite = QUEST_SMOOTHIE_CRAFTING_PRODUCT,
        .spritetype = QUEST_SPRITE_TYPE_ITEM,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_SMOOTHIECRAFTING_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Smoothiecrafting,
                side_quest_map(QUEST_SMOOTHIE_CRAFTING_MAP),
                .warpId = 0,
            },
            [STATE_QUEST_SMOOTHIECRAFTING_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_Smoothiecrafting,
                side_quest_map(QUEST_SMOOTHIE_CRAFTING_MAP),
                .warpId = 0,
            },
            [STATE_QUEST_SMOOTHIECRAFTING_HAS_ITEMS] =
            {
                .name = COMPOUND_STRING("Has Items"),
                .setupFunc = DebugQuest_Smoothiecrafting,
                side_quest_map(QUEST_SMOOTHIE_CRAFTING_MAP),
                .warpId = 0,
            },
            [STATE_QUEST_SMOOTHIECRAFTING_REWARD] =
            {
                .name = COMPOUND_STRING("Has Reward"),
                .setupFunc = DebugQuest_Smoothiecrafting,
                side_quest_map(QUEST_SMOOTHIE_CRAFTING_MAP),
                .warpId = 0,
            },
            [STATE_QUEST_SMOOTHIECRAFTING_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Smoothiecrafting,
                side_quest_map(QUEST_SMOOTHIE_CRAFTING_MAP),
                .warpId = 0,
            },
        },
    },
    [QUEST_HODOUTUNNELS] =
    {
        .name = COMPOUND_STRING("Hodou City Tunnels"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Find somebody who might know the oldest secrets of the treasures hidden under {STR_VAR_1}."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("The eldest member of {STR_VAR_1} tricked you into helping him recover a treasure - his childhood photos..."),
        .descFunc = GetQuestDesc_Hodoutunnels,
        .map = gText_HodouCity,
        .sprite = OBJ_EVENT_GFX_OLD_MAN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_HODOUTUNNELS_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Hodoutunnels,
                side_quest_map(MAP_QUEST_HODOUTUNNELS_PARENT),
                .warpId = WARP_ID_NONE,
                .x = 35,
                .y = 10,
            },
            [STATE_QUEST_HODOUTUNNELS_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_Hodoutunnels,
                side_quest_map(MAP_QUEST_HODOUTUNNELS_PARENT),
                .warpId = WARP_ID_NONE,
                .x = 35,
                .y = 10,
            },
            [STATE_QUEST_HODOUTUNNELS_TALKED_TO_ELDER] =
            {
                .name = COMPOUND_STRING("Talked To Elder"),
                .setupFunc = DebugQuest_Hodoutunnels,
                side_quest_map(MAP_QUEST_HODOUTUNNELS_PARENT),
                .warpId = WARP_ID_NONE,
                .x = 35,
                .y = 10,
            },
            [STATE_QUEST_HODOUTUNNELS_DISCOVERED_SCROLL] =
            {
                .name = COMPOUND_STRING("Discovered Scroll"),
                .setupFunc = DebugQuest_Hodoutunnels,
                side_quest_map(MAP_QUEST_HODOUTUNNELS),
                .warpId = 0,
            },
            [STATE_QUEST_HODOUTUNNELS_HAS_TREASURE] =
            {
                .name = COMPOUND_STRING("Has Treasure"),
                .setupFunc = DebugQuest_Hodoutunnels,
                side_quest_map(MAP_QUEST_HODOUTUNNELS_PARENT),
                .warpId = WARP_ID_NONE,
                .x = 35,
                .y = 10,
            },
            [STATE_QUEST_HODOUTUNNELS_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Hodoutunnels,
                side_quest_map(MAP_QUEST_HODOUTUNNELS_PARENT),
                .warpId = WARP_ID_NONE,
                .x = 35,
                .y = 10,
            },
            [STATE_QUEST_HODOUTUNNELS_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Hodoutunnels,
                side_quest_map(MAP_QUEST_HODOUTUNNELS_PARENT),
                .warpId = WARP_ID_NONE,
                .x = 35,
                .y = 10,
            },
        },
    },
    [QUEST_PSYOP] =
    {
        .name = COMPOUND_STRING("# Psyop"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Bring a Phony {STR_VAR_1} to {STR_VAR_2}. Make sure it has maximum Effort Values and is in a {STR_VAR_3}."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("The transformation worked - {STR_VAR_1} was made Antique!"),
        .descFunc = GetQuestDesc_Psyop,
        .map = gText_RouteA,
        .sprite = SPECIES_SINISTEA,
        .spritetype = QUEST_SPRITE_TYPE_PKMN,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_PSYOP_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Psyop,
                side_quest_map(MAP_QUEST_PSYOP),
                .warpId = WARP_ID_NONE,
                .x = 61,
                .y = 11,
            },
            [STATE_QUEST_PSYOP_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_Psyop,
                side_quest_map(MAP_QUEST_PSYOP),
                .warpId = WARP_ID_NONE,
                .x = 61,
                .y = 11,
            },
            [STATE_QUEST_PSYOP_COMPLETE] =
            {
                .name = COMPOUND_STRING("Completed Quest"),
                .setupFunc = DebugQuest_Psyop,
                side_quest_map(MAP_QUEST_PSYOP),
                .warpId = WARP_ID_NONE,
                .x = 61,
                .y = 11,
            },
        },
    },
    [QUEST_BREAKTHEINTERNET] =
    {
        .name = gText_Quest_BreakTheInternet_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_BreakTheInternet_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_BreakTheInternet_DoneDesc,
        .map = gText_Quest_BreakTheInternet_Map,
        .sprite = OBJ_EVENT_GFX_CYCLING_TRIATHLETE_F,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sBreakTheInternet_Sub,
        .numSubquests = QUEST_BREAKTHEINTERNET_SUB_COUNT
    },
    [QUEST_RETURNDOLL] =
    {
        .name = COMPOUND_STRING("Return Doll"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Help Returndollchild find her missing doll! They mentioned it would only show up at night..."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Returndollchild was reunited with her doll! Or, whatever that was!"),
        .map = gText_MermerezaCity,
        .sprite = ITEM_QUEST_RETURNDOLL_DOLL,
        .spritetype = QUEST_SPRITE_TYPE_ITEM,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_RETURNDOLL_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not_Started"),
                .setupFunc = DebugQuest_Returndoll,
                side_quest_map(MAP_QUEST_RETURNDOLL_ORIGIN),
                .x = 6,
                .y = 22,
            },
            [STATE_QUEST_RETURNDOLL_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_Returndoll,
                side_quest_map(MAP_QUEST_RETURNDOLL_ORIGIN),
                .x = 6,
                .y = 22,
            },
            [STATE_QUEST_RETURNDOLL_BEFORE_BATTLE] =
            {
                .name = COMPOUND_STRING("Before Battle"),
                .setupFunc = DebugQuest_Returndoll,
                side_quest_map(MAP_QUEST_RETURNDOLL_TARGET),
                .x = 12,
                .y = 11,
            },
            [STATE_QUEST_RETURNDOLL_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Returndoll,
                side_quest_map(MAP_QUEST_RETURNDOLL_TARGET),
                .x = 12,
                .y = 11,
            },
            [STATE_QUEST_RETURNDOLL_COMPLETE_QUEST] =
            {
                .name = COMPOUND_STRING("Complete Quest"),
                .setupFunc = DebugQuest_Returndoll,
                side_quest_map(MAP_QUEST_RETURNDOLL_ORIGIN),
                .x = 6,
                .y = 22,
            },
        },
    },
    [QUEST_STOLENTRADE] =
    {
        .name = gText_Quest_StolenTrade_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_StolenTrade_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_StolenTrade_DoneDesc,
        .map = gText_Quest_StolenTrade_Map,
        .sprite = OBJ_EVENT_GFX_GIRL_3,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_BETWEENASTONEANDAHARDPLACE] =
    {
        .name = COMPOUND_STRING("Betweena Stone and a Hard Place"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Ride the G.R.U.N.T. Trolley {STR_VAR_1} time(s)."),
        .descFunc = GetQuestDesc_BetweenAStoneAndAHardPlace,
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You got the prize, but it was nothing Mega…"),
        .map = gText_CapheCity,
        .sprite = ITEM_FIRE_STONE,
        .spritetype = QUEST_SPRITE_TYPE_ITEM,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_1] =
            {
                .name = COMPOUND_STRING("1 GRUNT Rides"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_2] =
            {
                .name = COMPOUND_STRING("2 GRUNT Rides"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_3] =
            {
                .name = COMPOUND_STRING("3 GRUNT Rides"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_4] =
            {
                .name = COMPOUND_STRING("4 GRUNT Rides"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_5] =
            {
                .name = COMPOUND_STRING("5 GRUNT Rides"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_6] =
            {
                .name = COMPOUND_STRING("6 GRUNT Rides"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_7] =
            {
                .name = COMPOUND_STRING("7 GRUNT Rides"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_8] =
            {
                .name = COMPOUND_STRING("8 GRUNT Rides"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_GRUNT_RODE_9] =
            {
                .name = COMPOUND_STRING("9 GRUNT Rides"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_BETWEENASTONEANDAHARDPLACE_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_BetweenAStoneAndAHardPlace,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
        },
    },
    [QUEST_SHUTDOWNMEDICINEMAN] =
    {
        .name = COMPOUND_STRING("Shutdown Medicine Man"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Buy from all the different vendors around Resido to help BD improve her product!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("BD is going to use your market research to improve her products."),
        .map = COMPOUND_STRING("Cresalta Vista"),
        .sprite = OBJ_EVENT_GFX_BD,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sShutdownMedicineMan_Sub,
        .numSubquests = QUEST_SHUTDOWNMEDICINEMAN_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_ORIGIN),
                .warpId = WARP_ID_CRESALTA_VISTA_TO_SHOP_UNION,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_ORIGIN),
                .warpId = WARP_ID_CRESALTA_VISTA_TO_SHOP_UNION,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_BEFORE_SHUTDOWNMEDICINEMANDEALERA] =
            {
                .name = COMPOUND_STRING("Before A"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_A),
                .x = 6,
                .y = 26,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_AFTER_SHUTDOWNMEDICINEMANDEALERA] =
            {
                .name = COMPOUND_STRING("After A"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_A),
                .x = 6,
                .y = 26,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_BEFORE_SHUTDOWNMEDICINEMANDEALERB] =
            {
                .name = COMPOUND_STRING("Before B"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_B),
                .x = 7,
                .y = 12,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_AFTER_SHUTDOWNMEDICINEMANDEALERB] =
            {
                .name = COMPOUND_STRING("After B"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_B),
                .x = 7,
                .y = 12,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_BEFORE_SHUTDOWNMEDICINEMANDEALERC] =
            {
                .name = COMPOUND_STRING("Before C"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_C),
                .x = 25,
                .y = 19,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_AFTER_SHUTDOWNMEDICINEMANDEALERC] =
            {
                .name = COMPOUND_STRING("After C"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_C),
                .x = 25,
                .y = 19,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_BEFORE_SHUTDOWNMEDICINEMANDEALERD] =
            {
                .name = COMPOUND_STRING("Before D"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_D),
                .x = 10,
                .y = 16,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_AFTER_SHUTDOWNMEDICINEMANDEALERD] =
            {
                .name = COMPOUND_STRING("After D"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_D),
                .x = 10,
                .y = 16,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_ORIGIN),
                .warpId = WARP_ID_CRESALTA_VISTA_TO_SHOP_UNION,
            },
            [STATE_QUEST_SHUTDOWNMEDICINEMAN_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_ShutdownMedicineMan,
                side_quest_map(MAP_QUEST_SHUTDOWNMEDICINEMAN_ORIGIN),
                .warpId = WARP_ID_CRESALTA_VISTA_TO_SHOP_UNION,
            },
        },
    },
    [QUEST_BUILDINGSCOPE] =
    {
        .name = gText_Quest_BuildingScope_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_BuildingScope_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_BuildingScope_DoneDesc,
        .map = gText_Quest_BuildingScope_Map,
        .sprite = OBJ_EVENT_GFX_KEIYING,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_INSTALLNATUREPROBES] =
    {
        .name = COMPOUND_STRING("Install Nature Probes"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Help Installnatureprobesworker install the probes around {STR_VAR_1}."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("The probes were installed in {STR_VAR_1}... but Installnatureprobesworker was made redundant."),
        .descFunc = GetQuestDesc_InstallNatureProbes,
        .map = COMPOUND_STRING("Leaverra Forest"),
        .sprite = ITEM_NATURE_PROBE_A,
        .spritetype = QUEST_SPRITE_TYPE_ITEM,
        .subquests = sInstallNatureProbes_Sub,
        .numSubquests = QUEST_INSTALLNATUREPROBES_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_INSTALLNATUREPROBES_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_InstallNatureProbes,
                side_quest_map(MAP_QUEST_INSTALLNATUREPROBES),
                .warpId = 0,
            },
            [STATE_QUEST_INSTALLNATUREPROBES_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_InstallNatureProbes,
                side_quest_map(MAP_QUEST_INSTALLNATUREPROBES),
                .warpId = 0,
            },
            [STATE_QUEST_INSTALLNATUREPROBES_HILL_PROBE_INSTALLED] =
            {
                .name = COMPOUND_STRING("Hill Probe Installed"),
                .setupFunc = DebugQuest_InstallNatureProbes,
                side_quest_map(MAP_QUEST_INSTALLNATUREPROBES),
                .warpId = 0,
            },
            [STATE_QUEST_INSTALLNATUREPROBES_FOREST_PROBE_INSTALLED] =
            {
                .name = COMPOUND_STRING("Forest Probe Installed"),
                .setupFunc = DebugQuest_InstallNatureProbes,
                side_quest_map(MAP_QUEST_INSTALLNATUREPROBES),
                .warpId = 0,
            },
            [STATE_QUEST_INSTALLNATUREPROBES_SHORE_PROBE_INSTALLED] =
            {
                .name = COMPOUND_STRING("Shore Probe Installed"),
                .setupFunc = DebugQuest_InstallNatureProbes,
                side_quest_map(MAP_QUEST_INSTALLNATUREPROBES),
                .warpId = 0,
            },
            [STATE_QUEST_INSTALLNATUREPROBES_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_InstallNatureProbes,
                side_quest_map(MAP_QUEST_INSTALLNATUREPROBES),
                .warpId = 0,
            },
        },
    },
    [QUEST_MANOFMANYHATS] =
    {
        .name = COMPOUND_STRING("Man Of Many Hats"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Bring the headphones from the {STR_VAR_1} Ranger Station to Installnatureprobesworker at {STR_VAR_2}. The door password is “J4CKW41K3r”."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Installnatureprobesworker got their headphones back."),
        .descFunc = GetQuestDesc_Manofmanyhats,
        .map = COMPOUND_STRING("ResidoRegion"),
        .sprite = OBJ_EVENT_GFX_INSTALLNATUREPROBES_RANGER,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_MANOFMANYHATS_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_ManOfManyHats,
                side_quest_map(MAP_QUEST_MANOFMANYHATS),
                .warpId = 0,
            },
            [STATE_QUEST_MANOFMANYHATS_BOBA_VISITED] =
            {
                .name = COMPOUND_STRING("Visited Waiter"),
                .setupFunc = DebugQuest_ManOfManyHats,
                side_quest_map(MAP_QUEST_MANOFMANYHATS_RESTAURANT),
                .warpId = 0,
            },
            [STATE_QUEST_MANOFMANYHATS_FISH_VISITED] =
            {
                .name = COMPOUND_STRING("Visited Fisherman"),
                .setupFunc = DebugQuest_ManOfManyHats,
                side_quest_map(MAP_QUEST_MANOFMANYHATS_LAKE),
                .warpId = 0,
            },
            [STATE_QUEST_MANOFMANYHATS_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_ManOfManyHats,
                side_quest_map(MAP_QUEST_MANOFMANYHATS),
                .warpId = 0,
            },
            [STATE_QUEST_MANOFMANYHATS_OUTPOST_VISITED] =
            {
                .name = COMPOUND_STRING("Visited Outpost"),
                .setupFunc = DebugQuest_ManOfManyHats,
                side_quest_map(MAP_QUEST_MANOFMANYHATS_TARGET),
                .warpId = 0,
            },
            [STATE_QUEST_MANOFMANYHATS_HEADPHONES_PICKED_UP] =
            {
                .name = COMPOUND_STRING("Got the Headphones"),
                .setupFunc = DebugQuest_ManOfManyHats,
                side_quest_map(MAP_QUEST_MANOFMANYHATS),
                .warpId = 0,
            },
            [STATE_QUEST_MANOFMANYHATS_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_ManOfManyHats,
                side_quest_map(MAP_QUEST_MANOFMANYHATS),
                .warpId = 0,
            }
        },
    },
    [QUEST_RECRUITLOCALARTISTS] =
    {
        .name = gText_Quest_RecruitLocalArtists_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_RecruitLocalArtists_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_RecruitLocalArtists_DoneDesc,
        .map = gText_Quest_RecruitLocalArtists_Map,
        .sprite = OBJ_EVENT_GFX_RAMESH,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sRecruitLocalArtists_Sub,
        .numSubquests = QUEST_RECRUITLOCALARTISTS_SUB_COUNT
    },
    [QUEST_RESTAURANTEXPANSION1] =
    {
        .name = COMPOUND_STRING("Restaurant Expansion"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Deliver the {STR_VAR_1} from Belen's new menu to the Pokemon Center Clerk in {STR_VAR_2}."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Word is getting out about Needles, even to clients that usually never went. Belen’s new strategy is slowly taking shape."),
        .descFunc = GetQuestDesc_RestaurantExpansion1,
        .map = gText_CapheCity,
        .sprite = OBJ_EVENT_GFX_BELEN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sRestaurantExpansion1_Sub,
        .numSubquests = QUEST_RESTAURANTEXPANSION1_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_RESTAURANTEXPANSION1_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Restaurantexpansion1,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_0),
                .warpId = 0,
            },
            [STATE_QUEST_RESTAURANTEXPANSION1_HELPED_UNHOUSED] =
            {
                .name = COMPOUND_STRING("Helped Unhoused"),
                .setupFunc = DebugQuest_Restaurantexpansion1,
                side_quest_map(MAP_OROLAND),
                .warpId = 0,
                .x = 2,
                .y = 19,
            },
            [STATE_QUEST_RESTAURANTEXPANSION1_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_Restaurantexpansion1,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_0),
                .warpId = 0,
            },
                [STATE_QUEST_RESTAURANTEXPANSION1_PICKUP_CHE] =
                {
                    .name = COMPOUND_STRING("Pickup Che"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_0),
                    .warpId = 0,
                },
                [STATE_QUEST_RESTAURANTEXPANSION1_DELIVER_CHE] =
                {
                    .name = COMPOUND_STRING("Deliver Che"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_1),
                    .warpId = 0,
                },
                [STATE_QUEST_RESTAURANTEXPANSION1_PICKUP_KARIOKA] =
                {
                    .name = COMPOUND_STRING("Pickup Karioka"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_0),
                    .warpId = 0,
                },
                [STATE_QUEST_RESTAURANTEXPANSION1_DELIVER_KARIOKA] =
                {
                    .name = COMPOUND_STRING("Deliver Karioka"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_2),
                    .warpId = 0,
                },
                [STATE_QUEST_RESTAURANTEXPANSION1_PICKUP_CHEBUREKI] =
                {
                    .name = COMPOUND_STRING("Pickup Chebureki"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_0),
                    .warpId = 0,
                },
                [STATE_QUEST_RESTAURANTEXPANSION1_DELIVER_CHEBUREKI] =
                {
                    .name = COMPOUND_STRING("Deliver Chebureki"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_3),
                    .warpId = 0,
                },
                [STATE_QUEST_RESTAURANTEXPANSION1_PICKUP_JIANBING] =
                {
                    .name = COMPOUND_STRING("Pickup Jianbing"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_0),
                    .warpId = 0,
                },
                [STATE_QUEST_RESTAURANTEXPANSION1_DELIVER_JIANBING] =
                {
                    .name = COMPOUND_STRING("Deliver Jianbing"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_4),
                    .warpId = 0,
                },
                [STATE_QUEST_RESTAURANTEXPANSION1_REWARD] =
                {
                    .name = COMPOUND_STRING("Reward"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_0),
                    .warpId = 0,
                },
                [STATE_QUEST_RESTAURANTEXPANSION1_COMPLETE] =
                {
                    .name = COMPOUND_STRING("Complete"),
                    .setupFunc = DebugQuest_Restaurantexpansion1,
                    side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_0),
                    .warpId = 0,
                },
        },
    },
    [QUEST_RESTAURANTEXPANSION2] =
    {
        .name = COMPOUND_STRING("Resturant Expansion 2"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Track down the people who responded to Belén’s zap on Buzzr."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("The new hires appear to be doing well! The opening of Flowers has been a success."),
        .map = COMPOUND_STRING("Flowers"),
        .sprite = OBJ_EVENT_GFX_BELEN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sRestaurantExpansion2_Sub,
        .numSubquests = QUEST_RESTAURANTEXPANSION2_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_RESTAURANTEXPANSION2_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_FLOWERS),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 3,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_FLOWERS),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 3,
            },
            [STATE_QUEST_RESTAURANTEXPANSION2_BEFORE_HOSTESS_BATTLE] =
            {
                .name = COMPOUND_STRING("Before Hostess Battle"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_1),
                .warpId = WARP_ID_NONE,
                .x = 69,
                .y = 8,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_AFTER_HOSTESS_BATTLE] =
            {
                .name = COMPOUND_STRING("After Hostess Battle"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_1),
                .warpId = WARP_ID_NONE,
                .x = 69,
                .y = 8,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_RECRUITED_HOSTESS] =
            {
                .name = COMPOUND_STRING("Recruited Hostess"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_1),
                .warpId = WARP_ID_NONE,
                .x = 69,
                .y = 8,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_BEFORE_CHEF_BATTLE] =
            {
                .name = COMPOUND_STRING("Before Chef Battle"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_2),
                .warpId = WARP_ID_NONE,
                .x = 0,
                .y = 9,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_AFTER_CHEF_BATTLE] =
            {
                .name = COMPOUND_STRING("After Chef Battle"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_2),
                .warpId = WARP_ID_NONE,
                .x = 0,
                .y = 9,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_RECRUITED_CHEF] =
            {
                .name = COMPOUND_STRING("Recruited Chef"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_2),
                .warpId = WARP_ID_NONE,
                .x = 0,
                .y = 9,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_BEFORE_LINECOOK_BATTLE] =
            {
                .name = COMPOUND_STRING("Before Linecook Battle"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_3),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 9,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_AFTER_LINECOOK_BATTLE] =
            {
                .name = COMPOUND_STRING("After Linecook Battle"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_3),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 9,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_RECRUITED_LINECOOK] =
            {
                .name = COMPOUND_STRING("Recruited Linecook"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_3),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 9,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_BEFORE_BUSSER_BATTLE] =
            {
                .name = COMPOUND_STRING("Before Busser Battle"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_4),
                .warpId = WARP_ID_NONE,
                .x = 66,
                .y = 46,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_AFTER_BUSSER_BATTLE] =
            {
                .name = COMPOUND_STRING("After Busser Battle"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_4),
                .warpId = WARP_ID_NONE,
                .x = 66,
                .y = 46,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_RECRUITED_BUSSER] =
            {
                .name = COMPOUND_STRING("Recruited Busser"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_4),
                .warpId = WARP_ID_NONE,
                .x = 14,
                .y = 4,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_FLOWERS),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 3,

            },
            [STATE_QUEST_RESTAURANTEXPANSION2_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Restaurantexpansion2,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION1_FLOWERS),
                .warpId = WARP_ID_NONE,
                .x = 9,
                .y = 3,

            }
        },
    },
    [QUEST_CULTURALPURITY] =
    {
        .name = COMPOUND_STRING("Cultural Purity"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING(""),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You helped show Shinzo that clinging to traditions doesn’t always make you stronger. He has a lot of growing to do."),
        .descFunc = GetQuestDesc_CulturalPurity,
        .map = COMPOUND_STRING("Hodou City"),
        .sprite = ITEM_QUEST_CULTURALPURITY_1,
        .spritetype = QUEST_SPRITE_TYPE_ITEM,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_CULTURAL_PURITY_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_START),
                .warpId = WARP_ID_NONE,
                .x = 3,
                .y = 16,
            },
            [STATE_QUEST_CULTURAL_PURITY_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_START),
                .warpId = WARP_ID_NONE,
                .x = 3,
                .y = 16,
            },
            [STATE_QUEST_CULTURAL_PURITY_ASKED_DONATE_LEVEL_A] =
            {
                .name = COMPOUND_STRING("Asked Donate Level A"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_FRONT_A),
                .warpId = WARP_ID_HERBAL_TO_HODOU_RIGHT,
            },
            [STATE_QUEST_CULTURAL_PURITY_STARTED_LEVEL_A] =
            {
                .name = COMPOUND_STRING("Started Level A"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_A),
                .warpId = WARP_ID_BACKROOM_A_TO_HERBAL_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_DEFEATED_A1] =
            {
                .name = COMPOUND_STRING("Defeated A1"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_A),
                .warpId = WARP_ID_BACKROOM_A_TO_HERBAL_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_DEFEATED_A2] =
            {
                .name = COMPOUND_STRING("Defeated A2"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_A),
                .warpId = WARP_ID_BACKROOM_A_TO_HERBAL_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_DEFEATED_A3] =
            {
                .name = COMPOUND_STRING("Defeated A3"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_A),
                .warpId = WARP_ID_BACKROOM_A_TO_HERBAL_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_CLEARED_LEVEL_A] =
            {
                .name = COMPOUND_STRING("Cleared Level A"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_A),
                .warpId = WARP_ID_BACKROOM_A_TO_HERBAL_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_ASKED_DONATE_LEVEL_B] =
            {
                .name = COMPOUND_STRING("Asked Donate Level B"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_FRONT_B),
                .warpId = WARP_ID_COOKIE_TO_HODOU_RIGHT,
            },
            [STATE_QUEST_CULTURAL_PURITY_STARTED_LEVEL_B] =
            {
                .name = COMPOUND_STRING("Started Level B"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_B),
                .warpId = WARP_ID_BACKROOM_B_TO_COOKIE_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_DEFEATED_B1] =
            {
                .name = COMPOUND_STRING("Defeated B1"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_B),
                .warpId = WARP_ID_BACKROOM_B_TO_COOKIE_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_DEFEATED_B2] =
            {
                .name = COMPOUND_STRING("Defeated B2"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_B),
                .warpId = WARP_ID_BACKROOM_B_TO_COOKIE_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_DEFEATED_B3] =
            {
                .name = COMPOUND_STRING("Defeated B3"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_B),
                .warpId = WARP_ID_BACKROOM_B_TO_COOKIE_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_CLEARED_LEVEL_B] =
            {
                .name = COMPOUND_STRING("Cleared Level B"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_B),
                .warpId = WARP_ID_BACKROOM_B_TO_COOKIE_LEFT,
            },
            [STATE_QUEST_CULTURAL_PURITY_ASKED_DONATE_LEVEL_C] =
            {
                .name = COMPOUND_STRING("Asked Donate Level C"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_FRONT_C),
                .warpId = WARP_ID_ALLEY_1_TO_HODOU,
            },
            [STATE_QUEST_CULTURAL_PURITY_STARTED_LEVEL_C] =
            {
                .name = COMPOUND_STRING("Started Level C"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_C),
                .warpId = WARP_ID_BACKROOM_TO_ALLEY_1_RIGHT,
            },
            [STATE_QUEST_CULTURAL_PURITY_CLEARED_LEVEL_C] =
            {
                .name = COMPOUND_STRING("Cleared Level C"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_C),
                .warpId = WARP_ID_BACKROOM_TO_ALLEY_1_RIGHT,
            },
            [STATE_QUEST_CULTURAL_PURITY_CHALLENGED_LEADER] =
            {
                .name = COMPOUND_STRING("Challenged Leader"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_FRONT_D),
                .warpId = WARP_ID_NONE,
                .x = 12,
                .y = 16,
            },
            [STATE_QUEST_CULTURAL_PURITY_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_D),
                .warpId = WARP_ID_CULTHOUSE_TO_HODOU_RIGHT,
            },
            [STATE_QUEST_CULTURAL_PURITY_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_CulturalPurity,
                side_quest_map(MAP_QUEST_CULTURAL_PURITY_BACK_D),
                .warpId = WARP_ID_CULTHOUSE_TO_HODOU_RIGHT,
            },
        }
    },
    [QUEST_HYBRIDCULTURE] =
    {
        .name = COMPOUND_STRING("Hybrid Culture"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING(""),
        .desc[FLAG_GET_REWARD] = COMPOUND_STRING("Shinzo is waiting to thank you outside the {STR_VAR_1} Gym."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You helped Shinzo see the value of Resido culture."),
        .descFunc = GetQuestDesc_HybridCulture,
        .map = COMPOUND_STRING("Tora Town"),
        .sprite = OBJ_EVENT_GFX_SHINZO,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sHybridCulture_Sub,
        .numSubquests = QUEST_HYBRIDCULTURE_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_HYBRID_CULTURE_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_START),
                .warpId = WARP_ID_NONE,
                .x = 15,
                .y = 7,
            },
            [STATE_QUEST_HYBRID_CULTURE_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_START),
                .warpId = WARP_ID_NONE,
                .x = 15,
                .y = 7,
            },
            [STATE_QUEST_HYBRID_CULTURE_BEFORE_SUNRISE] =
            {
                .name = COMPOUND_STRING("Before Sunrise"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_1),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 38,
            },
            [STATE_QUEST_HYBRID_CULTURE_AFTER_SUNRISE] =
            {
                .name = COMPOUND_STRING("After Sunrise"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_1),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 38,
            },
            [STATE_QUEST_HYBRID_CULTURE_BEFORE_BIRDS] =
            {
                .name = COMPOUND_STRING("Before Birds"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_2),
                .warpId = WARP_ID_NONE,
                .x = 17,
                .y = 10,
            },
            [STATE_QUEST_HYBRID_CULTURE_DURING_BIRDS] =
            {
                .name = COMPOUND_STRING("During Birds"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_2),
                .warpId = WARP_ID_NONE,
                .x = 17,
                .y = 10,
            },
            [STATE_QUEST_HYBRID_CULTURE_AFTER_BIRDS] =
            {
                .name = COMPOUND_STRING("After Birds"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_2),
                .warpId = WARP_ID_NONE,
                .x = 17,
                .y = 10,
            },
            [STATE_QUEST_HYBRID_CULTURE_BEFORE_LUNCH] =
            {
                .name = COMPOUND_STRING("Before Lunch"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_3),
                .warpId = WARP_ID_MERMEREZA_BAR_LEFT,
            },
            [STATE_QUEST_HYBRID_CULTURE_AFTER_LUNCH] =
            {
                .name = COMPOUND_STRING("After Lunch"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_3),
                .warpId = WARP_ID_MERMEREZA_BAR_LEFT,
            },
            [STATE_QUEST_HYBRID_CULTURE_BEFORE_EXPLORATION] =
            {
                .name = COMPOUND_STRING("Before Exploration"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_4),
                .warpId = WARP_ID_CHAPEL_END_TO_INTERIOR,
            },
            [STATE_QUEST_HYBRID_CULTURE_AFTER_EXPLORATION] =
            {
                .name = COMPOUND_STRING("After Exploration"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_4),
                .warpId = WARP_ID_CHAPEL_END_TO_INTERIOR,
            },
            [STATE_QUEST_HYBRID_CULTURE_BEFORE_HIKING] =
            {
                .name = COMPOUND_STRING("Before Hiking"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_5),
                .x = 24,
                .y = 49,
            },
            [STATE_QUEST_HYBRID_CULTURE_AFTER_HIKING] =
            {
                .name = COMPOUND_STRING("After Hiking"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_5),
                .x = 24,
                .y = 49,
            },
            [STATE_QUEST_HYBRID_CULTURE_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_FINISH),
                .x = 15,
                .y = 7,
            },
            [STATE_QUEST_HYBRID_CULTURE_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_HybridCulture,
                side_quest_map(MAP_QUEST_HYBRID_CULTURE_FINISH),
                .x = 15,
                .y = 7,
            },
        }
    },
    [QUEST_ALOHAFROMALOLA] =
    {
        .name = COMPOUND_STRING("Aloha From Alola"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Defeat Emrys in a practice battle to demonstrate you can handle the power of Z-Moves."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You performed in Emrys’ Z-Power Exhibition!"),
        .descFunc = GetQuestDesc_AlohaFromAlola,
        .map = COMPOUND_STRING("Perlacia City Museum"),
        .sprite = OBJ_EVENT_GFX_EMRYS,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_ALOHAFROMALOLA_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_AlohaFromAlola,
                side_quest_map(MAP_QUEST_ALOHAFROMALOLA_BEGINNING),
                .warpId = WARP_ID_PERLACIA_CITY_TO_GYM_1,
            },
            [STATE_QUEST_ALOHAFROMALOLA_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_AlohaFromAlola,
                side_quest_map(MAP_QUEST_ALOHAFROMALOLA_BEGINNING),
                .warpId = WARP_ID_PERLACIA_CITY_TO_GYM_1,
            },
            [STATE_QUEST_ALOHAFROMALOLA_NOT_READY] =
            {
                .name = COMPOUND_STRING("Not Ready"),
                .setupFunc = DebugQuest_AlohaFromAlola,
                side_quest_map(MAP_QUEST_ALOHAFROMALOLA_BATTLE),
                .warpId = WARP_ID_PERLACIA_EXHIBITION_TO_MUSEUM,
            },
            [STATE_QUEST_ALOHAFROMALOLA_HAS_MONS] =
            {
                .name = COMPOUND_STRING("Has Mons"),
                .setupFunc = DebugQuest_AlohaFromAlola,
                side_quest_map(MAP_QUEST_ALOHAFROMALOLA_BATTLE),
                .warpId = WARP_ID_PERLACIA_EXHIBITION_TO_MUSEUM,
            },
            [STATE_QUEST_ALOHAFROMALOLA_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_AlohaFromAlola,
                side_quest_map(MAP_QUEST_ALOHAFROMALOLA_REWARD),
                .warpId = WARP_ID_PERLACIA_MUSEUM_TO_EXHIBITION,
            },
            [STATE_QUEST_ALOHAFROMALOLA_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_AlohaFromAlola,
                side_quest_map(MAP_QUEST_ALOHAFROMALOLA_REWARD),
                .warpId = WARP_ID_PERLACIA_MUSEUM_TO_EXHIBITION,
            },
        },
    },
    [QUEST_BUILDINGANEXHIBIT] =
    {
        .name = COMPOUND_STRING("Building an Exhibit"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Track down all of the items for Emrys’ {STR_VAR_1} exhibit."),
        .desc[FLAG_GET_REWARD] = COMPOUND_STRING(""),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You weren’t able to get any of Emrys’ items, but they didn’t seem too upset about it."),
        .descFunc = GetQuestDesc_BuildingAnExhibit,
        .map = COMPOUND_STRING("Route 98"),
        .sprite = OBJ_EVENT_GFX_EMRYS,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sBuildingAnExhibit_Sub,
        .numSubquests = QUEST_BUILDINGANEXHIBIT_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_BUILDINGANEXHIBIT_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_START),
                .x = 27,
                .y = 22,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_START),
                .x = 27,
                .y = 22,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_BEFORE_EXHIBITITEMHOLDERA] =
            {
                .name = COMPOUND_STRING("Before Exhibititemholdera"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_EXHIBITITEMHOLDERA),
                .x = 13,
                .y = 25,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_AFTER_EXHIBITITEMHOLDERA] =
            {
                .name = COMPOUND_STRING("After Exhibititemholdera"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_EXHIBITITEMHOLDERA),
                .x = 13,
                .y = 25,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_BEFORE_EXHIBITITEMHOLDERB] =
            {
                .name = COMPOUND_STRING("Before Exhibititemholderb"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_EXHIBITITEMHOLDERB),
                .x = 15,
                .y = 25,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_AFTER_EXHIBITITEMHOLDERB] =
            {
                .name = COMPOUND_STRING("After Exhibititemholderb"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_EXHIBITITEMHOLDERB),
                .x = 15,
                .y = 25,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_BEFORE_EXHIBITITEMHOLDERC] =
            {
                .name = COMPOUND_STRING("Before Exhibititemholderc"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_EXHIBITITEMHOLDERC),
                .x = 16,
                .y = 25,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_AFTER_EXHIBITITEMHOLDERC] =
            {
                .name = COMPOUND_STRING("After Exhibititemholderc"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_EXHIBITITEMHOLDERC),
                .x = 16,
                .y = 25,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_BEFORE_EXHIBITITEMHOLDERD] =
            {
                .name = COMPOUND_STRING("Before Exhibititemholderd"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_EXHIBITITEMHOLDERD),
                .x = 16,
                .y = 25,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_AFTER_EXHIBITITEMHOLDERD] =
            {
                .name = COMPOUND_STRING("After Exhibititemholderd"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_EXHIBITITEMHOLDERD),
                .x = 16,
                .y = 25,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_START),
                .x = 0,
                .y = 0,
            },
            [STATE_QUEST_BUILDINGANEXHIBIT_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_BuildingAExhibit,
                side_quest_map(MAP_QUEST_BUILDINGANEXHIBIT_START),
                .x = 0,
                .y = 0,
            },
        },
    },
    [QUEST_PEN_TEST] =
    {
        .name = COMPOUND_STRING(""),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING(""),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING(""),
        .map = COMPOUND_STRING(""),
        .sprite = OBJ_EVENT_GFX_NERIENE,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_INVERSEHALLUCINOGENIC] =
    {
        .name = gText_Quest_InverseHallucinogenic_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_InverseHallucinogenic_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_InverseHallucinogenic_DoneDesc,
        .map = gText_Quest_InverseHallucinogenic_Map,
        .sprite = OBJ_EVENT_GFX_BD,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_CONTRACTORPORYGON] =
    {
        .name = gText_Quest_ContractorPorygon_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_ContractorPorygon_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_ContractorPorygon_DoneDesc,
        .map = gText_Quest_ContractorPorygon_Map,
        .sprite = OBJ_EVENT_GFX_RUNNING_TRIATHLETE_F,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sContractorPorygon_Sub,
        .numSubquests = QUEST_CONTRACTORPORYGON_SUB_COUNT
    },
    [QUEST_ANGELDELIVERY] =
    {
        .name = COMPOUND_STRING("Angel Delivery"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Help AngeldeliverybikerA pass the Gear Grind Gang initiation. Deliver the {STR_VAR_1} to AngeldeliverybikerB in {STR_VAR_2}."),
        .desc[FLAG_GET_REWARD] = COMPOUND_STRING("Head to the Gear Grind Gang HQ in {STR_VAR_3} for your thanks!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("The Gear Grind Gang has welcomed you as one of their own."),
        .map = COMPOUND_STRING("Pioca Bridge"),
        .sprite = OBJ_EVENT_GFX_ANGELDELIVERYBIKERA,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .descFunc = GetQuestDesc_AngelDelivery,
        .states =
        {
            [STATE_QUEST_ANGELDELIVERY_QUEST_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Quest Not Started"),
                .setupFunc = DebugQuest_AngelDelivery,
                side_quest_map(MAP_PIOCA_BRIDGE),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 17,
            },
            [STATE_QUEST_ANGELDELIVERY_RECEIVED_BIKE] =
            {
                .name = COMPOUND_STRING("Received Bike"),
                .setupFunc = DebugQuest_AngelDelivery,
                side_quest_map(MAP_PIOCA_BRIDGE),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 17,
            },
            [STATE_QUEST_ANGELDELIVERY_ABOUT_TO_DELIVER_ITEM] =
            {
                .name = COMPOUND_STRING("About To_Deliver Item"),
                .setupFunc = DebugQuest_AngelDelivery,
                side_quest_map(MAP_CUCONU_TOWN),
                .warpId = WARP_ID_NONE,
                .x = 29,
                .y = 3,
            },
            [STATE_QUEST_ANGELDELIVERY_DELIVERED_ITEM] =
            {
                .name = COMPOUND_STRING("Delivered Item"),
                .setupFunc = DebugQuest_AngelDelivery,
                side_quest_map(MAP_CUCONU_TOWN),
                .warpId = WARP_ID_NONE,
                .x = 29,
                .y = 3,
            },
            [STATE_QUEST_ANGELDELIVERY_BEFORE_BATTLE] =
            {
                .name = COMPOUND_STRING("Before Battle"),
                .setupFunc = DebugQuest_AngelDelivery,
                side_quest_map(MAP_CURENO_PORT_GEAR_GRIND_GANG_HOUSE),
                .warpId = 0,
            },
            [STATE_QUEST_ANGELDELIVERY_HAS_LOST_BATTLE] =
            {
                .name = COMPOUND_STRING("Has Lost Battle"),
                .setupFunc = DebugQuest_AngelDelivery,
                side_quest_map(MAP_CURENO_PORT),
                .warpId = 0,
            },
            [STATE_QUEST_ANGELDELIVERY_COMPLETED_QUEST] =
            {
                .name = COMPOUND_STRING("Completed Quest"),
                .setupFunc = DebugQuest_AngelDelivery,
                side_quest_map(MAP_CURENO_PORT_GEAR_GRIND_GANG_HOUSE),
                .warpId = 0,
            },
        },
    },
    [QUEST_GETTHEBANDBACKTOGETHER] =
    {
        .name = COMPOUND_STRING("Get The Band Back Together"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Find all the members of the Gear Grind Gang and let them know about the new hacker house initiative. Make sure you’re riding your {STR_VAR_1}!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("The Gear Grind Gang is working on getting more bikes to more people in Resido. Your {STR_VAR_1} now has the Acro upgrade!"),
        .descFunc = GetQuestDesc_GetTheBandBackTogether,
        .map = gText_CurenoPort,
        .sprite = OBJ_EVENT_GFX_ANGELDELIVERYBIKERC,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sGetTheBandBackTogether_Sub,
        .numSubquests = QUEST_GETTHEBANDBACKTOGETHER_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_CURENO_PORT_GEAR_GRIND_GANG_HOUSE),
                .warpId = 0,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_CURENO_PORT_GEAR_GRIND_GANG_HOUSE),
                .warpId = 0,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_A] =
            {
                .name = COMPOUND_STRING("Recruit A"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_QUEST_GETTHEBANDBACKTOGETHERBIKERA),
                .x = 19,
                .y = 5,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_B] =
            {
                .name = COMPOUND_STRING("Recruit B"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_QUEST_GETTHEBANDBACKTOGETHERBIKERB),
                .x = 15,
                .y = 4,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_C] =
            {
                .name = COMPOUND_STRING("Recruit C"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_QUEST_GETTHEBANDBACKTOGETHERBIKERC),
                .x = 17,
                .y = 13,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_D] =
            {
                .name = COMPOUND_STRING("Recruit D"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_QUEST_GETTHEBANDBACKTOGETHERBIKERD),
                .x = 14,
                .y = 4,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_E] =
            {
                .name = COMPOUND_STRING("Recruit E"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_QUEST_GETTHEBANDBACKTOGETHERBIKERE),
                .x = 21,
                .y = 3,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_F] =
            {
                .name = COMPOUND_STRING("Recruit F"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_QUEST_GETTHEBANDBACKTOGETHERBIKERF),
                .x = 16,
                .y = 15,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_RECRUIT_G] =
            {
                .name = COMPOUND_STRING("Recruit G"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_QUEST_GETTHEBANDBACKTOGETHERBIKERG),
                .x = 0,
                .y = 4,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_CURENO_PORT_GEAR_GRIND_GANG_HOUSE),
                .warpId = 0,
            },
            [STATE_QUEST_GETTHEBANDBACKTOGETHER_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Getthebandbacktogether,
                side_quest_map(MAP_CURENO_PORT_GEAR_GRIND_GANG_HOUSE),
                .warpId = 0,
            },
        },
    },
    [QUEST_FOODTRUCKBUREACRACY] =
    {
        .name = gText_Quest_FoodTruckBureacracy_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_FoodTruckBureacracy_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_FoodTruckBureacracy_DoneDesc,
        .map = gText_Quest_FoodTruckBureacracy_Map,
        .sprite = OBJ_EVENT_GFX_YOUNGSTER,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_CUTEPOKEMON] =
    {
        .name = gText_Quest_CutePokemon_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_CutePokemon_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_CutePokemon_DoneDesc,
        .map = gText_Quest_CutePokemon_Map,
        .sprite = OBJ_EVENT_GFX_WOMAN_5,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sCutePokemon_Sub,
        .numSubquests = QUEST_CUTEPOKEMON_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_CUTEPOKEMON_QUEST_NOT_STARTED]=
            {
                .name = COMPOUND_STRING("Quest Not Started"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_PERLACIA_CITY),
                .warpId = 11,
            },
            [STATE_QUEST_CUTEPOKEMON_GUESSING_FOR_EISCUE]=
            {
                .name = COMPOUND_STRING("Guessing for Eiscue"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_PERLACIA_CITY_COFFEE),
                .x = 4,
                .y = 7,
            },
            [STATE_QUEST_CUTEPOKEMON_GAVE_EISCUE]=
            {
                .name = COMPOUND_STRING("Gave Eiscue"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_QIU_VILLAGE),
                .warpId = 2,
            },
            [STATE_QUEST_CUTEPOKEMON_WON_BATTLE_1]=
            {
                .name = COMPOUND_STRING("Won Battle 1"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_QIU_VILLAGE),
                .warpId = 2,
            },
            [STATE_QUEST_CUTEPOKEMON_GUESSING_FOR_CORSOLA]=
            {
                .name = COMPOUND_STRING("Guessing for Corsola"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_QIU_VILLAGE),
                .warpId = 2,
            },
            [STATE_QUEST_CUTEPOKEMON_GAVE_CORSOLA]=
            {
                .name = COMPOUND_STRING("Gave Corsola"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_CRESALTA_VISTA),
                .warpId = 0,
            },
            [STATE_QUEST_CUTEPOKEMON_WON_BATTLE_2]=
            {
                .name = COMPOUND_STRING("Won Battle 2"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_CRESALTA_VISTA),
                .warpId = 0,
            },
            [STATE_QUEST_CUTEPOKEMON_GUESSING_FOR_DUSKULL]=
            {
                .name = COMPOUND_STRING("Guessing for Duskull"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_CRESALTA_VISTA),
                .warpId = 0,
            },
            [STATE_QUEST_CUTEPOKEMON_GAVE_DUSKULL]=
            {
                .name = COMPOUND_STRING("Gave Duskull"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_HALAI_ISLAND),
                .warpId = 4,
            },
            [STATE_QUEST_CUTEPOKEMON_WON_BATTLE_3]=
            {
                .name = COMPOUND_STRING("Won Battle 3"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_HALAI_ISLAND),
                .warpId = 4,
            },
            [STATE_QUEST_CUTEPOKEMON_GUESSING_FOR_SCRAFTY]=
            {
                .name = COMPOUND_STRING("Guessing for Scrafty"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_HALAI_ISLAND),
                .warpId = 4,
            },
            [STATE_QUEST_CUTEPOKEMON_QUEST_COMPLETE]=
            {
                .name = COMPOUND_STRING("Quest Complete"),
                .setupFunc = DebugQuest_CutePokemon,
                side_quest_map(MAP_HALAI_ISLAND),
                .warpId = 4,
            },
        },
    },
    [QUEST_WALLACEARMY] =
    {
        .name = COMPOUND_STRING("Wallace Army"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Find Wallace’s biggest supporters and get them to stop attacking The Tide on social media."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("The fans have mellowed out… for now."),
        .map = COMPOUND_STRING("Arantraz"),
        .sprite = OBJ_EVENT_QUEST_WALLACEARMY_TIDE_A,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sWallaceArmy_Sub,
        .numSubquests = QUEST_WALLACEARMY_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_WALLACE_ARMY_NOT_STARTED]=
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_ORIGIN),
                .warpId = 0,
            },
            [STATE_QUEST_WALLACE_ARMY_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_ORIGIN),
                .warpId = 0,
            },
            [STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_B] =
            {
                .name = COMPOUND_STRING("Before Stan B"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_B),
                .warpId = 0,
                .x = 28,
                .y = 11,
            },
            [STATE_QUEST_WALLACE_ARMY_AFTER_STAN_B] =
            {
                .name = COMPOUND_STRING("After Stan B"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_B),
                .warpId = 0,
                .x = 28,
                .y = 11,
            },
            [STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_C] =
            {
                .name = COMPOUND_STRING("Before Stan C"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_C),
                .warpId = 0,
                .x = 3,
                .y = 12,
            },
            [STATE_QUEST_WALLACE_ARMY_AFTER_STAN_C] =
            {
                .name = COMPOUND_STRING("After Stan C"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_C),
                .warpId = 0,
                .x = 3,
                .y = 12,
            },
            [STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_D] =
            {
                .name = COMPOUND_STRING("Before Stan D"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_D),
                .warpId = 0,
                .x = 74,
                .y = 18,
            },
            [STATE_QUEST_WALLACE_ARMY_AFTER_STAN_D] =
            {
                .name = COMPOUND_STRING("After Stan D"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_D),
                .warpId = 0,
                .x = 74,
                .y = 18,
            },
            [STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_E] =
            {
                .name = COMPOUND_STRING("Before Stan E"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_E),
                .warpId = 0,
                .x = 19,
                .y = 13,
            },
            [STATE_QUEST_WALLACE_ARMY_AFTER_STAN_E] =
            {
                .name = COMPOUND_STRING("After Stan E"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_E),
                .warpId = 0,
                .x = 19,
                .y = 13,
            },
            [STATE_QUEST_WALLACE_ARMY_BEFORE_STAN_F] =
            {
                .name = COMPOUND_STRING("Before Stan F"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_F),
                .warpId = WARP_ID_NAVAL_BASE_EXTERIOR_TO_HALAI,
            },
            [STATE_QUEST_WALLACE_ARMY_AFTER_STAN_F] =
            {
                .name = COMPOUND_STRING("After Stan F"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_STAN_F),
                .warpId = WARP_ID_NAVAL_BASE_EXTERIOR_TO_HALAI,
            },
            [STATE_QUEST_WALLACE_ARMY_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_ORIGIN),
                .warpId = 0,
            },
            [STATE_QUEST_WALLACE_ARMY_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_WallaceArmy,
                side_quest_map(MAP_QUEST_WALLACEARMY_ORIGIN),
                .warpId = 0,
            },
        },
    },
    [QUEST_KITCHENVOLUNTEERING] =
    {
        .name = COMPOUND_STRING("Kitchen Volunteering"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Restaurantexpansionbusser needs help gathering food from the basement of Flowers."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Restaurantexpansionbusser is grateful for your help, but will likely need more in the future…"),
        .map = COMPOUND_STRING("Caphe City"),
        .sprite = OBJ_EVENT_GFX_RESTAURANTEXPANSIONBUSSER,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sKitchenVolunteering_Sub,
        .numSubquests = QUEST_KITCHENVOLUNTEERING_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_KITCHENVOLUNTEERING_NOT_STARTED]=
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_STARTED_QUEST]=
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_ITEM_A_COLLECTED]=
            {
                .name = COMPOUND_STRING("Item A Collected"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_ITEM_B_COLLECTED]=
            {
                .name = COMPOUND_STRING("Item B Collected"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_ITEM_C_COLLECTED]=
            {
                .name = COMPOUND_STRING("Item C Collected"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_ITEM_D_COLLECTED]=
            {
                .name = COMPOUND_STRING("Item D Collected"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_ITEM_E_COLLECTED]=
            {
                .name = COMPOUND_STRING("Item E Collected"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_REWARD]=
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_COMPLETE]=
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_RESET_DAY]=
            {
                .name = COMPOUND_STRING("Reset Day"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_START_DAILY]=
            {
                .name = COMPOUND_STRING("Start Daily"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
            [STATE_QUEST_KITCHENVOLUNTEERING_FINISH_DAILY]=
            {
                .name = COMPOUND_STRING("Finish Daily"),
                .setupFunc = DebugQuest_KitchenVolunteering,
                side_quest_map(MAP_QUEST_RESTAURANTEXPANSION2_FLOWERS),
                .warpId = 1,
            },
        },
    },
    [QUEST_ARTISANBALLS1] =
    {
        .name = gText_Quest_ArtisanBalls1_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_ArtisanBalls1_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_ArtisanBalls1_DoneDesc,
        .map = gText_Quest_ArtisanBalls1_Map,
        .sprite = OBJ_EVENT_GFX_CYCLING_TRIATHLETE_F,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sArtisanBalls_Sub,
        .numSubquests = QUEST_ARTISANBALLS_SUB_COUNT
    },
    [QUEST_ARTISANBALLS2] =
    {
        .name = gText_Quest_ArtisanBalls2_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_ArtisanBalls2_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_ArtisanBalls2_DoneDesc,
        .map = gText_Quest_ArtisanBalls2_Map,
        .sprite = OBJ_EVENT_GFX_CYCLING_TRIATHLETE_F,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sArtisanBalls2_Sub,
        .numSubquests = QUEST_ARTISANBALLS2_SUB_COUNT
    },
    [QUEST_ARTISANBALLS3] =
    {
        .name = gText_Quest_ArtisanBalls3_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_ArtisanBalls3_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_ArtisanBalls3_DoneDesc,
        .map = gText_Quest_ArtisanBalls3_Map,
        .sprite = OBJ_EVENT_GFX_CYCLING_TRIATHLETE_F,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_MUTUALAIDFUND] =
    {
        .name = gText_Quest_Mutualaidfund_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_Mutualaidfund_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_Mutualaidfund_DoneDesc,
        .map = gText_Quest_Mutualaidfund_Map,
        .sprite = OBJ_EVENT_GFX_FAT_MAN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_LASTMUSICVENUEINRESIDO] =
    {
        .name = gText_Quest_LastMusicVenueInResido_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_LastMusicVenueInResido_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_LastMusicVenueInResido_DoneDesc,
        .map = gText_Quest_LastMusicVenueInResido_Map,
        .sprite = OBJ_EVENT_GFX_YOUNGSTER,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_GARDENCLEANUP] =
    {
        .name = gText_Quest_GardenCleanup_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_GardenCleanup_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_GardenCleanup_DoneDesc,
        .map = gText_Quest_GardenCleanup_Map,
        .sprite = OBJ_EVENT_GFX_SCHOOL_KID_M,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_BUTONLYINMYBACKYARD] =
    {
        .name = gText_Quest_ButOnlyInMyBackyard_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_ButOnlyInMyBackyard_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_ButOnlyInMyBackyard_DoneDesc,
        .map = gText_Quest_ButOnlyInMyBackyard_Map,
        .sprite = OBJ_EVENT_GFX_WOMAN_3,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_NEIGHBORHOODCLEANUP] =
    {
        .name = gText_Quest_NeighborhoodCleanUp_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_NeighborhoodCleanUp_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_NeighborhoodCleanUp_DoneDesc,
        .map = gText_Quest_NeighborhoodCleanUp_Map,
        .sprite = OBJ_EVENT_GFX_POKEFAN_M,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sNeighborhoodCleanUp_Sub,
        .numSubquests = QUEST_NEIGHBORHOODCLEANUP_SUB_COUNT
    },
    [QUEST_NEIGHBORHOODCLEANUP2] =
    {
        .name = gText_Quest_NeighborhoodCleanUp2_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_NeighborhoodCleanUp2_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_NeighborhoodCleanUp2_DoneDesc,
        .map = gText_Quest_NeighborhoodCleanUp2_Map,
        .sprite = OBJ_EVENT_GFX_POKEFAN_M,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sNeighborhoodCleanUp2_Sub,
        .numSubquests = QUEST_NEIGHBORHOODCLEANUP2_SUB_COUNT
    },
    [QUEST_NEIGHBORHOODCLEANUP3] =
    {
        .name = gText_Quest_NeighborhoodCleanUp3_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_NeighborhoodCleanUp3_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_NeighborhoodCleanUp3_DoneDesc,
        .map = gText_Quest_NeighborhoodCleanUp3_Map,
        .sprite = OBJ_EVENT_GFX_POKEFAN_M,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sNeighborhoodCleanUp3_Sub,
        .numSubquests = QUEST_NEIGHBORHOODCLEANUP3_SUB_COUNT
    },
    [QUEST_ROCKCOLLECTOR] =
    {
        .name = COMPOUND_STRING("Rock Collector"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Use the {STR_VAR_1} to find a {STR_VAR_2}. Give them to Trolleyworker help keep the promotion going!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Trolleyworker lets you keep the {STR_VAR_1}. How many different items can be dug up?"),
        .descFunc = GetQuestDesc_RockCollector,
        .map = gText_CapheCity,
        .sprite = ITEM_QUEST_ROCKCOLLECTOR_KIT,
        .spritetype = QUEST_SPRITE_TYPE_ITEM,
        .subquests = sRockCollector_Sub,
        .numSubquests = QUEST_ROCKCOLLECTOR_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_ROCKCOLLECTOR_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_RockCollector,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_ROCKCOLLECTOR_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_RockCollector,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_ROCKCOLLECTOR_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_RockCollector,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
            [STATE_QUEST_ROCKCOLLECTOR_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_RockCollector,
                side_quest_map(MAP_QUEST_BETWEENASTONEANDAHARDPLACE),
                .warpId = 0,
            },
        },
    },
    [QUEST_HANG20] =
    {
        .name = COMPOUND_STRING("Hang 20"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Pua wants to make sure you’re comfortable with the tougher Pokémon around {STR_VAR_1} waters. Talk to Pua and defeat {STR_VAR_2} wild Pokémon in a row."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Pua taught you how to {STR_VAR_3}, even without a Pokémon. You can travel all over the water now!"),
        .descFunc = GetQuestDesc_Hang20,
        .map = COMPOUND_STRING("Cresalta Vista Beach"),
        .sprite = OBJ_EVENT_GFX_PUA,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_HANG20_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Hang20,
                side_quest_map(MAP_QUEST_HANG20),
                .warpId = WARP_ID_NONE,
                .x = 22,
                .y = 4,
            },
            [STATE_QUEST_HANG20_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_Hang20,
                side_quest_map(MAP_QUEST_HANG20),
                .warpId = WARP_ID_NONE,
                .x = 22,
                .y = 4,
            },
            [STATE_QUEST_HANG20_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Hang20,
                side_quest_map(MAP_QUEST_HANG20),
                .warpId = WARP_ID_NONE,
                .x = 22,
                .y = 4,
            },
            [STATE_QUEST_HANG20_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Hang20,
                side_quest_map(MAP_QUEST_HANG20),
                .warpId = WARP_ID_NONE,
                .x = 22,
                .y = 4,
            },
        },
    },
    [QUEST_ALLTHATGLITTERSMIGHTBEGOLD] =
    {
        .name = gText_Quest_AllThatGlittersMightBeGold_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_AllThatGlittersMightBeGold_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_AllThatGlittersMightBeGold_DoneDesc,
        .map = gText_Quest_AllThatGlittersMightBeGold_Map,
        .sprite = OBJ_EVENT_GFX_FISHERMAN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_HIDDENGROTTOMAPPING] =
    {
        .name = gText_Quest_HiddenGrottoMapping_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_HiddenGrottoMapping_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_HiddenGrottoMapping_DoneDesc,
        .map = gText_Quest_HiddenGrottoMapping_Map,
        .sprite = OBJ_EVENT_GFX_BODEGABURNOUT_SHOPUNIONREP,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sHiddenGrottoMapping_Sub,
        .numSubquests = QUEST_HIDDENGROTTOMAPPING_SUB_COUNT
    },
    [QUEST_ULTRAWORMHOLERESEARCH] =
    {
        .name = gText_Quest_UltraWormholeResearch_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_UltraWormholeResearch_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_UltraWormholeResearch_DoneDesc,
        .map = gText_Quest_UltraWormholeResearch_Map,
        .sprite = OBJ_EVENT_GFX_OLD_MAN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sUltraWormholeResearch_Sub,
        .numSubquests = QUEST_ULTRAWORMHOLERESEARCH_SUB_COUNT
    },
    [QUEST_IBELIEVEICANFLY] =
    {
        .name = gText_Quest_IBelieveICanFly_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_IBelieveICanFly_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_IBelieveICanFly_DoneDesc,
        .map = gText_Quest_IBelieveICanFly_Map,
        .sprite = OBJ_EVENT_GFX_BEAUTY,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_WILDFIRERISK] =
    {
        .name = COMPOUND_STRING("Wildfire Risk"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Help keep wildfires under control by cleaning up the brush across the region."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You helped tame some of the brush and got the {STR_VAR_1}. Is this the best way to prevent fires…?"),
        .map = COMPOUND_STRING("Qiu Village"),
        .sprite = OBJ_EVENT_GFX_QUEST_WILDFIRERISKWORKER,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sWildfireRisk_Sub,
        .numSubquests = QUEST_WILDFIRERISK_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_WILDFIRERISK_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not_Started"),
                .setupFunc = DebugQuest_Wildfirerisk,
                side_quest_map(MAP_QUEST_WILDFIRERISK_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 15,
            },
            [STATE_QUEST_WILDFIRERISK_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started_Quest"),
                .setupFunc = DebugQuest_Wildfirerisk,
                side_quest_map(MAP_QUEST_WILDFIRERISK_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 15,
            },
            [STATE_QUEST_WILDFIRERISK_CUT_HALERBA_BRUSH] =
            {
                .name = COMPOUND_STRING("Cut Halerba Brush"),
                .setupFunc = DebugQuest_Wildfirerisk,
                side_quest_map(MAP_HALERBA_WILDS),
                .warpId = WARP_ID_NONE,
                .x = 5,
                .y = 9,
            },
            [STATE_QUEST_WILDFIRERISK_CUT_NAVAL_BASE_BRUSH] =
            {
                .name = COMPOUND_STRING("Cut Naval Base Brush"),
                .setupFunc = DebugQuest_Wildfirerisk,
                side_quest_map(MAP_NAVAL_BASE_EXTERIOR),
                .warpId = WARP_ID_NONE,
                .x = 2,
                .y = 2,
            },
            [STATE_QUEST_WILDFIRERISK_CUT_ROUTE3_BRUSH] =
            {
                .name = COMPOUND_STRING("Cut Route3 Brush"),
                .setupFunc = DebugQuest_Wildfirerisk,
                side_quest_map(MAP_ROUTE3),
                .warpId = WARP_ID_NONE,
                .x = 18,
                .y = 17,
            },
            [STATE_QUEST_WILDFIRERISK_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Wildfirerisk,
                side_quest_map(MAP_QUEST_WILDFIRERISK_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 15,
            },
            [STATE_QUEST_WILDFIRERISK_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Wildfirerisk,
                side_quest_map(MAP_QUEST_WILDFIRERISK_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 15,
            },
        },
    },
    [QUEST_THEBOYWHOCRIESWITHWOLVES] =
    {
        .name = COMPOUND_STRING("The Boy Who Cries With Wolves"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Help Boywhocriesdoctor get their items that were thrown in the golf course!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Boywhocriesdoctor got his things back, access to the golf course was useful after all."),
        .map = COMPOUND_STRING("Wajabi Lake"),
        .sprite = OBJ_EVENT_GFX_THEBOYWHOCRIESWITHWOLVES_DOCTOR,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sTheBoyWhoCriesWithWolves_Sub,
        .numSubquests = QUEST_THEBOYWHOCRIESWITHWOLVES_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_BoyWhoCriesWithWolves,
                side_quest_map(MAP_QUEST_THEBOYWHOCRIESWITHWOLVES),
                .warpId = 0,
            },
            [STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_BoyWhoCriesWithWolves,
                side_quest_map(MAP_QUEST_THEBOYWHOCRIESWITHWOLVES),
                .warpId = 0,
            },
            [STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_FOUND_FIRSTAIDKIT] =
            {
                .name = COMPOUND_STRING("Found First Aid Kit"),
                .setupFunc = DebugQuest_BoyWhoCriesWithWolves,
                side_quest_map(MAP_QUEST_THEBOYWHOCRIESWITHWOLVES),
                .warpId = 0,
            },
            [STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_GAVE_FIRSTAIDKIT] =
            {
                .name = COMPOUND_STRING("Gave First Aid Kit"),
                .setupFunc = DebugQuest_BoyWhoCriesWithWolves,
                side_quest_map(MAP_QUEST_THEBOYWHOCRIESWITHWOLVES),
                .warpId = 0,
            },
            [STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_FOUND_CELLPHONE] =
            {
                .name = COMPOUND_STRING("Found Cellphone"),
                .setupFunc = DebugQuest_BoyWhoCriesWithWolves,
                side_quest_map(MAP_QUEST_THEBOYWHOCRIESWITHWOLVES),
                .warpId = 0,
            },
            [STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_GAVE_CELLPHONE] =
            {
                .name = COMPOUND_STRING("Gave Cellphone"),
                .setupFunc = DebugQuest_BoyWhoCriesWithWolves,
                side_quest_map(MAP_QUEST_THEBOYWHOCRIESWITHWOLVES),
                .warpId = 0,
            },
            [STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_FOUND_JEANS] =
            {
                .name = COMPOUND_STRING("Found Jeans"),
                .setupFunc = DebugQuest_BoyWhoCriesWithWolves,
                side_quest_map(MAP_QUEST_THEBOYWHOCRIESWITHWOLVES),
                .warpId = 0,
            },
            [STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_GAVE_JEANS] =
            {
                .name = COMPOUND_STRING("Gave Jeans"),
                .setupFunc = DebugQuest_BoyWhoCriesWithWolves,
                side_quest_map(MAP_QUEST_THEBOYWHOCRIESWITHWOLVES),
                .warpId = 0,
            },
            [STATE_QUEST_THEBOYWHOCRIESWITHWOLVES_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_BoyWhoCriesWithWolves,
                side_quest_map(MAP_QUEST_THEBOYWHOCRIESWITHWOLVES),
                .warpId = 0,
            },
        },
    },
    [QUEST_TAXICABTURNAROUND] =
    {
        .name = gText_Quest_Taxicabturnaround_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_Taxicabturnaround_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_Taxicabturnaround_DoneDesc,
        .map = gText_Quest_Taxicabturnaround_Map,
        .sprite = OBJ_EVENT_GFX_TRUCK,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sTaxicabturnaround_Sub,
        .numSubquests = QUEST_TAXICABTURNAROUND_SUB_COUNT
    },
    [QUEST_PERSUASIVEPASSENGER] =
    {
        .name = gText_Quest_PersuasivePassenger_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_PersuasivePassenger_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_PersuasivePassenger_DoneDesc,
        .map = gText_Quest_PersuasivePassenger_Map,
        .sprite = OBJ_EVENT_GFX_GIRL_3,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sPersuasivePassenger_Sub,
        .numSubquests = QUEST_PERSUASIVEPASSENGER_SUB_COUNT
    },
    [QUEST_BODEGABURNOUT] =
    {
        .name = COMPOUND_STRING("Bodega Burnout"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Meet Shopunionrep at the Mart Union HQ, and then help make deliveries or find lost delivery workers."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You were able to help all the Poké Marts in the region!"),
        .descFunc = GetQuestDesc_BodegaBurnout,
        .map = gText_CresaltaVista,
        .sprite = OBJ_EVENT_GFX_TWIN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sBodegaBurnout_Sub,
        .numSubquests = QUEST_BODEGABURNOUT_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_BODEGABURNOUT_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_ARANTRAZ_MESS_HALL),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_ARANTRAZ_MESS_HALL),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_TALKED_TO_SHOPUNIONREP] =
            {
                .name = COMPOUND_STRING("Talked To Shopunionrep"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_CRESALTA_VISTA_SHOP_UNION),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CAPHE_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Caphe Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_CAPHE_CITY_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CAPHE_COMPLETE] =
            {
                .name = COMPOUND_STRING("Caphe Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CAPHE),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_QIU_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Qiu Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QIU_VILLAGE_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_QIU_TRAINER_BATTLED] =
            {
                .name = COMPOUND_STRING("Qiu Trainer Battled"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_QIU),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_QIU_COMPLETE] =
            {
                .name = COMPOUND_STRING("Qiu Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_QIU),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALAI_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Halai Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_HALAI_ISLAND_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALAI_TRAINER_BATTLED] =
            {
                .name = COMPOUND_STRING("Halai Trainer Battled"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALAI),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALAI_COMPLETE] =
            {
                .name = COMPOUND_STRING("Halai Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALAI),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_OROLAND_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Oroland Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_OROLAND_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_OROLAND_COMPLETE] =
            {
                .name = COMPOUND_STRING("Oroland Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_OROLAND),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_TORA_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Tora Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_TORA_TOWN_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_TORA_COMPLETE] =
            {
                .name = COMPOUND_STRING("Tora Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_TORA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALERBA_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Halerba Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_HALERBA_CITY_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALERBA_COMPLETE] =
            {
                .name = COMPOUND_STRING("Halerba Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HALERBA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CRESALTA_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Cresalta Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_CRESALTA_VISTA_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CRESALTA_COMPLETE] =
            {
                .name = COMPOUND_STRING("Cresalta Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_CRESALTA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_IRISINA_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Irisina Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_IRISINA_TOWN_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_IRISINA_TRAINER_BATTLED] =
            {
                .name = COMPOUND_STRING("Irisina Trainer Battled"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_IRISINA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_IRISINA_COMPLETE] =
            {
                .name = COMPOUND_STRING("Irisina Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_IRISINA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HODOU_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Hodou Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_HODOU_CITY_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HODOU_TRAINER_BATTLED] =
            {
                .name = COMPOUND_STRING("Hodou Trainer Battled"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HODOU),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HODOU_COMPLETE] =
            {
                .name = COMPOUND_STRING("Hodou Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_HODOU),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_ZENZU_ITEM_GIVEN] =
            {
                .name = COMPOUND_STRING("Zenzu Item Given"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_ZENZU_ISLAND_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_ZENZU_TRAINER_BATTLED] =
            {
                .name = COMPOUND_STRING("Zenzu Trainer Battled"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_ZENZU),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_DELIVERY_TARGET_ZENZU_COMPLETE] =
            {
                .name = COMPOUND_STRING("Zenzu Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_DELIVERY_TARGET_ZENZU),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_CUCONU_COMPLETE] =
            {
                .name = COMPOUND_STRING("Rescue Target Cuconu Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_CUCONU),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_GLAVEZ_COMPLETE] =
            {
                .name = COMPOUND_STRING("Rescue Target Glavez Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_GLAVEZ),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_PERLACIA_COMPLETE] =
            {
                .name = COMPOUND_STRING("Rescue Target Perlacia Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_PERLACIA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_PETAROSA_TRAINER_BATTLED] =
            {
                .name = COMPOUND_STRING("Rescue Target Petarosa Trainer Battled"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_PETAROSA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_PETAROSA_COMPLETE] =
            {
                .name = COMPOUND_STRING("Rescue Target Petarosa Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_PETAROSA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_ESPULEE_TRAINER_BATTLED] =
            {
                .name = COMPOUND_STRING("Rescue Target Espulee Trainer Battled"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_ESPULEE),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_ESPULEE_COMPLETE] =
            {
                .name = COMPOUND_STRING("Rescue Target Espulee Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_ESPULEE),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_TIRABUDIN_COMPLETE] =
            {
                .name = COMPOUND_STRING("Rescue Target Tirabudin Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_TIRABUDIN),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_CHASILLA_TRAINER_BATTLED] =
            {
                .name = COMPOUND_STRING("Rescue Target Chasilla Trainer Battled"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_CHASILLA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_CHASILLA_COMPLETE] =
            {
                .name = COMPOUND_STRING("Rescue Target Chasilla Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_CHASILLA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_MERMEREZA_TRAINER_BATTLED] =
            {
                .name = COMPOUND_STRING("Rescue Target Mermereza Trainer Battled"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_MERMEREZA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_MERMEREZA_COMPLETE] =
            {
                .name = COMPOUND_STRING("Rescue Target Mermereza Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_MERMEREZA),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_RESCUE_TARGET_CURENO_COMPLETE] =
            {
                .name = COMPOUND_STRING("Rescue Target Cureno Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_QUEST_BODEGABURNOUT_RESCUE_TARGET_CURENO),
                .warpId = WARP_ID_NONE,
                .x = 7,
                .y = 21,
            },
            [STATE_QUEST_BODEGABURNOUT_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_CURENO_PORT_POKEMON_CENTER_1F),
                .warpId = 0,
            },
            [STATE_QUEST_BODEGABURNOUT_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_BodegaBurnout,
                side_quest_map(MAP_CURENO_PORT_POKEMON_CENTER_1F),
                .warpId = 0,
            },
        },
    },
    [QUEST_WAREHOUSEWARFARE] =
    {
        .name = gText_Quest_WarehouseWarfare_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_WarehouseWarfare_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_WarehouseWarfare_DoneDesc,
        .map = gText_Quest_WarehouseWarfare_Map,
        .sprite = OBJ_EVENT_GFX_GENTLEMAN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sWarehouseWarfare_Sub,
        .numSubquests = QUEST_WAREHOUSEWARFARE_SUB_COUNT
    },
    [QUEST_REDOMUGGING] =
    {
        .name = gText_Quest_RedoMugging_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_RedoMugging_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_RedoMugging_DoneDesc,
        .map = gText_Quest_RedoMugging_Map,
        .sprite = OBJ_EVENT_GFX_HIKER,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_DEXCOMPLETION] =
    {
        .name = COMPOUND_STRING("Dex Completion"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_NURSE,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_SKILLLIBRARY] =
    {
        .name = gText_Quest_Skilllibrary_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_Skilllibrary_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_Skilllibrary_DoneDesc,
        .map = gText_Quest_Skilllibrary_Map,
        .sprite = OBJ_EVENT_GFX_NURSE,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_HUNKYJESUS] =
    {
        .name = gText_Quest_Hunkyjesus_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_Hunkyjesus_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_Hunkyjesus_DoneDesc,
        .map = gText_Quest_Hunkyjesus_Map,
        .sprite = OBJ_EVENT_GFX_SCHOOL_KID_M,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_WHIRLPOOLFERRY] =
    {
        .name = gText_Quest_Whirlpool_Name,
        .desc[FLAG_GET_ACTIVE] = gText_Quest_Whirlpool_Desc,
        .desc[FLAG_GET_COMPLETED] = gText_Quest_Whirlpool_DoneDesc,
        .map = gText_Quest_Whirlpool_Map,
        .sprite = OBJ_EVENT_GFX_YOUNGSTER,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0
    },
    [QUEST_TEACHATRAINERTOFISH] =
    {
        .name = COMPOUND_STRING("Teach A Trainer To Fish"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Learn about The Perfect Cast from the fisherfolk around {STR_VAR_1}, and land a Shiny Pokémon!"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You helped TeachtrainerfishA relive the glory days by telling him about a Shiny {STR_VAR_2}."),
        .descFunc = GetQuestDesc_Teachatrainertofish,
        .map = COMPOUND_STRING("Lake Wajabi"),
        .sprite = OBJ_EVENT_GFX_QUEST_TEACHATRAINERTOFISHA,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_TEACHATRAINERTOFISH_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Teachatrainertofish,
                side_quest_map(MAP_QUEST_TEACHATRAINERTOFISH_ORIGIN),
                .warpId = 0,
            },
            [STATE_QUEST_TEACHATRAINERTOFISH_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_Teachatrainertofish,
                side_quest_map(MAP_QUEST_TEACHATRAINERTOFISH_ORIGIN),
                .warpId = 0,
            },
            [STATE_QUEST_TEACHATRAINERTOFISH_STILL_HUNTING] =
            {
                .name = COMPOUND_STRING("Still Hunting"),
                .setupFunc = DebugQuest_Teachatrainertofish,
                side_quest_map(MAP_QUEST_TEACHATRAINERTOFISH),
                .warpId = WARP_ID_NONE,
                .x = 14,
                .y = 31,
            },
            [STATE_QUEST_TEACHATRAINERTOFISH_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Teachatrainertofish,
                side_quest_map(MAP_QUEST_TEACHATRAINERTOFISH),
                .warpId = WARP_ID_NONE,
                .x = 14,
                .y = 31,
            },
            [STATE_QUEST_TEACHATRAINERTOFISH_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Teachatrainertofish,
                side_quest_map(MAP_QUEST_TEACHATRAINERTOFISH),
                .warpId = WARP_ID_NONE,
                .x = 14,
                .y = 31,
            },
        },
    },
    [QUEST_NERIENEQUEST2] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_ECOSYSTEMIMPACTSTUDY] =
    {
        .name = COMPOUND_STRING("Ecosystem Impact Study"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_REWARD] = COMPOUND_STRING(""),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You stopped the lost {STR_VAR_3} from disrupting the ecosystem of eastern Resido."),
        .descFunc = GetQuestDesc_EcosystemImpactStudy,
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_DIMU,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sEcosystemImpactStudy_Sub,
        .numSubquests = QUEST_ECOSYSTEMIMPACTSTUDY_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_ORIGIN),
                .warpId = WARP_ID_HALERBA_CITY_TO_GYM,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_ORIGIN),
                .warpId = WARP_ID_HALERBA_CITY_TO_GYM,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_CLEARED_1] =
            {
                .name = COMPOUND_STRING("Trash Cleared 1"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_A),
                .x = 19,
                .y = 44,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_CLEARED_2] =
            {
                .name = COMPOUND_STRING("Trash Cleared 2"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_A),
                .x = 19,
                .y = 44,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_TRASH_CLEARED_3] =
            {
                .name = COMPOUND_STRING("Trash Cleared 3"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_B1),
                .x = 64,
                .y = 12,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW_GIVEN_BEFORE] =
            {
                .name = COMPOUND_STRING("Scarecrow Given Before"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_B3),
                .warpId = WARP_ID_SCARECROWMAKER_HOUSE_TO_ROUTE_99_LEFT,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW_GIVEN_AFTER] =
            {
                .name = COMPOUND_STRING("Scarecrow Given After"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_B3),
                .warpId = WARP_ID_SCARECROWMAKER_HOUSE_TO_ROUTE_99_LEFT,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW_PLANT_BEFORE] =
            {
                .name = COMPOUND_STRING("Scarecrow Plant Before"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_B2),
                .x = 8,
                .y = 37,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_SCARECROW_PLANT_AFTER] =
            {
                .name = COMPOUND_STRING("Scarecrow Plant After"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_B2),
                .x = 8,
                .y = 37,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_INTERACT_BEFORE] =
            {
                .name = COMPOUND_STRING("Pet Interact Before"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_C1),
                .warpId = WARP_ID_HODOU_TO_CENTER,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_INTERACT_ONCE] =
            {
                .name = COMPOUND_STRING("Pet Interact Once"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_C2),
                .x = 9,
                .y = 94,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_INTERACT_TWICE] =
            {
                .name = COMPOUND_STRING("Pet Interact Twice"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_C2),
                .x = 12,
                .y = 81,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_INTERACT_THRICE] =
            {
                .name = COMPOUND_STRING("Pet Interact Thrice"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_C2),
                .x = 13,
                .y = 42,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_BATTLE_BEFORE] =
            {
                .name = COMPOUND_STRING("Pet Battle Before"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_C2),
                .x = 5,
                .y = 24,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_PET_BATTLE_AFTER] =
            {
                .name = COMPOUND_STRING("Pet Battle After"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_C2),
                .x = 9,
                .y = 4,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_ORIGIN),
                .warpId = WARP_ID_HALERBA_CITY_TO_GYM,
            },
            [STATE_QUEST_ECOSYSTEMIMPACTSTUDY_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_EcosystemImpactStudy,
                side_quest_map(MAP_QUEST_ECOSYSTEMIMPACTSTUDY_ORIGIN),
                .warpId = WARP_ID_HALERBA_CITY_TO_GYM,
            },
        },
    },
    [QUEST_POISONEDLAKEINVESTIGATION] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_FRANCHISEDRAG] =
    {
        .name = COMPOUND_STRING("Franchise Drag"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Help Sterling do market research on their drag performances."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Sterling has the data that Sharprise wants, but is unsure how the shows will turn out..."),
        .map = COMPOUND_STRING("Glavez Hill"),
        .sprite = OBJ_EVENT_GFX_STERLING,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sFranchiseDrag_Sub,
        .numSubquests = QUEST_FRANCHISEDRAG_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_FRANCHISEDRAG_NOT_STARTED]  =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_ORIGIN),
                .warpId = WARP_ID_GLAVEZ_HILL_TO_GLAVEZ_HEIGHTS,
            },
            [STATE_QUEST_FRANCHISEDRAG_STARTED]  =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_ORIGIN),
                .warpId = WARP_ID_GLAVEZ_HILL_TO_GLAVEZ_HEIGHTS,
            },
            [STATE_QUEST_FRANCHISEDRAG_BEFORE_FRANCHISEDRAGMANA]  =
            {
                .name = COMPOUND_STRING("Before A"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_A),
                .warpId = WARP_ID_HEAR_GRIND_GANG_HOUSE_TO_CURENO_PORT_RIGHT,
            },
            [STATE_QUEST_FRANCHISEDRAG_AFTER_FRANCHISEDRAGMANA]  =
            {
                .name = COMPOUND_STRING("After A"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_A),
                .warpId = WARP_ID_HEAR_GRIND_GANG_HOUSE_TO_CURENO_PORT_RIGHT,
            },
            [STATE_QUEST_FRANCHISEDRAG_BEFORE_FRANCHISEDRAGMANB]  =
            {
                .name = COMPOUND_STRING("Before B"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_B),
                .warpId = WARP_ID_IRISINA_GYM_TO_TOWN_RIGHT,
            },
            [STATE_QUEST_FRANCHISEDRAG_AFTER_FRANCHISEDRAGMANB]  =
            {
                .name = COMPOUND_STRING("After B"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_B),
                .warpId = WARP_ID_IRISINA_GYM_TO_TOWN_RIGHT,
            },
            [STATE_QUEST_FRANCHISEDRAG_BEFORE_FRANCHISEDRAGMANC]  =
            {
                .name = COMPOUND_STRING("Before C"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_C),
                .warpId = WARP_ID_HALERBA_RESEARCH_TO_HALERBA_CITY_RIGHT,
            },
            [STATE_QUEST_FRANCHISEDRAG_AFTER_FRANCHISEDRAGMANC]  =
            {
                .name = COMPOUND_STRING("After C"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_C),
                .warpId = WARP_ID_HALERBA_RESEARCH_TO_HALERBA_CITY_RIGHT,
            },
            [STATE_QUEST_FRANCHISEDRAG_BEFORE_FRANCHISEDRAGMAND]  =
            {
                .name = COMPOUND_STRING("Before D"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_D),
                .warpId = WARP_ID_ARTIST_HOUSE_TO_ESPULEE_OUTSKIRTS_RIGHT,
            },
            [STATE_QUEST_FRANCHISEDRAG_AFTER_FRANCHISEDRAGMAND]  =
            {
                .name = COMPOUND_STRING("After D"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_D),
                .warpId = WARP_ID_ARTIST_HOUSE_TO_ESPULEE_OUTSKIRTS_RIGHT,
            },
            [STATE_QUEST_FRANCHISEDRAG_REWARD]  =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_ORIGIN),
                .warpId = WARP_ID_GLAVEZ_HILL_TO_GLAVEZ_HEIGHTS,
            },
            [STATE_QUEST_FRANCHISEDRAG_COMPLETE]  =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_FranchiseDrag,
                side_quest_map(MAP_QUEST_FRANCHISEDRAG_ORIGIN),
                .warpId = WARP_ID_GLAVEZ_HILL_TO_GLAVEZ_HEIGHTS,
            },
        },
    },
    [QUEST_POPUPEVENT] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_DIGGINGUPADAORASDIRT] =
    {
        .name = COMPOUND_STRING("Digging Up Adaora's Dirt"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Digginginvesttigator wants to know more about Adaora."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Digginginvesttigator didn’t find any worthwhile leads - maybe Adaora is just a stand up person."),
        .map = gText_CurenoPort,
        .sprite = OBJ_EVENT_GFX_DIGGINGINVESTIGATOR,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sDiggingUpAdaorasDirt_Sub,
        .numSubquests = QUEST_DIGGINGUPADAORASDIRT_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_DIGGINGUPADAORASDIRT_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Diggingupadaorasdirt,
                side_quest_map(MAP_CURENO_PORT),
                .x = 2,
                .y = 15,
            },
            [STATE_QUEST_DIGGINGUPADAORASDIRT_STARTED_QUEST] =
            {
                .name = COMPOUND_STRING("Started Quest"),
                .setupFunc = DebugQuest_Diggingupadaorasdirt,
                side_quest_map(MAP_CURENO_PORT),
                .x = 2,
                .y = 15,
            },
            [STATE_QUEST_DIGGINGUPADAORASDIRT_SPOKEN_INFLUENCE] =
            {
                .name = COMPOUND_STRING("Spoken Influence"),
                .setupFunc = DebugQuest_Diggingupadaorasdirt,
                side_quest_map(MAP_QUEST_DIGGINGUPADAORASDIRT_INFLUENCE),
                .x = 12,
                .y = 9,
            },
            [STATE_QUEST_DIGGINGUPADAORASDIRT_SPOKEN_LEADERSHIP] =
            {
                .name = COMPOUND_STRING("Spoken Leadership"),
                .setupFunc = DebugQuest_Diggingupadaorasdirt,
                side_quest_map(MAP_QUEST_DIGGINGUPADAORASDIRT_LEADERSHIP),
                .x = 13,
                .y = 14,
            },
            [STATE_QUEST_DIGGINGUPADAORASDIRT_SPOKEN_GROWING_UP] =
            {
                .name = COMPOUND_STRING("Spoken Growing Up"),
                .setupFunc = DebugQuest_Diggingupadaorasdirt,
                side_quest_map(MAP_QUEST_DIGGINGUPADAORASDIRT_GROWING_UP),
                .warpId = WARP_ID_QIU_VILLAGE_APARTMENT_2F_TO_1F,
            },
            [STATE_QUEST_DIGGINGUPADAORASDIRT_SPOKEN_KEIYING] =
            {
                .name = COMPOUND_STRING("Spoken Keiying"),
                .setupFunc = DebugQuest_Diggingupadaorasdirt,
                side_quest_map(MAP_QUEST_DIGGINGUPADAORASDIRT_KEIYING),
                .warpId = WARP_ID_HODOU_GYM_TO_HODOU_CITY_LEFT,
            },
            [STATE_QUEST_DIGGINGUPADAORASDIRT_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Diggingupadaorasdirt,
                side_quest_map(MAP_CURENO_PORT),
                .x = 2,
                .y = 15,
            },
            [STATE_QUEST_DIGGINGUPADAORASDIRT_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Diggingupadaorasdirt,
                side_quest_map(MAP_CURENO_PORT),
                .x = 2,
                .y = 15,
            },
        },
    },
    [QUEST_FREETHEINNOCENT] =
    {
        .name = COMPOUND_STRING("Free The Innocent"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Talk to all the members of the hiking club to prove FindtheguiltyvictimB’s innocence."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("You proved that FindtheguiltyvictimB is innocent."),
        .descFunc = GetQuestDesc_Freetheinnocent,
        .map = gText_Arantraz,
        .sprite = OBJ_EVENT_GFX_FINDTHEGUILTYVICTIMB,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = sFreeTheInnocent_Sub,
        .numSubquests = QUEST_FREETHEINNOCENT_SUB_COUNT,
        .states =
        {
            [STATE_QUEST_FREETHEINNOCENT_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not Started"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 19,
                .y = 10,
            },
            [STATE_QUEST_FREETHEINNOCENT_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 19,
                .y = 10,
            },
            [STATE_QUEST_FREETHEINNOCENTHIKERC_BEFORE] =
            {
                .name = COMPOUND_STRING("Freetheinnocenthikerc Before"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_HIKERC),
                .warpId = WARP_ID_NONE,
                .x = 43,
                .y = 38,
            },
            [STATE_QUEST_FREETHEINNOCENTHIKERC_AFTER] =
            {
                .name = COMPOUND_STRING("Freetheinnocenthikerc After"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_HIKERC),
                .warpId = WARP_ID_NONE,
                .x = 43,
                .y = 38,
            },
            [STATE_QUEST_FREETHEINNOCENTHIKERD_BEFORE] =
            {
                .name = COMPOUND_STRING("Freetheinnocenthikerd Before"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_HIKERD),
                .warpId = WARP_ID_NONE,
                .x = 17,
                .y = 9,
            },
            [STATE_QUEST_FREETHEINNOCENTHIKERD_AFTER] =
            {
                .name = COMPOUND_STRING("Freetheinnocenthikerd After"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_HIKERD),
                .warpId = WARP_ID_NONE,
                .x = 17,
                .y = 9,
            },
            [STATE_QUEST_FREETHEINNOCENTHIKERF_BEFORE] =
            {
                .name = COMPOUND_STRING("Freetheinnocenthikerf Before"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_HIKERF),
                .warpId = WARP_ID_NONE,
                .x = 1,
                .y = 10,
            },
            [STATE_QUEST_FREETHEINNOCENTHIKERF_AFTER] =
            {
                .name = COMPOUND_STRING("Freetheinnocenthikerf After"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_HIKERF),
                .warpId = WARP_ID_NONE,
                .x = 1,
                .y = 10,
            },
            [STATE_QUEST_FREETHEINNOCENTHIKERG_BEFORE] =
            {
                .name = COMPOUND_STRING("Freetheinnocenthikerg Before"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_HIKERG),
                .warpId = WARP_ID_NONE,
                .x = 27,
                .y = 4,
            },
            [STATE_QUEST_FREETHEINNOCENTHIKERG_AFTER] =
            {
                .name = COMPOUND_STRING("Freetheinnocenthikerg After"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_HIKERG),
                .warpId = WARP_ID_NONE,
                .x = 27,
                .y = 4,
            },
            [STATE_QUEST_FREETHEINNOCENTPLANTH_BEFORE] =
            {
                .name = COMPOUND_STRING("Findtheguilityplanth Before"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_PLANTH),
                .warpId = WARP_ID_NONE,
                .x = 27,
                .y = 42,
            },
            [STATE_QUEST_FREETHEINNOCENTPLANTH_AFTER] =
            {
                .name = COMPOUND_STRING("Findtheguilityplanth After"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_PLANTH),
                .warpId = WARP_ID_NONE,
                .x = 27,
                .y = 42,
            },
            [STATE_QUEST_FREETHEINNOCENT_TRASH_BEFORE] =
            {
                .name = COMPOUND_STRING("Trash Before"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_TRASH),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 8,
            },
            [STATE_QUEST_FREETHEINNOCENT_TRASH_AFTER] =
            {
                .name = COMPOUND_STRING("Trash After"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_TRASH),
                .warpId = WARP_ID_NONE,
                .x = 6,
                .y = 8,
            },
            [STATE_QUEST_FREETHEINNOCENT_SHOPKEEPER_BEFORE] =
            {
                .name = COMPOUND_STRING("Shopkeeper Before"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_BOBA),
                .warpId = 0,
            },
            [STATE_QUEST_FREETHEINNOCENT_SHOPKEEPER_AFTER] =
            {
                .name = COMPOUND_STRING("Shopkeeper After"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_BOBA),
                .warpId = 0,
            },
            [STATE_QUEST_FREETHEINNOCENT_HOST_BEFORE] =
            {
                .name = COMPOUND_STRING("Host Before"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_GYM),
                .warpId = 0,
            },
            [STATE_QUEST_FREETHEINNOCENT_HOST_AFTER] =
            {
                .name = COMPOUND_STRING("Host After"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_GYM),
                .warpId = 0,
            },
            [STATE_QUEST_FREETHEINNOCENT_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 19,
                .y = 10,
            },
            [STATE_QUEST_FREETHEINNOCENT_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Freetheinnocent,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 19,
                .y = 10,
            },
        },
    },
    [QUEST_FINDTHEGUILTY] =
    {
        .name = COMPOUND_STRING("Find The Guilty"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("Figure out who is responsible for the hiking club robbery."),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("Turns out FindtheguiltyplantH was hired to frame FindtheguiltyvictimB, but who?"),
        .map = COMPOUND_STRING("???"),
        .sprite = SPECIES_QUEST_FINDTHEGUILTYPLANTH_ACE,
        .spritetype = QUEST_SPRITE_TYPE_PKMN,
        .subquests = NULL,
        .numSubquests = 0,
        .states =
        {
            [STATE_QUEST_FINDTHEGUILTY_NOT_STARTED] =
            {
                .name = COMPOUND_STRING("Not_Started"),
                .setupFunc = DebugQuest_Findtheguilty,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 18,
                .y = 8,
            },
            [STATE_QUEST_FINDTHEGUILTY_STARTED] =
            {
                .name = COMPOUND_STRING("Started"),
                .setupFunc = DebugQuest_Findtheguilty,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 18,
                .y = 8,
            },
            [STATE_QUEST_FINDTHEGUILTY_BEFORE_BATTLE] =
            {
                .name = COMPOUND_STRING("Before Battle"),
                .setupFunc = DebugQuest_Findtheguilty,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_PLANTH),
                .warpId = WARP_ID_NONE,
                .x = 26,
                .y = 43,
            },
            [STATE_QUEST_FINDTHEGUILTY_AFTER_BATTLE] =
            {
                .name = COMPOUND_STRING("After Battle"),
                .setupFunc = DebugQuest_Findtheguilty,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_PLANTH),
                .warpId = WARP_ID_NONE,
                .x = 26,
                .y = 43,
            },
            [STATE_QUEST_FINDTHEGUILTY_REWARD] =
            {
                .name = COMPOUND_STRING("Reward"),
                .setupFunc = DebugQuest_Findtheguilty,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 18,
                .y = 8,
            },
            [STATE_QUEST_FINDTHEGUILTY_BEFORE_COMPLETE] =
            {
                .name = COMPOUND_STRING("Before Complete"),
                .setupFunc = DebugQuest_Findtheguilty,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 18,
                .y = 8,
            },
            [STATE_QUEST_FINDTHEGUILTY_COMPLETE] =
            {
                .name = COMPOUND_STRING("Complete"),
                .setupFunc = DebugQuest_Findtheguilty,
                side_quest_map(MAP_QUEST_FREETHEINNOCENT_ORIGIN),
                .warpId = WARP_ID_NONE,
                .x = 18,
                .y = 8,
            },
        },
    },
    [QUEST_FLIGHTPATTERNS] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_MUTUALAIDOUTREACH] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_THELEANINGTOWER] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_GF_ROUNDUP] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_GF_CRIM] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_GF_JACKIECAT] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_GF_LITTLESPARROW] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_GF_MM] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_GF_STRIDER] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
    [QUEST_GF_PSF] =
    {
        .name = COMPOUND_STRING("???"),
        .desc[FLAG_GET_ACTIVE] = COMPOUND_STRING("???"),
        .desc[FLAG_GET_COMPLETED] = COMPOUND_STRING("???"),
        .map = COMPOUND_STRING("???"),
        .sprite = OBJ_EVENT_GFX_UNKNOWN,
        .spritetype = QUEST_SPRITE_TYPE_OBJECT,
        .subquests = NULL,
        .numSubquests = 0,
    },
};

////////////////////////END QUEST CUSTOMIZATION////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

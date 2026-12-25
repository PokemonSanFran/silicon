SiliconFrontier_Script_DoGameBoardSequence::
# 3 "data/scripts/silicon_frontier/battle_studio.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 4 "data/scripts/silicon_frontier/battle_studio.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_ARCADE
	goto_if_ne SiliconFrontier_Script_DoGameBoardSequence_2
# 9 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Movement_MoveMCToGameBoard
# 10 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Dialogue_LetsSeeEvent
# 11 "data/scripts/silicon_frontier/battle_studio.pory"
	closemessage
# 12 "data/scripts/silicon_frontier/battle_studio.pory"
	callnative StartArcadeGameBoardFromOverworld
# 13 "data/scripts/silicon_frontier/battle_studio.pory"
	waitstate
# 14 "data/scripts/silicon_frontier/battle_studio.pory"
	goto SiliconFroniter_Script_HandleGameResults
	return

SiliconFrontier_Script_DoGameBoardSequence_2:
	return


SiliconFroniter_Script_HandleGameResults::
# 21 "data/scripts/silicon_frontier/battle_studio.pory"
	callnative BattleArcade_HandleHeldItems
# 22 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Movement_FaceImpact
# 23 "data/scripts/silicon_frontier/battle_studio.pory"
	compare LOCAL_VAR_GAME_BOARD_SUCCESS, TRUE
	goto_if_eq SiliconFroniter_Script_HandleGameResults_2
# 29 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Dialogue_AnnounceNextBattleFailure
SiliconFroniter_Script_HandleGameResults_1:
# 31 "data/scripts/silicon_frontier/battle_studio.pory"
	closemessage
# 32 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Movement_MoveMCToGameBoard
# 33 "data/scripts/silicon_frontier/battle_studio.pory"
	goto_if_eq LOCAL_VAR_GAME_BOARD_EVENT, ARCADE_EVENT_NO_BATTLE, SiliconFrontier_Script_WonBattle
	return

SiliconFroniter_Script_HandleGameResults_2:
# 25 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Dialogue_AnnounceNextBattleSuccess
	goto SiliconFroniter_Script_HandleGameResults_1


SiliconFrontier_BattleStudio_Script_FacePlayerAttendant::
# 39 "data/scripts/silicon_frontier/battle_studio.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 40 "data/scripts/silicon_frontier/battle_studio.pory"
	turnobject LOCALID_ZENZU_ISLAND_GYM_ATTENDANT, DIR_WEST
	return


BattleStudio_Script_DescribeRoulette::
# 45 "data/scripts/silicon_frontier/battle_studio.pory"
	callnative Script_Buffer_GetCursorSpeed
# 46 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Dialogue_DescribeRouletteSpeed
# 48 "data/scripts/silicon_frontier/battle_studio.pory"
	callnative Script_IsCursorRandom
# 49 "data/scripts/silicon_frontier/battle_studio.pory"
	call_if_eq LOCAL_VAR_ROULETTE_DATA, TRUE, BattleStudio_Dialogue_DescribeRouletteRandom
# 51 "data/scripts/silicon_frontier/battle_studio.pory"
	callnative Script_GetBerryItemArcade
# 52 "data/scripts/silicon_frontier/battle_studio.pory"
	buffernumberstring STR_VAR_3, SILICON_FRONTIER_STREAK_LENGTH_BOSS
# 53 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Dialogue_DescribeItemBerry
# 55 "data/scripts/silicon_frontier/battle_studio.pory"
	goto BattleStudio_Script_AskRoulette
	return


BattleStudio_Script_AskRoulette::
# 60 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Dialogue_AskRoulette
# 61 "data/scripts/silicon_frontier/battle_studio.pory"
	goto_if_eq VAR_RESULT, NO, SiliconFrontier_Script_BattleMenu
# 62 "data/scripts/silicon_frontier/battle_studio.pory"
	goto BattleStudio_Script_ShowEventList
	return


BattleStudio_Script_ShowEventList::
# 67 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Dialogue_AskEventList
# 68 "data/scripts/silicon_frontier/battle_studio.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_SHOW_ARCADE_EVENT, BattleStudio_Script_ShowEventList_Text_0, BattleStudio_Script_ShowEventList_Text_1, BattleStudio_Script_ShowEventList_Text_2, BattleStudio_Script_ShowEventList_Text_3, BattleStudio_Script_ShowEventList_Text_4, BattleStudio_Script_ShowEventList_Text_5, BattleStudio_Script_ShowEventList_Text_6, BattleStudio_Script_ShowEventList_Text_7, BattleStudio_Script_ShowEventList_Text_8, BattleStudio_Script_ShowEventList_Text_9, BattleStudio_Script_ShowEventList_Text_10, BattleStudio_Script_ShowEventList_Text_11, BattleStudio_Script_ShowEventList_Text_12, BattleStudio_Script_ShowEventList_Text_13, BattleStudio_Script_ShowEventList_Text_14, BattleStudio_Script_ShowEventList_Text_15, BattleStudio_Script_ShowEventList_Text_16, BattleStudio_Script_ShowEventList_Text_17, BattleStudio_Script_ShowEventList_Text_18, BattleStudio_Script_ShowEventList_Text_19, BattleStudio_Script_ShowEventList_Text_20, BattleStudio_Script_ShowEventList_Text_21, BattleStudio_Script_ShowEventList_Text_22, BattleStudio_Script_ShowEventList_Text_23, BattleStudio_Script_ShowEventList_Text_24, BattleStudio_Script_ShowEventList_Text_25, BattleStudio_Script_ShowEventList_Text_26, BattleStudio_Script_ShowEventList_Text_27, BattleStudio_Script_ShowEventList_Text_28, BattleStudio_Script_ShowEventList_Text_29, BattleStudio_Script_ShowEventList_Text_30, BattleStudio_Script_ShowEventList_Text_31, BattleStudio_Script_ShowEventList_Text_32, BattleStudio_Script_ShowEventList_Text_33
# 103 "data/scripts/silicon_frontier/battle_studio.pory"
	call BattleStudio_Dialogue_DescribeEvent
# 104 "data/scripts/silicon_frontier/battle_studio.pory"
	goto BattleStudio_Script_ShowEventList
	return


BattleStudio_Script_ShowEventList_Text_0:
# 69 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Lower HP$"

BattleStudio_Script_ShowEventList_Text_1:
# 70 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Poison$"

BattleStudio_Script_ShowEventList_Text_2:
# 71 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Paralyze$"

BattleStudio_Script_ShowEventList_Text_3:
# 72 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Burn$"

BattleStudio_Script_ShowEventList_Text_4:
# 73 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Sleep$"

BattleStudio_Script_ShowEventList_Text_5:
# 74 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Freeze$"

BattleStudio_Script_ShowEventList_Text_6:
# 75 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Give Berry$"

BattleStudio_Script_ShowEventList_Text_7:
# 76 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Give Item$"

BattleStudio_Script_ShowEventList_Text_8:
# 77 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Level Up$"

BattleStudio_Script_ShowEventList_Text_9:
# 78 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Sun$"

BattleStudio_Script_ShowEventList_Text_10:
# 79 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Rain$"

BattleStudio_Script_ShowEventList_Text_11:
# 80 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Sand$"

BattleStudio_Script_ShowEventList_Text_12:
# 81 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Snow$"

BattleStudio_Script_ShowEventList_Text_13:
# 82 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Fog$"

BattleStudio_Script_ShowEventList_Text_14:
# 83 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Trick Room$"

BattleStudio_Script_ShowEventList_Text_15:
# 84 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Swap$"

BattleStudio_Script_ShowEventList_Text_16:
# 85 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Speed Up$"

BattleStudio_Script_ShowEventList_Text_17:
# 86 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Speed Down$"

BattleStudio_Script_ShowEventList_Text_18:
# 87 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Random$"

BattleStudio_Script_ShowEventList_Text_19:
# 88 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Give BP Small$"

BattleStudio_Script_ShowEventList_Text_20:
# 89 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "No Battle$"

BattleStudio_Script_ShowEventList_Text_21:
# 90 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Give BP Big$"

BattleStudio_Script_ShowEventList_Text_22:
# 91 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "No Event$"

BattleStudio_Script_ShowEventList_Text_23:
# 92 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Inverse$"

BattleStudio_Script_ShowEventList_Text_24:
# 93 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Gravity$"

BattleStudio_Script_ShowEventList_Text_25:
# 94 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Misty Terrain$"

BattleStudio_Script_ShowEventList_Text_26:
# 95 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Electric Terrain$"

BattleStudio_Script_ShowEventList_Text_27:
# 96 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Grassy Terrain$"

BattleStudio_Script_ShowEventList_Text_28:
# 97 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Psychic Terrain$"

BattleStudio_Script_ShowEventList_Text_29:
# 98 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Rainbow$"

BattleStudio_Script_ShowEventList_Text_30:
# 99 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Swamp$"

BattleStudio_Script_ShowEventList_Text_31:
# 100 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Sea of Fire$"

BattleStudio_Script_ShowEventList_Text_32:
# 101 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Original Item$"

BattleStudio_Script_ShowEventList_Text_33:
# 102 "data/scripts/silicon_frontier/battle_studio.pory"
	.string "Never mind.$"

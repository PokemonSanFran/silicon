BattleStudio_Movement_LeaveForBattleRoom::
# 3 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_PLAYER, 3, 4, DIR_EAST
# 4 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_ZENZU_ISLAND_GYM_ATTENDANT, 1, 4, DIR_EAST
# 6 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 7 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleStudio_Movement_LeaveForBattleRoom_2
BattleStudio_Movement_LeaveForBattleRoom_1:
# 13 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_PLAYER
# 14 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_ZENZU_ISLAND_GYM_ATTENDANT
# 15 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_PARTNER
# 16 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitse
# 17 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	goto SiliconFrontier_Script_WalkIntoRoom
	return

BattleStudio_Movement_LeaveForBattleRoom_2:
# 9 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	callnative SiliconFrontier_SetPartnerObject
# 10 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	playse SE_EXIT
# 11 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	addobject LOCALID_STUDIO_PARTNER
	goto BattleStudio_Movement_LeaveForBattleRoom_1


BattleStudio_Movement_MovePlayerIntoBattlePosition::
# 22 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_PLAYER, 3, 4, DIR_EAST
# 23 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 24 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleStudio_Movement_MovePlayerIntoBattlePosition_2
BattleStudio_Movement_MovePlayerIntoBattlePosition_1:
# 29 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_PLAYER
	return

BattleStudio_Movement_MovePlayerIntoBattlePosition_2:
# 26 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_STUDIO_PARTNER, 3, 5, DIR_EAST
# 27 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_PARTNER
	goto BattleStudio_Movement_MovePlayerIntoBattlePosition_1


BattleStudio_Movement_MoveOpponentsIntoPosition::
# 34 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 35 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_ZENZU_ISLAND_GYM_ATTENDANT, 1, 4, DIR_EAST
# 36 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_STUDIO_OPPONENT_A, 7, 4, DIR_WEST
# 37 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleStudio_Movement_MoveOpponentsIntoPosition_2
BattleStudio_Movement_MoveOpponentsIntoPosition_1:
# 42 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_PLAYER
# 43 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_OPPONENT_A
# 44 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_ZENZU_ISLAND_GYM_ATTENDANT
	return

BattleStudio_Movement_MoveOpponentsIntoPosition_2:
# 39 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_STUDIO_OPPONENT_B, 7, 5, DIR_WEST
# 40 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_OPPONENT_B
	goto BattleStudio_Movement_MoveOpponentsIntoPosition_1


BattleStudio_Movement_MoveBattlersIntoBattle::
# 49 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_PLAYER, 4, 4, DIR_EAST
# 50 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_STUDIO_OPPONENT_A, 6, 4, DIR_WEST
# 51 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 52 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleStudio_Movement_MoveBattlersIntoBattle_2
BattleStudio_Movement_MoveBattlersIntoBattle_1:
# 59 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_PLAYER
# 60 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_OPPONENT_A
	return

BattleStudio_Movement_MoveBattlersIntoBattle_2:
# 54 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_STUDIO_OPPONENT_B, 6, 5, DIR_WEST
# 55 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_STUDIO_PARTNER, 4, 5, DIR_EAST
# 56 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_OPPONENT_B
# 57 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_PARTNER
	goto BattleStudio_Movement_MoveBattlersIntoBattle_1


BattleStudio_Script_HideOpponents::
# 65 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	setobjectflagfromlocalid LOCALID_STUDIO_OPPONENT_A
# 66 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	setobjectflagfromlocalid LOCALID_STUDIO_OPPONENT_B
# 67 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	setobjectflagfromlocalid LOCALID_STUDIO_PARTNER
	return


BattleStudio_Movement_MoveBattlersOutOfBattle::
# 72 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_STUDIO_OPPONENT_A, 5, 9, DIR_SOUTH
# 73 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_PLAYER, 3, 4, DIR_WEST
# 74 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_ZENZU_ISLAND_GYM_ATTENDANT, 2, 4, DIR_EAST
# 75 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 76 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleStudio_Movement_MoveBattlersOutOfBattle_2
BattleStudio_Movement_MoveBattlersOutOfBattle_1:
# 82 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_OPPONENT_A
# 83 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	applymovement LOCALID_STUDIO_OPPONENT_A, BattleStudio_Movement_MoveBattlersOutOfBattle_Movement_0
# 84 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_OPPONENT_A
# 85 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	playse SE_EXIT
# 86 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleStudio_Movement_MoveBattlersOutOfBattle_5
BattleStudio_Movement_MoveBattlersOutOfBattle_4:
# 93 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_PARTNER
# 94 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_PLAYER
# 95 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_ZENZU_ISLAND_GYM_ATTENDANT
	return

BattleStudio_Movement_MoveBattlersOutOfBattle_2:
# 78 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_STUDIO_OPPONENT_B, 4, 9, DIR_SOUTH
# 79 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_STUDIO_PARTNER, 2, 5, DIR_NORTH
	goto BattleStudio_Movement_MoveBattlersOutOfBattle_1

BattleStudio_Movement_MoveBattlersOutOfBattle_5:
# 88 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_OPPONENT_B
# 89 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	applymovement LOCALID_STUDIO_OPPONENT_B, BattleStudio_Movement_MoveBattlersOutOfBattle_Movement_0
# 90 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_STUDIO_OPPONENT_B
# 91 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	playse SE_EXIT
	goto BattleStudio_Movement_MoveBattlersOutOfBattle_4


BattleStudio_Script_RefreshOpponentObjects::
# 100 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	removeobject LOCALID_STUDIO_OPPONENT_A
# 101 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	clearobjectflagfromlocalid LOCALID_STUDIO_OPPONENT_A
# 102 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	playse SE_EXIT
# 103 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	addobject LOCALID_STUDIO_OPPONENT_A
# 105 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 106 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleStudio_Script_RefreshOpponentObjects_2
BattleStudio_Script_RefreshOpponentObjects_1:
# 113 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitse
	return

BattleStudio_Script_RefreshOpponentObjects_2:
# 108 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	removeobject LOCALID_STUDIO_OPPONENT_B
# 109 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	clearobjectflagfromlocalid LOCALID_STUDIO_OPPONENT_B
# 110 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	playse SE_EXIT
# 111 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	addobject LOCALID_STUDIO_OPPONENT_B
	goto BattleStudio_Script_RefreshOpponentObjects_1


BattleStudio_Movement_CueAttendant::
# 118 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	cueobjectplayer LOCALID_ZENZU_ISLAND_GYM_ATTENDANT
	return


BattleStudio_Movement_MoveMCToGameBoard::
# 123 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	moveobjecttocoords LOCALID_ZENZU_ISLAND_GYM_ATTENDANT, 4, 1, DIR_SOUTH
# 124 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_ZENZU_ISLAND_GYM_ATTENDANT
	return


BattleStudio_Movement_FaceImpact::
# 129 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	switch LOCAL_VAR_GAME_BOARD_IMPACT
# 131 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	case ARCADE_IMPACT_OPPONENT, BattleStudio_Movement_FaceImpact_3
# 133 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	case ARCADE_IMPACT_PLAYER, BattleStudio_Movement_FaceImpact_4
# 136 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	applymovement LOCALID_ZENZU_ISLAND_GYM_ATTENDANT, BattleStudio_Movement_FaceImpact_Movement_2
BattleStudio_Movement_FaceImpact_1:
# 138 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	waitmovement LOCALID_ZENZU_ISLAND_GYM_ATTENDANT
	return

BattleStudio_Movement_FaceImpact_3:
# 132 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	applymovement LOCALID_ZENZU_ISLAND_GYM_ATTENDANT, BattleStudio_Movement_FaceImpact_Movement_0
	goto BattleStudio_Movement_FaceImpact_1

BattleStudio_Movement_FaceImpact_4:
# 134 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	applymovement LOCALID_ZENZU_ISLAND_GYM_ATTENDANT, BattleStudio_Movement_FaceImpact_Movement_1
	goto BattleStudio_Movement_FaceImpact_1


# 83 "data/scripts/silicon_frontier/movement_battle_studio.pory"
BattleStudio_Movement_MoveBattlersOutOfBattle_Movement_0:
# 83 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	set_invisible
	step_end

# 132 "data/scripts/silicon_frontier/movement_battle_studio.pory"
BattleStudio_Movement_FaceImpact_Movement_0:
# 132 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	walk_in_place_right
	step_end

# 134 "data/scripts/silicon_frontier/movement_battle_studio.pory"
BattleStudio_Movement_FaceImpact_Movement_1:
# 134 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	walk_in_place_left
	step_end

# 136 "data/scripts/silicon_frontier/movement_battle_studio.pory"
BattleStudio_Movement_FaceImpact_Movement_2:
# 136 "data/scripts/silicon_frontier/movement_battle_studio.pory"
	walk_in_place_down
	step_end

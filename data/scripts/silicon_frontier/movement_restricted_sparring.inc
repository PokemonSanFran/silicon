RestrictedSparring_Movement_LeaveForBattleRoom::
# 3 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_PLAYER, 3, 4, DIR_EAST
# 4 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_HODOU_CITY_GYM_JOHNNY, 1, 4, DIR_EAST
# 6 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 7 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq RestrictedSparring_Movement_LeaveForBattleRoom_2
RestrictedSparring_Movement_LeaveForBattleRoom_1:
# 13 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_PLAYER
# 14 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_HODOU_CITY_GYM_JOHNNY
# 15 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_PARTNER
# 16 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitse
# 17 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	goto SiliconFrontier_Script_WalkIntoRoom
	return

RestrictedSparring_Movement_LeaveForBattleRoom_2:
# 9 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	callnative SiliconFrontier_SetPartnerObject
# 10 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	playse SE_EXIT
# 11 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	addobject LOCALID_SPARRING_PARTNER
	goto RestrictedSparring_Movement_LeaveForBattleRoom_1


RestrictedSparring_Movement_MovePlayerIntoBattlePosition::
# 22 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_PLAYER, 3, 4, DIR_EAST
# 23 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 24 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq RestrictedSparring_Movement_MovePlayerIntoBattlePosition_2
RestrictedSparring_Movement_MovePlayerIntoBattlePosition_1:
# 29 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_PLAYER
	return

RestrictedSparring_Movement_MovePlayerIntoBattlePosition_2:
# 26 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_SPARRING_PARTNER, 3, 5, DIR_EAST
# 27 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_PARTNER
	goto RestrictedSparring_Movement_MovePlayerIntoBattlePosition_1


RestrictedSparring_Movement_MoveOpponentsIntoPosition::
# 34 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 35 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_HODOU_CITY_GYM_JOHNNY, 1, 4, DIR_EAST
# 36 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_SPARRING_OPPONENT_A, 7, 4, DIR_WEST
# 37 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq RestrictedSparring_Movement_MoveOpponentsIntoPosition_2
RestrictedSparring_Movement_MoveOpponentsIntoPosition_1:
# 42 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_PLAYER
# 43 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_OPPONENT_A
# 44 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_HODOU_CITY_GYM_JOHNNY
	return

RestrictedSparring_Movement_MoveOpponentsIntoPosition_2:
# 39 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_SPARRING_OPPONENT_B, 7, 5, DIR_WEST
# 40 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_OPPONENT_B
	goto RestrictedSparring_Movement_MoveOpponentsIntoPosition_1


RestrictedSparring_Movement_MoveBattlersIntoBattle::
# 49 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_PLAYER, 4, 4, DIR_EAST
# 50 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_SPARRING_OPPONENT_A, 6, 4, DIR_WEST
# 51 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 52 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq RestrictedSparring_Movement_MoveBattlersIntoBattle_2
RestrictedSparring_Movement_MoveBattlersIntoBattle_1:
# 59 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_PLAYER
# 60 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_OPPONENT_A
	return

RestrictedSparring_Movement_MoveBattlersIntoBattle_2:
# 54 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_SPARRING_OPPONENT_B, 6, 5, DIR_WEST
# 55 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_SPARRING_PARTNER, 4, 5, DIR_EAST
# 56 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_OPPONENT_B
# 57 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_PARTNER
	goto RestrictedSparring_Movement_MoveBattlersIntoBattle_1


RestrictedSparring_Script_HideOpponents::
# 65 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	setobjectflagfromlocalid LOCALID_SPARRING_OPPONENT_A
# 66 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	setobjectflagfromlocalid LOCALID_SPARRING_OPPONENT_B
# 67 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	setobjectflagfromlocalid LOCALID_SPARRING_PARTNER
	return


RestrictedSparring_Movement_MoveBattlersOutOfBattle::
# 72 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_SPARRING_OPPONENT_A, 5, 9, DIR_SOUTH
# 73 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_PLAYER, 3, 4, DIR_WEST
# 74 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_HODOU_CITY_GYM_JOHNNY, 2, 4, DIR_EAST
# 75 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 76 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq RestrictedSparring_Movement_MoveBattlersOutOfBattle_2
RestrictedSparring_Movement_MoveBattlersOutOfBattle_1:
# 82 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_OPPONENT_A
# 83 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	applymovement LOCALID_SPARRING_OPPONENT_A, RestrictedSparring_Movement_MoveBattlersOutOfBattle_Movement_0
# 84 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_OPPONENT_A
# 85 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	playse SE_EXIT
# 86 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq RestrictedSparring_Movement_MoveBattlersOutOfBattle_5
RestrictedSparring_Movement_MoveBattlersOutOfBattle_4:
# 93 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_PARTNER
# 94 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_PLAYER
# 95 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_HODOU_CITY_GYM_JOHNNY
	return

RestrictedSparring_Movement_MoveBattlersOutOfBattle_2:
# 78 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_SPARRING_OPPONENT_B, 4, 9, DIR_SOUTH
# 79 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	moveobjecttocoords LOCALID_SPARRING_PARTNER, 2, 5, DIR_NORTH
	goto RestrictedSparring_Movement_MoveBattlersOutOfBattle_1

RestrictedSparring_Movement_MoveBattlersOutOfBattle_5:
# 88 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_OPPONENT_B
# 89 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	applymovement LOCALID_SPARRING_OPPONENT_B, RestrictedSparring_Movement_MoveBattlersOutOfBattle_Movement_0
# 90 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitmovement LOCALID_SPARRING_OPPONENT_B
# 91 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	playse SE_EXIT
	goto RestrictedSparring_Movement_MoveBattlersOutOfBattle_4


RestrictedSparring_Script_RefreshOpponentObjects::
# 100 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	removeobject LOCALID_SPARRING_OPPONENT_A
# 101 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	clearobjectflagfromlocalid LOCALID_SPARRING_OPPONENT_A
# 102 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	playse SE_EXIT
# 103 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	addobject LOCALID_SPARRING_OPPONENT_A
# 105 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 106 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq RestrictedSparring_Script_RefreshOpponentObjects_2
RestrictedSparring_Script_RefreshOpponentObjects_1:
# 113 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	waitse
	return

RestrictedSparring_Script_RefreshOpponentObjects_2:
# 108 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	removeobject LOCALID_SPARRING_OPPONENT_B
# 109 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	clearobjectflagfromlocalid LOCALID_SPARRING_OPPONENT_B
# 110 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	playse SE_EXIT
# 111 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	addobject LOCALID_SPARRING_OPPONENT_B
	goto RestrictedSparring_Script_RefreshOpponentObjects_1


RestrictedSparring_Movement_CueAttendant::
# 118 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	cueobjectplayer LOCALID_HODOU_CITY_GYM_JOHNNY
	return


# 83 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
RestrictedSparring_Movement_MoveBattlersOutOfBattle_Movement_0:
# 83 "data/scripts/silicon_frontier/movement_restricted_sparring.pory"
	set_invisible
	step_end

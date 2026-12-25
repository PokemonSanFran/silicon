BattleJam_Movement_MovePlayerIntoBattlePosition::
# 3 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 4 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	compare VAR_TEMP_E, FALSE
	goto_if_eq BattleJam_Movement_MovePlayerIntoBattlePosition_2
# 10 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_PARTNER, 3, 4, DIR_EAST
# 11 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_PLAYER, 3, 6, DIR_EAST
# 12 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_PARTNER
BattleJam_Movement_MovePlayerIntoBattlePosition_1:
# 14 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_PLAYER
	return

BattleJam_Movement_MovePlayerIntoBattlePosition_2:
# 6 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_PLAYER, 3, 5, DIR_EAST
	goto BattleJam_Movement_MovePlayerIntoBattlePosition_1


BattleJam_Movement_MoveOpponentsIntoPosition::
# 19 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 20 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	compare VAR_TEMP_E, FALSE
	goto_if_eq BattleJam_Movement_MoveOpponentsIntoPosition_2
# 26 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_OPPONENT_A, 6, 4, DIR_WEST
# 27 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_OPPONENT_B, 6, 6, DIR_WEST
BattleJam_Movement_MoveOpponentsIntoPosition_1:
# 29 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_PLAYER
# 30 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_OPPONENT_A
# 32 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleJam_Movement_MoveOpponentsIntoPosition_5
	return

BattleJam_Movement_MoveOpponentsIntoPosition_2:
# 22 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_OPPONENT_A, 6, 5, DIR_WEST
	goto BattleJam_Movement_MoveOpponentsIntoPosition_1

BattleJam_Movement_MoveOpponentsIntoPosition_5:
# 34 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_OPPONENT_B
	return


BattleJam_Movement_MoveBattlersIntoBattle::
# 40 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 41 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	compare VAR_TEMP_E, FALSE
	goto_if_eq BattleJam_Movement_MoveBattlersIntoBattle_1
# 50 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_PLAYER, 4, 6, DIR_EAST
# 51 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_OPPONENT_A, 5, 4, DIR_WEST
# 52 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_PARTNER, 4, 4, DIR_EAST
# 53 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_OPPONENT_B, 5, 6, DIR_WEST
# 54 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_PLAYER
# 55 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_OPPONENT_A
# 56 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_OPPONENT_B
# 57 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_PARTNER
	return

BattleJam_Movement_MoveBattlersIntoBattle_1:
# 43 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_PLAYER, 4, 5, DIR_EAST
# 44 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_OPPONENT_A, 5, 5, DIR_WEST
# 45 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_PLAYER
# 46 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_OPPONENT_A
	return


BattleJam_Script_TryHidePartner::
# 63 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 64 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleJam_Script_TryHidePartner_2
# 68 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	setobjectflagfromlocalid LOCALID_TOWER_PARTNER
	return

BattleJam_Script_TryHidePartner_2:
	return


BattleJam_Movement_MoveBattlersOutOfBattle::
# 73 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_OPPONENT_A, 4, 1, DIR_NORTH
# 74 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_PLAYER, 2, 5, DIR_WEST
# 75 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TIRABUDIN_BATTLE_ROOM_ATTENDANT, 1, 5, DIR_EAST
# 76 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 77 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleJam_Movement_MoveBattlersOutOfBattle_2
BattleJam_Movement_MoveBattlersOutOfBattle_1:
# 83 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_OPPONENT_A
# 84 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	applymovement LOCALID_TOWER_OPPONENT_A, BattleJam_Movement_MoveBattlersOutOfBattle_Movement_0
# 85 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_OPPONENT_A
# 86 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	playse SE_EXIT
# 87 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleJam_Movement_MoveBattlersOutOfBattle_5
BattleJam_Movement_MoveBattlersOutOfBattle_4:
# 94 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_PARTNER
# 95 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_PLAYER
# 96 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TIRABUDIN_BATTLE_ROOM_ATTENDANT
	return

BattleJam_Movement_MoveBattlersOutOfBattle_2:
# 79 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_OPPONENT_B, 5, 1, DIR_NORTH
# 80 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_TOWER_PARTNER, 1, 4, DIR_SOUTH
	goto BattleJam_Movement_MoveBattlersOutOfBattle_1

BattleJam_Movement_MoveBattlersOutOfBattle_5:
# 89 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_OPPONENT_B
# 90 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	applymovement LOCALID_TOWER_OPPONENT_B, BattleJam_Movement_MoveBattlersOutOfBattle_Movement_0
# 91 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_TOWER_OPPONENT_B
# 92 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	playse SE_EXIT
	goto BattleJam_Movement_MoveBattlersOutOfBattle_4


BattleJam_Movement_LeaveForBattleRoom::
# 101 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_BATTLE_TOWER_SINGLES_ATTENDANT, 5, 2, DIR_WEST
# 102 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	delay 32
# 103 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	opendoor 4, 1
# 104 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	moveobjecttocoords LOCALID_PLAYER, 4, 3, DIR_NORTH
# 105 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_PLAYER
# 106 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitdooranim
# 107 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	playse SE_EXIT
# 108 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	applymovement LOCALID_PLAYER, BattleJam_Movement_LeaveForBattleRoom_Movement_0
# 109 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitmovement LOCALID_PLAYER
# 110 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitse
# 111 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	closedoor 4, 1
# 112 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitdooranim
# 113 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	warpsilent MAP_TIRABUDIN_PLACE_GYM_BATTLE_ROOM, 0
# 114 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	waitstate
	return


BattleJam_Script_RefreshOpponentObjects::
# 119 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	removeobject LOCALID_TOWER_OPPONENT_A
# 120 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	clearobjectflagfromlocalid LOCALID_TOWER_OPPONENT_A
# 121 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	addobject LOCALID_TOWER_OPPONENT_A
# 123 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 124 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleJam_Script_RefreshOpponentObjects_1
	return

BattleJam_Script_RefreshOpponentObjects_1:
# 126 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	removeobject LOCALID_TOWER_OPPONENT_B
# 127 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	clearobjectflagfromlocalid LOCALID_TOWER_OPPONENT_B
# 128 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	addobject LOCALID_TOWER_OPPONENT_B
	return


BattleJam_Movement_CueAttendant::
# 134 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	cueobjectplayer LOCALID_TIRABUDIN_BATTLE_ROOM_ATTENDANT
	return


# 84 "data/scripts/silicon_frontier/movement_battle_jam.pory"
BattleJam_Movement_MoveBattlersOutOfBattle_Movement_0:
# 84 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	set_invisible
	step_end

# 108 "data/scripts/silicon_frontier/movement_battle_jam.pory"
BattleJam_Movement_LeaveForBattleRoom_Movement_0:
# 108 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	walk_up
# 108 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	walk_up
# 108 "data/scripts/silicon_frontier/movement_battle_jam.pory"
	set_invisible
	step_end

SiliconFrontier_Movement_MovePlayerIntoBattlePosition::
# 3 "data/scripts/silicon_frontier/movement.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 4 "data/scripts/silicon_frontier/movement.pory"
	switch VAR_TEMP_F
# 6 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Movement_MovePlayerIntoBattlePosition_2
# 8 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Movement_MovePlayerIntoBattlePosition_3
# 10 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Movement_MovePlayerIntoBattlePosition_4
# 12 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Movement_MovePlayerIntoBattlePosition_5
	return

SiliconFrontier_Movement_MovePlayerIntoBattlePosition_2:
# 7 "data/scripts/silicon_frontier/movement.pory"
	call RestrictedSparring_Movement_MovePlayerIntoBattlePosition
	return

SiliconFrontier_Movement_MovePlayerIntoBattlePosition_3:
# 9 "data/scripts/silicon_frontier/movement.pory"
	call BattleJam_Movement_MovePlayerIntoBattlePosition
	return

SiliconFrontier_Movement_MovePlayerIntoBattlePosition_4:
# 11 "data/scripts/silicon_frontier/movement.pory"
	call BattleStudio_Movement_MovePlayerIntoBattlePosition
	return

SiliconFrontier_Movement_MovePlayerIntoBattlePosition_5:
# 13 "data/scripts/silicon_frontier/movement.pory"
	call BattleConvention_Movement_MovePlayerIntoBattlePosition
	return


SiliconFrontier_Movement_MoveOpponentsIntoPosition::
# 19 "data/scripts/silicon_frontier/movement.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 20 "data/scripts/silicon_frontier/movement.pory"
	switch VAR_TEMP_F
# 22 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Movement_MoveOpponentsIntoPosition_2
# 24 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Movement_MoveOpponentsIntoPosition_3
# 26 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Movement_MoveOpponentsIntoPosition_4
# 28 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Movement_MoveOpponentsIntoPosition_5
	return

SiliconFrontier_Movement_MoveOpponentsIntoPosition_2:
# 23 "data/scripts/silicon_frontier/movement.pory"
	call RestrictedSparring_Movement_MoveOpponentsIntoPosition
	return

SiliconFrontier_Movement_MoveOpponentsIntoPosition_3:
# 25 "data/scripts/silicon_frontier/movement.pory"
	call BattleJam_Movement_MoveOpponentsIntoPosition
	return

SiliconFrontier_Movement_MoveOpponentsIntoPosition_4:
# 27 "data/scripts/silicon_frontier/movement.pory"
	call BattleStudio_Movement_MoveOpponentsIntoPosition
	return

SiliconFrontier_Movement_MoveOpponentsIntoPosition_5:
# 29 "data/scripts/silicon_frontier/movement.pory"
	call BattleConvention_Movement_MoveOpponentsIntoPosition
	return


SiliconFrontier_Movement_MoveBattlersIntoBattle::
# 35 "data/scripts/silicon_frontier/movement.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 36 "data/scripts/silicon_frontier/movement.pory"
	switch VAR_TEMP_F
# 38 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Movement_MoveBattlersIntoBattle_2
# 40 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Movement_MoveBattlersIntoBattle_3
# 42 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Movement_MoveBattlersIntoBattle_4
# 44 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Movement_MoveBattlersIntoBattle_5
	return

SiliconFrontier_Movement_MoveBattlersIntoBattle_2:
# 39 "data/scripts/silicon_frontier/movement.pory"
	call RestrictedSparring_Movement_MoveBattlersIntoBattle
	return

SiliconFrontier_Movement_MoveBattlersIntoBattle_3:
# 41 "data/scripts/silicon_frontier/movement.pory"
	call BattleJam_Movement_MoveBattlersIntoBattle
	return

SiliconFrontier_Movement_MoveBattlersIntoBattle_4:
# 43 "data/scripts/silicon_frontier/movement.pory"
	call BattleStudio_Movement_MoveBattlersIntoBattle
	return

SiliconFrontier_Movement_MoveBattlersIntoBattle_5:
# 45 "data/scripts/silicon_frontier/movement.pory"
	call BattleConvention_Movement_MoveBattlersIntoBattle
	return


SiliconFrontier_Movement_MoveBattlersOutOfBattle::
# 51 "data/scripts/silicon_frontier/movement.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 52 "data/scripts/silicon_frontier/movement.pory"
	switch VAR_TEMP_F
# 54 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Movement_MoveBattlersOutOfBattle_2
# 56 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Movement_MoveBattlersOutOfBattle_3
# 58 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Movement_MoveBattlersOutOfBattle_4
# 60 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Movement_MoveBattlersOutOfBattle_5
	return

SiliconFrontier_Movement_MoveBattlersOutOfBattle_2:
# 55 "data/scripts/silicon_frontier/movement.pory"
	call RestrictedSparring_Movement_MoveBattlersOutOfBattle
	return

SiliconFrontier_Movement_MoveBattlersOutOfBattle_3:
# 57 "data/scripts/silicon_frontier/movement.pory"
	call BattleJam_Movement_MoveBattlersOutOfBattle
	return

SiliconFrontier_Movement_MoveBattlersOutOfBattle_4:
# 59 "data/scripts/silicon_frontier/movement.pory"
	call BattleStudio_Movement_MoveBattlersOutOfBattle
	return

SiliconFrontier_Movement_MoveBattlersOutOfBattle_5:
# 61 "data/scripts/silicon_frontier/movement.pory"
	call BattleConvention_Movement_MoveBattlersOutOfBattle
	return


SiliconFrontier_Movement_LeaveForBattleRoom::
# 68 "data/scripts/silicon_frontier/movement.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 69 "data/scripts/silicon_frontier/movement.pory"
	switch VAR_TEMP_F
# 71 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Movement_LeaveForBattleRoom_2
# 73 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Movement_LeaveForBattleRoom_3
# 75 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Movement_LeaveForBattleRoom_4
# 77 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Movement_LeaveForBattleRoom_5
	return

SiliconFrontier_Movement_LeaveForBattleRoom_2:
# 72 "data/scripts/silicon_frontier/movement.pory"
	call RestrictedSparring_Movement_LeaveForBattleRoom
	return

SiliconFrontier_Movement_LeaveForBattleRoom_3:
# 74 "data/scripts/silicon_frontier/movement.pory"
	call BattleJam_Movement_LeaveForBattleRoom
	return

SiliconFrontier_Movement_LeaveForBattleRoom_4:
# 76 "data/scripts/silicon_frontier/movement.pory"
	call BattleStudio_Movement_LeaveForBattleRoom
	return

SiliconFrontier_Movement_LeaveForBattleRoom_5:
# 78 "data/scripts/silicon_frontier/movement.pory"
	call BattleConvention_Movement_LeaveForBattleRoom
	return


SiliconFrontier_Script_RefreshOpponentObjects::
# 84 "data/scripts/silicon_frontier/movement.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 85 "data/scripts/silicon_frontier/movement.pory"
	switch VAR_TEMP_F
# 87 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Script_RefreshOpponentObjects_2
# 89 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Script_RefreshOpponentObjects_3
# 91 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Script_RefreshOpponentObjects_4
# 93 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Script_RefreshOpponentObjects_5
	return

SiliconFrontier_Script_RefreshOpponentObjects_2:
# 88 "data/scripts/silicon_frontier/movement.pory"
	call RestrictedSparring_Script_RefreshOpponentObjects
	return

SiliconFrontier_Script_RefreshOpponentObjects_3:
# 90 "data/scripts/silicon_frontier/movement.pory"
	call BattleJam_Script_RefreshOpponentObjects
	return

SiliconFrontier_Script_RefreshOpponentObjects_4:
# 92 "data/scripts/silicon_frontier/movement.pory"
	call BattleStudio_Script_RefreshOpponentObjects
	return

SiliconFrontier_Script_RefreshOpponentObjects_5:
# 94 "data/scripts/silicon_frontier/movement.pory"
	call BattleConvention_Script_RefreshOpponentObjects
	return


SiliconFrontier_Movement_CueAttendant::
# 100 "data/scripts/silicon_frontier/movement.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 101 "data/scripts/silicon_frontier/movement.pory"
	switch VAR_TEMP_F
# 103 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Movement_CueAttendant_2
# 105 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Movement_CueAttendant_3
# 107 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Movement_CueAttendant_4
# 109 "data/scripts/silicon_frontier/movement.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Movement_CueAttendant_5
	return

SiliconFrontier_Movement_CueAttendant_2:
# 104 "data/scripts/silicon_frontier/movement.pory"
	call RestrictedSparring_Movement_CueAttendant
	return

SiliconFrontier_Movement_CueAttendant_3:
# 106 "data/scripts/silicon_frontier/movement.pory"
	call BattleJam_Movement_CueAttendant
	return

SiliconFrontier_Movement_CueAttendant_4:
# 108 "data/scripts/silicon_frontier/movement.pory"
	call BattleStudio_Movement_CueAttendant
	return

SiliconFrontier_Movement_CueAttendant_5:
# 110 "data/scripts/silicon_frontier/movement.pory"
	call BattleConvention_Movement_CueAttendant
	return


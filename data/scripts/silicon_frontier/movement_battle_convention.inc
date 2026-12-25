BattleConvention_Movement_MovePlayerIntoBattlePosition::
# 3 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 4 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	compare VAR_TEMP_E, FALSE
	goto_if_eq BattleConvention_Movement_MovePlayerIntoBattlePosition_2
BattleConvention_Movement_MovePlayerIntoBattlePosition_1:
# 10 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
# 11 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	compare VAR_TEMP_1, 102
	goto_if_ge BattleConvention_Movement_MovePlayerIntoBattlePosition_5
# 18 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative Script_SiliconFrontier_GetBattleIndexValue
# 19 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	switch VAR_TEMP_D
# 21 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 0, BattleConvention_Movement_MovePlayerIntoBattlePosition_21
# 25 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 1, BattleConvention_Movement_MovePlayerIntoBattlePosition_22
# 28 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 2, BattleConvention_Movement_MovePlayerIntoBattlePosition_23
# 31 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 3, BattleConvention_Movement_MovePlayerIntoBattlePosition_24
# 34 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 4, BattleConvention_Movement_MovePlayerIntoBattlePosition_25
# 37 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 5, BattleConvention_Movement_MovePlayerIntoBattlePosition_26
# 40 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 6, BattleConvention_Movement_MovePlayerIntoBattlePosition_27
# 43 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 7, BattleConvention_Movement_MovePlayerIntoBattlePosition_28
# 46 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 8, BattleConvention_Movement_MovePlayerIntoBattlePosition_29
# 49 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 9, BattleConvention_Movement_MovePlayerIntoBattlePosition_30
BattleConvention_Movement_MovePlayerIntoBattlePosition_22:
# 26 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 13, 98, DIR_EAST
# 27 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 13, 98, DIR_EAST
BattleConvention_Movement_MovePlayerIntoBattlePosition_4:
# 54 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	delay 24
# 55 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	fadescreen FADE_TO_BLACK
# 56 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_PLAYER
# 57 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_PARTNER
# 59 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative Script_SiliconFrontier_GetBattleIndexValue
# 60 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	switch VAR_TEMP_D
# 62 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 0, BattleConvention_Movement_MovePlayerIntoBattlePosition_10
# 80 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 1, BattleConvention_Movement_MovePlayerIntoBattlePosition_11
# 98 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 2, BattleConvention_Movement_MovePlayerIntoBattlePosition_12
# 116 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 3, BattleConvention_Movement_MovePlayerIntoBattlePosition_13
# 134 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 4, BattleConvention_Movement_MovePlayerIntoBattlePosition_14
# 152 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 5, BattleConvention_Movement_MovePlayerIntoBattlePosition_15
# 170 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 6, BattleConvention_Movement_MovePlayerIntoBattlePosition_16
# 188 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 7, BattleConvention_Movement_MovePlayerIntoBattlePosition_17
# 204 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 8, BattleConvention_Movement_MovePlayerIntoBattlePosition_18
# 222 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 9, BattleConvention_Movement_MovePlayerIntoBattlePosition_19
BattleConvention_Movement_MovePlayerIntoBattlePosition_8:
# 242 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 243 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	compare VAR_TEMP_E, FALSE
	goto_if_eq BattleConvention_Movement_MovePlayerIntoBattlePosition_32
BattleConvention_Movement_MovePlayerIntoBattlePosition_31:
# 248 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative SiliconFrontier_SetUpOpponent
# 249 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	call SiliconFrontier_Script_RefreshOpponentObjects
# 251 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	fadescreen FADE_FROM_BLACK
# 252 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_PLAYER
# 253 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_PARTNER
	return

BattleConvention_Movement_MovePlayerIntoBattlePosition_2:
# 6 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	applymovement LOCALID_CONVENTION_PARTNER, BattleConvention_Movement_MovePlayerIntoBattlePosition_Movement_0
# 7 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_PARTNER
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_1

BattleConvention_Movement_MovePlayerIntoBattlePosition_5:
# 13 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 36, 100, DIR_NORTH
# 14 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 37, 100, DIR_NORTH
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_10:
# 63 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 8, 101
# 64 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 8, 102
# 65 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 8, 101
# 67 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 8, 102
# 69 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 9, 93
# 70 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 10, 93
# 72 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 9, 93
# 73 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 10, 93
# 75 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 76 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 78 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 9, 98, DIR_EAST
# 79 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 9, 99, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_11:
# 81 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 7, 80
# 82 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 7, 81
# 83 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 7, 80
# 85 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 7, 81
# 87 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 9, 75
# 88 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 10, 75
# 90 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 9, 75
# 91 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 10, 75
# 93 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 94 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 96 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 9, 80, DIR_EAST
# 97 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 9, 81, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_12:
# 99 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 27, 80
# 100 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 27, 81
# 101 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 27, 80
# 103 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 27, 81
# 105 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 31, 75
# 106 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 32, 75
# 108 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 31, 75
# 109 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 32, 75
# 111 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 112 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 114 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 31, 80, DIR_EAST
# 115 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 31, 81, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_13:
# 117 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 7, 62
# 118 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 7, 63
# 119 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 7, 62
# 121 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 7, 63
# 123 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 9, 57
# 124 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 10, 57
# 126 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 9, 57
# 127 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 10, 57
# 129 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 130 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 132 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 9, 62, DIR_EAST
# 133 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 9, 63, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_14:
# 135 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 30, 65
# 136 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 30, 66
# 137 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 30, 65
# 139 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 30, 66
# 141 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 31, 57
# 142 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 32, 57
# 144 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 31, 57
# 145 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 32, 57
# 147 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 148 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 150 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 31, 62, DIR_EAST
# 151 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 31, 63, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_15:
# 153 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 14, 44
# 154 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 14, 45
# 155 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 14, 44
# 157 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 14, 45
# 159 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 9, 39
# 160 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 10, 39
# 162 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 9, 39
# 163 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 10, 39
# 165 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 166 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 168 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 9, 44, DIR_EAST
# 169 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 9, 45, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_16:
# 171 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 36, 44
# 172 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 36, 45
# 173 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 36, 44
# 175 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 36, 45
# 177 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 31, 39
# 178 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 32, 39
# 180 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 31, 39
# 181 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 32, 39
# 183 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 184 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 186 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 31, 44, DIR_EAST
# 187 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 31, 45, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_17:
# 189 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 14, 26
# 190 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 14, 27
# 191 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 14, 26
# 193 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 14, 27
# 195 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 9, 21
# 196 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 10, 21
# 197 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 9, 21
# 198 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 10, 21
# 200 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 201 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 202 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 9, 26, DIR_EAST
# 203 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 9, 27, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_18:
# 205 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 36, 26
# 206 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 36, 27
# 207 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 36, 26
# 209 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 36, 27
# 211 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 31, 21
# 212 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 32, 21
# 214 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 31, 21
# 215 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 32, 21
# 217 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 218 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 220 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 31, 26, DIR_EAST
# 221 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 31, 27, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_19:
# 223 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_PLAYER, 9, 6
# 224 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_PARTNER, 10, 6
# 225 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	TeleportCamera 9, 6
# 227 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_PARTNER, 10, 6
# 229 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_A, 9, 3
# 230 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxy LOCALID_CONVENTION_OPPONENT_B, 10, 3
# 232 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_A, 9, 3
# 233 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectxyperm LOCALID_CONVENTION_OPPONENT_B, 10, 3
# 235 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 236 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
# 238 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 9, 9, DIR_EAST
# 239 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 9, 8, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_8

BattleConvention_Movement_MovePlayerIntoBattlePosition_21:
# 22 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 8, 6, DIR_NORTH
# 23 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 11, 6, DIR_NORTH
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_23:
# 29 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 13, 80, DIR_EAST
# 30 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 13, 81, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_24:
# 32 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 35, 80, DIR_EAST
# 33 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 35, 81, DIR_EAST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_25:
# 35 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 8, 60, DIR_NORTH
# 36 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 11, 60, DIR_NORTH
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_26:
# 38 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 28, 62, DIR_WEST
# 39 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 28, 63, DIR_WEST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_27:
# 41 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 6, 44, DIR_WEST
# 42 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 6, 45, DIR_WEST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_28:
# 44 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 28, 44, DIR_WEST
# 45 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 28, 45, DIR_WEST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_29:
# 47 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 6, 26, DIR_WEST
# 48 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 6, 27, DIR_WEST
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_30:
# 50 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_PLAYER, 28, 26, DIR_SOUTH
# 51 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_PARTNER, 28, 27, DIR_SOUTH
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_4

BattleConvention_Movement_MovePlayerIntoBattlePosition_32:
# 245 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	removeobject LOCALID_CONVENTION_OPPONENT_B
	goto BattleConvention_Movement_MovePlayerIntoBattlePosition_31


BattleConvention_Movement_MoveOpponentsIntoPosition::
# 258 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative Script_SiliconFrontier_GetBattleIndexValue
# 259 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	switch VAR_TEMP_D
# 261 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 0, BattleConvention_Movement_MoveOpponentsIntoPosition_3
# 264 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 1, BattleConvention_Movement_MoveOpponentsIntoPosition_4
# 267 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 2, BattleConvention_Movement_MoveOpponentsIntoPosition_5
# 270 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 3, BattleConvention_Movement_MoveOpponentsIntoPosition_6
# 273 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 4, BattleConvention_Movement_MoveOpponentsIntoPosition_7
# 276 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 5, BattleConvention_Movement_MoveOpponentsIntoPosition_8
# 279 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 6, BattleConvention_Movement_MoveOpponentsIntoPosition_9
# 282 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 7, BattleConvention_Movement_MoveOpponentsIntoPosition_10
# 285 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 8, BattleConvention_Movement_MoveOpponentsIntoPosition_11
# 288 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	case 9, BattleConvention_Movement_MoveOpponentsIntoPosition_12
BattleConvention_Movement_MoveOpponentsIntoPosition_1:
# 292 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_OPPONENT_B
# 293 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_OPPONENT_A
	return

BattleConvention_Movement_MoveOpponentsIntoPosition_3:
# 262 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 13, 98, DIR_WEST
# 263 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 13, 99, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1

BattleConvention_Movement_MoveOpponentsIntoPosition_4:
# 265 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 13, 80, DIR_WEST
# 266 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 13, 81, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1

BattleConvention_Movement_MoveOpponentsIntoPosition_5:
# 268 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 35, 80, DIR_WEST
# 269 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 35, 81, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1

BattleConvention_Movement_MoveOpponentsIntoPosition_6:
# 271 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 13, 62, DIR_WEST
# 272 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 13, 63, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1

BattleConvention_Movement_MoveOpponentsIntoPosition_7:
# 274 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 35, 62, DIR_WEST
# 275 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 35, 63, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1

BattleConvention_Movement_MoveOpponentsIntoPosition_8:
# 277 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 13, 44, DIR_WEST
# 278 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 13, 45, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1

BattleConvention_Movement_MoveOpponentsIntoPosition_9:
# 280 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 35, 44, DIR_WEST
# 281 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 35, 45, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1

BattleConvention_Movement_MoveOpponentsIntoPosition_10:
# 283 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 13, 26, DIR_WEST
# 284 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 13, 27, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1

BattleConvention_Movement_MoveOpponentsIntoPosition_11:
# 286 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 35, 26, DIR_WEST
# 287 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 35, 27, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1

BattleConvention_Movement_MoveOpponentsIntoPosition_12:
# 289 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_A, 13, 8, DIR_WEST
# 290 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	moveobjecttocoords LOCALID_CONVENTION_OPPONENT_B, 13, 9, DIR_WEST
	goto BattleConvention_Movement_MoveOpponentsIntoPosition_1


BattleConvention_Movement_MoveBattlersIntoBattle::
# 298 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	applymovement LOCALID_PLAYER, BattleConvention_Movement_MoveBattlersIntoBattle_Movement_0
# 299 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	applymovement LOCALID_CONVENTION_PARTNER, BattleConvention_Movement_MoveBattlersIntoBattle_Movement_0
# 300 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	applymovement LOCALID_CONVENTION_OPPONENT_A, BattleConvention_Movement_MoveBattlersIntoBattle_Movement_1
# 301 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	applymovement LOCALID_CONVENTION_OPPONENT_B, BattleConvention_Movement_MoveBattlersIntoBattle_Movement_1
# 303 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_PLAYER
# 304 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_OPPONENT_A
# 305 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_OPPONENT_B
# 306 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_PARTNER
	return


BattleConvention_Script_TryHidePartner::
# 311 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 312 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleConvention_Script_TryHidePartner_2
# 316 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	setobjectflagfromlocalid LOCALID_CONVENTION_PARTNER
	return

BattleConvention_Script_TryHidePartner_2:
	return


BattleConvention_Movement_MoveBattlersOutOfBattle::
# 321 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	applymovement LOCALID_CONVENTION_OPPONENT_A, BattleConvention_Movement_MoveBattlersIntoBattle_Movement_1
# 322 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	applymovement LOCALID_CONVENTION_OPPONENT_B, BattleConvention_Movement_MoveBattlersIntoBattle_Movement_1
# 323 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_OPPONENT_A
# 324 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	waitmovement LOCALID_CONVENTION_OPPONENT_B
	return


BattleConvention_Movement_LeaveForBattleRoom::
# 329 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 330 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleConvention_Movement_LeaveForBattleRoom_2
BattleConvention_Movement_LeaveForBattleRoom_1:
# 336 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	goto SiliconFrontier_Script_WalkIntoRoom
	return

BattleConvention_Movement_LeaveForBattleRoom_2:
# 332 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative SiliconFrontier_SetPartnerObject
# 333 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	playse SE_EXIT
# 334 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_PARTNER
	goto BattleConvention_Movement_LeaveForBattleRoom_1


BattleConvention_Script_RefreshOpponentObjects::
# 341 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	removeobject LOCALID_CONVENTION_OPPONENT_A
# 342 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	clearobjectflagfromlocalid LOCALID_CONVENTION_OPPONENT_A
# 343 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_A
# 345 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 346 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq BattleConvention_Script_RefreshOpponentObjects_1
	return

BattleConvention_Script_RefreshOpponentObjects_1:
# 348 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	removeobject LOCALID_CONVENTION_OPPONENT_B
# 349 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	clearobjectflagfromlocalid LOCALID_CONVENTION_OPPONENT_B
# 350 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	addobject LOCALID_CONVENTION_OPPONENT_B
	return


BattleConvention_Movement_CueAttendant::
# 356 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	cueobjectplayer LOCALID_CONVENTION_OPPONENT_A
# 357 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	cueobjectplayer LOCALID_CONVENTION_OPPONENT_B
	return


# 6 "data/scripts/silicon_frontier/movement_battle_convention.pory"
BattleConvention_Movement_MovePlayerIntoBattlePosition_Movement_0:
# 6 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	set_invisible
	step_end

# 298 "data/scripts/silicon_frontier/movement_battle_convention.pory"
BattleConvention_Movement_MoveBattlersIntoBattle_Movement_0:
# 298 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	walk_right
	step_end

# 300 "data/scripts/silicon_frontier/movement_battle_convention.pory"
BattleConvention_Movement_MoveBattlersIntoBattle_Movement_1:
# 300 "data/scripts/silicon_frontier/movement_battle_convention.pory"
	walk_left
	step_end

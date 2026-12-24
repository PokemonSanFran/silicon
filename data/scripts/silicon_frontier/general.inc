SiliconFrontier_Dialogue_InteractAttendant::
# 3 "data/scripts/silicon_frontier/general.pory"
	lock
# 4 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetCurrentChallengeFacilityFromMap
# 5 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetLastChallengeTypeFromCurrentFacility
# 6 "data/scripts/silicon_frontier/general.pory"
	call_if_ne VAR_RESULT, SILICON_FRONTIER_CHALLENGE_TYPE_NONE, SiliconFrontier_Dialogue_AskResume
# 7 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFroniter_Dialogue_AskMenu
	return


SiliconFrontier_Dialogue_AskResume::
# 12 "data/scripts/silicon_frontier/general.pory"
	callnative BufferLastChallengeType
# 13 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_GetLastChallengeStreakLength
# 14 "data/scripts/silicon_frontier/general.pory"
	compare VAR_RESULT, 0
	goto_if_eq SiliconFrontier_Dialogue_AskResume_2
# 20 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WelcomeBackContinueChallenge
SiliconFrontier_Dialogue_AskResume_1:
# 22 "data/scripts/silicon_frontier/general.pory"
	compare VAR_RESULT, NO
	goto_if_eq SiliconFrontier_Dialogue_AskResume_6
# 27 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetCurrentChallengeFromLastChallenge
# 28 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_SetFacilityAndPickSparringType
	return

SiliconFrontier_Dialogue_AskResume_2:
# 16 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WelcomeBackNewChallenge
	goto SiliconFrontier_Dialogue_AskResume_1

SiliconFrontier_Dialogue_AskResume_6:
# 24 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetLastChallenge
	return


SiliconFroniter_Dialogue_AskMenu::
# 33 "data/scripts/silicon_frontier/general.pory"
	callnative Script_BufferGetFacilityName
# 34 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WelcomeToThe
# 35 "data/scripts/silicon_frontier/general.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, NULL, SiliconFroniter_Dialogue_AskMenu_Text_0, SiliconFroniter_Dialogue_AskMenu_Text_1, SiliconFroniter_Dialogue_AskMenu_Text_2
# 36 "data/scripts/silicon_frontier/general.pory"
	switch VAR_RESULT
# 38 "data/scripts/silicon_frontier/general.pory"
	case 0, SiliconFroniter_Dialogue_AskMenu_2
# 39 "data/scripts/silicon_frontier/general.pory"
	case 1, SiliconFroniter_Dialogue_AskMenu_3
# 40 "data/scripts/silicon_frontier/general.pory"
	case MULTI_B_PRESSED, SiliconFroniter_Dialogue_AskMenu_4
# 41 "data/scripts/silicon_frontier/general.pory"
	case 2, SiliconFroniter_Dialogue_AskMenu_4
	return

SiliconFroniter_Dialogue_AskMenu_2:
# 38 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_RegisterChallenge
	return

SiliconFroniter_Dialogue_AskMenu_3:
# 39 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Dialogue_ExplainFacilityMenu
	return

SiliconFroniter_Dialogue_AskMenu_4:
# 41 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_QuitAttendant
	return


SiliconFrontier_Script_QuitAttendant::
# 46 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetCurrentChallenge
# 47 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetCurrentPartner
# 48 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_HopeToSeeYou
# 49 "data/scripts/silicon_frontier/general.pory"
	closemessage
# 50 "data/scripts/silicon_frontier/general.pory"
	release
	end


SiliconFrontier_Dialogue_ExplainFacilityMenu::
# 56 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WhatWouldYouLikeInfo
# 57 "data/scripts/silicon_frontier/general.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, NULL, SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_0, SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_1, SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_2, SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_3, SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_4, SiliconFroniter_Dialogue_AskMenu_Text_2
# 58 "data/scripts/silicon_frontier/general.pory"
	switch VAR_RESULT
# 60 "data/scripts/silicon_frontier/general.pory"
	case 0, SiliconFrontier_Dialogue_ExplainFacilityMenu_3
# 61 "data/scripts/silicon_frontier/general.pory"
	case 1, SiliconFrontier_Dialogue_ExplainFacilityMenu_4
# 62 "data/scripts/silicon_frontier/general.pory"
	case 2, SiliconFrontier_Dialogue_ExplainFacilityMenu_5
# 63 "data/scripts/silicon_frontier/general.pory"
	case 3, SiliconFrontier_Dialogue_ExplainFacilityMenu_6
# 64 "data/scripts/silicon_frontier/general.pory"
	case 4, SiliconFrontier_Dialogue_ExplainFacilityMenu_7
# 65 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFroniter_Dialogue_AskMenu
SiliconFrontier_Dialogue_ExplainFacilityMenu_1:
# 67 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Dialogue_ExplainFacilityMenu
	return

SiliconFrontier_Dialogue_ExplainFacilityMenu_3:
# 60 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_ExplainFacility
	goto SiliconFrontier_Dialogue_ExplainFacilityMenu_1

SiliconFrontier_Dialogue_ExplainFacilityMenu_4:
# 61 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_AllowedPokemon
	goto SiliconFrontier_Dialogue_ExplainFacilityMenu_1

SiliconFrontier_Dialogue_ExplainFacilityMenu_5:
# 62 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_BattlePoints
	goto SiliconFrontier_Dialogue_ExplainFacilityMenu_1

SiliconFrontier_Dialogue_ExplainFacilityMenu_6:
# 63 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_ExplainSaving
	goto SiliconFrontier_Dialogue_ExplainFacilityMenu_1

SiliconFrontier_Dialogue_ExplainFacilityMenu_7:
# 64 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_ExplainBadges
	goto SiliconFrontier_Dialogue_ExplainFacilityMenu_1


SiliconFrontier_Dialogue_AllowedPokemon::
# 72 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFroniter_CountCaughtBlockedSpecies
# 73 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_YouCanCompete
# 74 "data/scripts/silicon_frontier/general.pory"
	compare VAR_0x8005, 0
	goto_if_ne SiliconFrontier_Dialogue_AllowedPokemon_1
	return

SiliconFrontier_Dialogue_AllowedPokemon_1:
# 76 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_YouCannotCompete
# 77 "data/scripts/silicon_frontier/general.pory"
	callnative ShowBattleFrontierCaughtBannedSpecies
# 78 "data/scripts/silicon_frontier/general.pory"
	waitstate
	return


SiliconFrontier_Dialogue_BattlePoints::
# 84 "data/scripts/silicon_frontier/general.pory"
	callnative Script_BufferBasePoints
# 85 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_YouRecieveBP
# 87 "data/scripts/silicon_frontier/general.pory"
	callnative Script_BufferBossPoints
# 88 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EveryXWins
# 90 "data/scripts/silicon_frontier/general.pory"
	callnative Script_BufferMilestonePoints
# 91 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_OneTimeBonus
	return


SiliconFrontier_Dialogue_ExplainSaving::
# 96 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_OnceYourParty
# 97 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_IfYouReset
# 98 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_DontTryToCheat
	return


SiliconFrontier_Dialogue_ExplainBadges::
# 103 "data/scripts/silicon_frontier/general.pory"
	callnative Script_BufferSilverBadgeAndStreak
# 104 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WinningSilver
# 105 "data/scripts/silicon_frontier/general.pory"
	callnative Script_BufferGoldBadgeAndStreak
# 106 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WinningGold
	return


SiliconFrontier_Script_RegisterChallenge::
# 111 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WhichChallenge
# 112 "data/scripts/silicon_frontier/general.pory"
	dynmultipush gText_Single, SILICON_FRONTIER_CHALLENGE_TYPE_SINGLE
# 113 "data/scripts/silicon_frontier/general.pory"
	dynmultipush gText_Double, SILICON_FRONTIER_CHALLENGE_TYPE_DOUBLE
# 114 "data/scripts/silicon_frontier/general.pory"
	dynmultipush gText_Multi, SILICON_FRONTIER_CHALLENGE_TYPE_MULTI
# 115 "data/scripts/silicon_frontier/general.pory"
	dynmultipush SiliconFroniter_Dialogue_AskMenu_Text_2, MULTI_B_PRESSED
# 116 "data/scripts/silicon_frontier/general.pory"
	dynmultistack 0, 0, FALSE, 3, TRUE, 0, NULL
# 117 "data/scripts/silicon_frontier/general.pory"
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SiliconFrontier_Script_QuitAttendant
# 119 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetCurrentChallengeChallengeTypeFromVarResult
# 120 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_SetFacilityAndPickSparringType
	return


SiliconFrontier_Script_SetFacilityAndPickSparringType::
# 125 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetCurrentChallengeFacilityFromMap
# 126 "data/scripts/silicon_frontier/general.pory"
	call RestrictedSparring_Script_PickSparringType
# 127 "data/scripts/silicon_frontier/general.pory"
	call RestrictedSparring_Script_HandleHealsBeforeChallenge
# 128 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_ChoosePartyMons
	return


SiliconFrontier_Script_ChoosePartner::
# 133 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetTypeFromCurrentChallenge
# 134 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_0, SILICON_FRONTIER_CHALLENGE_TYPE_MULTI
	goto_if_ne SiliconFrontier_Script_ChoosePartner_2
# 138 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_DebugChoosePartner
	return

SiliconFrontier_Script_ChoosePartner_2:
	return


SiliconFrontier_Script_ChoosePartyMons::
# 143 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetLastChallengeFromCurrentChallenge
# 144 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_ChoosePartner
# 145 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 146 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_FACTORY
	goto_if_ne SiliconFrontier_Script_ChoosePartyMons_2
# 169 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_TryFactorySwap
SiliconFrontier_Script_ChoosePartyMons_1:
# 171 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_YourPartyHas
# 172 "data/scripts/silicon_frontier/general.pory"
	setvar VAR_SILICON_FACILITY_CHALLENGE_STATUS, SILICON_FRONTIER_CHALLENGE_STARTED
# 173 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetArcadeData
# 174 "data/scripts/silicon_frontier/general.pory"
	startmenu_savescreen
# 175 "data/scripts/silicon_frontier/general.pory"
	goto_if_unset FLAG_SYS_SAVE_SUCCESSFUL, SiliconFrontier_Script_NeedToSave
# 177 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 178 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_FACTORY
	goto_if_ne SiliconFrontier_Script_ChoosePartyMons_6
SiliconFrontier_Script_ChoosePartyMons_5:
# 182 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_IfYouReset
# 183 "data/scripts/silicon_frontier/general.pory"
	closemessage
# 184 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Movement_LeaveForBattleRoom
	return

SiliconFrontier_Script_ChoosePartyMons_2:
# 148 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_IsPartyValidForChallenge
# 149 "data/scripts/silicon_frontier/general.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SiliconFrontier_Script_ChoosePartyMons_9
SiliconFrontier_Script_ChoosePartyMons_8:
# 153 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WhichPokemon
# 154 "data/scripts/silicon_frontier/general.pory"
	closemessage
# 155 "data/scripts/silicon_frontier/general.pory"
	special SavePlayerParty
# 156 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetPartyScreenPickAmount
# 157 "data/scripts/silicon_frontier/general.pory"
	special ChoosePartyForBattleFrontier
# 158 "data/scripts/silicon_frontier/general.pory"
	goto_if_eq VAR_RESULT, FALSE, SiliconFrontier_Script_QuitAttendant
# 159 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetSelectedMons
# 160 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_CheckMonEligibility
# 161 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_AreChosenMonsEligible
# 162 "data/scripts/silicon_frontier/general.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SiliconFrontier_Script_ChoosePartyMons_11
	goto SiliconFrontier_Script_ChoosePartyMons_1

SiliconFrontier_Script_ChoosePartyMons_6:
# 180 "data/scripts/silicon_frontier/general.pory"
	special ReducePlayerPartyToSelectedMons
	goto SiliconFrontier_Script_ChoosePartyMons_5

SiliconFrontier_Script_ChoosePartyMons_9:
# 151 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Dialogue_NotEnough
	goto SiliconFrontier_Script_ChoosePartyMons_8

SiliconFrontier_Script_ChoosePartyMons_11:
# 164 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Dialogue_InvalidParty
	goto SiliconFrontier_Script_ChoosePartyMons_1


SiliconFrontier_Script_NeedToSave::
# 189 "data/scripts/silicon_frontier/general.pory"
	special LoadPlayerParty
# 190 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetCurrentPartner
# 191 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetCurrentChallenge
# 192 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_YouCannotEnter
# 193 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_QuitAttendant
	return


SiliconFrontier_Script_WalkIntoRoom::
# 198 "data/scripts/silicon_frontier/general.pory"
	lock
# 199 "data/scripts/silicon_frontier/general.pory"
	setvar VAR_SILICON_FACILITY_CHALLENGE_STATUS, SILICON_FRONTIER_CHALLENGE_IN_PROGRESS
# 200 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_StartBattle
	return


SiliconFrontier_Script_StartBattle::
# 205 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_TryResetSavedFactoryMons
# 206 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_AllowRecordedBattle
# 207 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Movement_MovePlayerIntoBattlePosition
# 208 "data/scripts/silicon_frontier/general.pory"
	callnative LevelUpAllPokemonForFrontier
# 210 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 211 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_FACTORY
	goto_if_ne SiliconFrontier_Script_StartBattle_2
SiliconFrontier_Script_StartBattle_1:
# 215 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetPartnerDamage
# 217 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 218 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_FACTORY
	goto_if_ne SiliconFrontier_Script_StartBattle_5
SiliconFrontier_Script_StartBattle_4:
# 223 "data/scripts/silicon_frontier/general.pory"
	setvar VAR_BATTLE_CONVENTION_NEXT_OPPONENT_A, SILICON_FRONTIER_TRAINER_NONE
# 224 "data/scripts/silicon_frontier/general.pory"
	setvar VAR_BATTLE_CONVENTION_NEXT_OPPONENT_B, SILICON_FRONTIER_TRAINER_NONE
# 226 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Movement_MoveOpponentsIntoPosition
# 227 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_DoGameBoardSequence
# 228 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetUpTextA
# 229 "data/scripts/silicon_frontier/general.pory"
	msgbox SiliconFrontier_Script_StartBattle_Text_0
# 230 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetTypeFromCurrentChallenge
# 231 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_0, SILICON_FRONTIER_CHALLENGE_TYPE_MULTI
	goto_if_eq SiliconFrontier_Script_StartBattle_8
SiliconFrontier_Script_StartBattle_7:
# 236 "data/scripts/silicon_frontier/general.pory"
	closemessage
# 238 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Movement_MoveBattlersIntoBattle
# 239 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_StartFacilityBattle
# 240 "data/scripts/silicon_frontier/general.pory"
	waitstate
# 241 "data/scripts/silicon_frontier/general.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 242 "data/scripts/silicon_frontier/general.pory"
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SiliconFrontier_Script_LossBattle
# 243 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_WonBattle
	end

SiliconFrontier_Script_StartBattle_2:
# 213 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetUpOpponent
	goto SiliconFrontier_Script_StartBattle_1

SiliconFrontier_Script_StartBattle_5:
# 220 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_RefreshOpponentObjects
	goto SiliconFrontier_Script_StartBattle_4

SiliconFrontier_Script_StartBattle_8:
# 233 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_SetUpTextB
# 234 "data/scripts/silicon_frontier/general.pory"
	msgbox SiliconFrontier_Script_StartBattle_Text_0
	goto SiliconFrontier_Script_StartBattle_7


SiliconFrontier_Script_WonBattle::
# 249 "data/scripts/silicon_frontier/general.pory"
	lock
# 250 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_TryIncrementWinStreakAndRecord
# 251 "data/scripts/silicon_frontier/general.pory"
	callnative ArcadeBattleCleanup
# 252 "data/scripts/silicon_frontier/general.pory"
	showbpbox
# 253 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_BufferBP
# 254 "data/scripts/silicon_frontier/general.pory"
	variableaddbp VAR_0x8007, TRUE
# 255 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Movement_MoveBattlersOutOfBattle
# 256 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 257 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_HealOrRecordDamage
# 258 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Movement_CueAttendant
# 259 "data/scripts/silicon_frontier/general.pory"
	hidebpbox
# 260 "data/scripts/silicon_frontier/general.pory"
	waitse
# 261 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_TryAwardBadge
# 262 "data/scripts/silicon_frontier/general.pory"
	call_if_ne VAR_RESULT, SILICON_FRONTIER_BOSS_PHASE_COUNT, SiliconFrontier_Dialogue_AwardBadge
# 263 "data/scripts/silicon_frontier/general.pory"
	clearflag FLAG_TEMP_12
# 264 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_BattleMenu_PlayHealSound
	return


SiliconFrontier_Script_HealOrRecordDamage::
# 269 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_SPARRING
	goto_if_ne SiliconFrontier_Script_HealOrRecordDamage_1
# 275 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_RecordPartnerDamage
	return

SiliconFrontier_Script_HealOrRecordDamage_1:
# 271 "data/scripts/silicon_frontier/general.pory"
	bypass_healblock
	return


SiliconFrontier_Script_TryShowRouletteData::
# 281 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 282 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_ARCADE
	goto_if_eq SiliconFrontier_Script_TryShowRouletteData_1
	return

SiliconFrontier_Script_TryShowRouletteData_1:
# 284 "data/scripts/silicon_frontier/general.pory"
	dynmultipush SiliconFrontier_Script_TryShowRouletteData_Text_0, SILICON_FACILITY_STREAK_MENU_ROULETTE
	return


SiliconFrontier_Script_TryShowQuitMenuOption::
# 290 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 291 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_SPARRING
	goto_if_eq SiliconFrontier_Script_TryShowQuitMenuOption_1
# 297 "data/scripts/silicon_frontier/general.pory"
	dynmultipush SiliconFrontier_Script_TryShowQuitMenuOption_Text_1, SILICON_FACILITY_STREAK_MENU_LEAVE
	return

SiliconFrontier_Script_TryShowQuitMenuOption_1:
# 293 "data/scripts/silicon_frontier/general.pory"
	dynmultipush SiliconFrontier_Script_TryShowQuitMenuOption_Text_0, SILICON_FACILITY_STREAK_MENU_QUIT
	return


SiliconFrontier_Script_TryShowHeal::
# 303 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetRemainingHeals
# 304 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_E, 0
	goto_if_le SiliconFrontier_Script_TryShowHeal_2
# 309 "data/scripts/silicon_frontier/general.pory"
	goto_if_set FLAG_TEMP_12, SiliconFrontier_Script_TryShowHeal_5
# 314 "data/scripts/silicon_frontier/general.pory"
	dynmultipush SiliconFrontier_Script_TryShowHeal_Text_0, SILICON_FACILITY_STREAK_MENU_HEAL
	return

SiliconFrontier_Script_TryShowHeal_2:
	return

SiliconFrontier_Script_TryShowHeal_5:
	return


SiliconFrontier_Script_TryShowRecord::
# 319 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_CanBattleBeRecorded
# 320 "data/scripts/silicon_frontier/general.pory"
	compare VAR_TEMP_E, TRUE
	goto_if_eq SiliconFrontier_Script_TryShowRecord_1
	return

SiliconFrontier_Script_TryShowRecord_1:
# 322 "data/scripts/silicon_frontier/general.pory"
	dynmultipush SiliconFrontier_Script_TryShowRecord_Text_0, SILICON_FACILITY_STREAK_MENU_RECORD
	return


SiliconFrontier_Script_BattleMenu_PlayHealSound::
# 328 "data/scripts/silicon_frontier/general.pory"
	playse SE_USE_ITEM
# 329 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_BattleMenu
	return


SiliconFrontier_Script_BattleMenu::
# 334 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_BufferCurrentStreakString
# 335 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_YourPartyHasBeenHealed
# 336 "data/scripts/silicon_frontier/general.pory"
	waitse
# 337 "data/scripts/silicon_frontier/general.pory"
	dynmultipush SiliconFrontier_Script_BattleMenu_Text_0, SILICON_FACILITY_STREAK_MENU_CONTINUE
# 338 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_TryShowRouletteData
# 339 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_TryShowQuitMenuOption
# 340 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_TryShowHeal
# 341 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_TryShowRecord
# 342 "data/scripts/silicon_frontier/general.pory"
	dynmultistack 0, 0, TRUE, 3, TRUE, 0, NULL
# 344 "data/scripts/silicon_frontier/general.pory"
	switch VAR_RESULT
# 346 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_STREAK_MENU_CONTINUE, SiliconFrontier_Script_BattleMenu_2
# 350 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_STREAK_MENU_LEAVE, SiliconFrontier_Script_BattleMenu_3
# 352 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_STREAK_MENU_RECORD, SiliconFrontier_Script_BattleMenu_4
# 354 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_STREAK_MENU_QUIT, SiliconFrontier_Script_BattleMenu_5
# 356 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_STREAK_MENU_HEAL, SiliconFrontier_Script_BattleMenu_6
# 358 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_STREAK_MENU_ROULETTE, SiliconFrontier_Script_BattleMenu_7
	return

SiliconFrontier_Script_BattleMenu_2:
# 347 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Script_TryFactorySwap
# 348 "data/scripts/silicon_frontier/general.pory"
	closemessage
# 349 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_StartBattle
	return

SiliconFrontier_Script_BattleMenu_3:
# 351 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_LeaveChallenge
	return

SiliconFrontier_Script_BattleMenu_4:
# 353 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFroniter_Script_RecordBattle
	return

SiliconFrontier_Script_BattleMenu_5:
# 355 "data/scripts/silicon_frontier/general.pory"
	goto RestrictedSparring_Script_AskQuit
	return

SiliconFrontier_Script_BattleMenu_6:
# 357 "data/scripts/silicon_frontier/general.pory"
	goto RestrictedSparring_Script_AskHeal
	return

SiliconFrontier_Script_BattleMenu_7:
# 359 "data/scripts/silicon_frontier/general.pory"
	goto BattleStudio_Script_DescribeRoulette
	return


SiliconFroniter_Script_RecordBattle::
# 365 "data/scripts/silicon_frontier/general.pory"
	frontier_savebattle
# 366 "data/scripts/silicon_frontier/general.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SiliconFroniter_Script_RecordBattle_2
# 372 "data/scripts/silicon_frontier/general.pory"
	playse SE_SAVE
# 373 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_YourBattleWasRecorded
SiliconFroniter_Script_RecordBattle_1:
# 375 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_BattleMenu_PlayHealSound
	return

SiliconFroniter_Script_RecordBattle_2:
# 368 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_ThereWasAnError
	goto SiliconFroniter_Script_RecordBattle_1


SiliconFrontier_Dialogue_AwardBadge::
# 380 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_BufferAwardSpeech
# 381 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_CongratulationsOnYourWin
# 382 "data/scripts/silicon_frontier/general.pory"
	playfanfare MUS_GET_BADGE
# 383 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_ForYourWonderfulAchievement
# 384 "data/scripts/silicon_frontier/general.pory"
	waitfanfare
# 386 "data/scripts/silicon_frontier/general.pory"
	compare VAR_RESULT, SILICON_FRONTIER_BOSS_PHASE_SILVER
	goto_if_eq SiliconFrontier_Dialogue_AwardBadge_2
SiliconFrontier_Dialogue_AwardBadge_1:
# 392 "data/scripts/silicon_frontier/general.pory"
	call BattleJam_Dialogue_WeHopeContinue
	return

SiliconFrontier_Dialogue_AwardBadge_2:
# 388 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_BufferGoldMilestone
# 389 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WeLookForward
	goto SiliconFrontier_Dialogue_AwardBadge_1


SiliconFrontier_Script_LossBattle::
# 397 "data/scripts/silicon_frontier/general.pory"
	lock
# 398 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetCurrentStreak
# 399 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_LeaveBattleRoom
	return


SiliconFrontier_Script_LeaveChallenge::
# 404 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_YouWillStop
# 405 "data/scripts/silicon_frontier/general.pory"
	closemessage
# 406 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_LeaveBattleRoom
	return


SiliconFrontier_Script_LeaveBattleRoom::
# 411 "data/scripts/silicon_frontier/general.pory"
	setvar VAR_SILICON_FACILITY_CHALLENGE_STATUS, SILICON_FRONTIER_CHALLENGE_ENDED
# 413 "data/scripts/silicon_frontier/general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 414 "data/scripts/silicon_frontier/general.pory"
	switch VAR_TEMP_F
# 416 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Script_LeaveBattleRoom_3
# 418 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Script_LeaveBattleRoom_4
# 420 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Script_LeaveBattleRoom_5
# 422 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Script_LeaveBattleRoom_6
SiliconFrontier_Script_LeaveBattleRoom_1:
# 425 "data/scripts/silicon_frontier/general.pory"
	waitstate
	return

SiliconFrontier_Script_LeaveBattleRoom_3:
# 417 "data/scripts/silicon_frontier/general.pory"
	warpsilent MAP_HODOU_CITY_GYM, 6, 7
	goto SiliconFrontier_Script_LeaveBattleRoom_1

SiliconFrontier_Script_LeaveBattleRoom_4:
# 419 "data/scripts/silicon_frontier/general.pory"
	warpsilent MAP_TIRABUDIN_PLACE_GYM_LOBBY, 4, 5
	goto SiliconFrontier_Script_LeaveBattleRoom_1

SiliconFrontier_Script_LeaveBattleRoom_5:
# 421 "data/scripts/silicon_frontier/general.pory"
	warpsilent MAP_ZENZU_ISLAND_GYM, 5, 9
	goto SiliconFrontier_Script_LeaveBattleRoom_1

SiliconFrontier_Script_LeaveBattleRoom_6:
# 423 "data/scripts/silicon_frontier/general.pory"
	warpsilent MAP_ESPULEE_OUTSKIRTS_GYM, 37, 103
	goto SiliconFrontier_Script_LeaveBattleRoom_1


SiliconFrontier_Dialogue_Disqualified::
# 430 "data/scripts/silicon_frontier/general.pory"
	lock
# 431 "data/scripts/silicon_frontier/general.pory"
	faceplayer
# 432 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetCurrentStreak
# 433 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_YouTurnedOff
# 434 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_SaveAfterQuitChallenge
	return


SiliconFrontier_Script_SaveAfterQuitChallenge::
# 439 "data/scripts/silicon_frontier/general.pory"
	lock
# 440 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_WeWillNow
# 441 "data/scripts/silicon_frontier/general.pory"
	closemessage
# 442 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetCurrentPartner
# 443 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ResetCurrentChallenge
# 444 "data/scripts/silicon_frontier/general.pory"
	special LoadPlayerParty
# 445 "data/scripts/silicon_frontier/general.pory"
	setvar VAR_SILICON_FACILITY_CHALLENGE_STATUS, SILICON_FRONTIER_CHALLENGE_NOT_STARTED
# 446 "data/scripts/silicon_frontier/general.pory"
	setflag FLAG_SHOULD_SKIP_CREDITS
# 447 "data/scripts/silicon_frontier/general.pory"
	startmenu_savescreen
# 448 "data/scripts/silicon_frontier/general.pory"
	clearflag FLAG_SHOULD_SKIP_CREDITS
# 449 "data/scripts/silicon_frontier/general.pory"
	call_if_unset FLAG_SYS_SAVE_SUCCESSFUL, SiliconFrontier_Dialogue_SaveFailed
# 450 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_QuitAttendant
	return


SiliconFrontier_Dialogue_NotEnough::
# 455 "data/scripts/silicon_frontier/general.pory"
	callnative BufferLastChallengeType
# 456 "data/scripts/silicon_frontier/general.pory"
	callnative BufferPartySizeForChallenge
# 457 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_NotEnoughMons
# 458 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_AdjustPartyQuit
	return


SiliconFrontier_Dialogue_InvalidParty::
# 463 "data/scripts/silicon_frontier/general.pory"
	setvar VAR_0x8006, 0
SiliconFrontier_Dialogue_InvalidParty_3:
# 466 "data/scripts/silicon_frontier/general.pory"
	callnative SiliconFrontier_ReturnPartyCodes
# 467 "data/scripts/silicon_frontier/general.pory"
	switch VAR_RESULT
# 469 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_PASS, SiliconFrontier_Dialogue_InvalidParty_7
# 470 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_EGG, SiliconFrontier_Dialogue_InvalidParty_8
# 472 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_LEGENDARY, SiliconFrontier_Dialogue_InvalidParty_9
# 474 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_SPECIES, SiliconFrontier_Dialogue_InvalidParty_10
# 476 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_ITEM, SiliconFrontier_Dialogue_InvalidParty_11
# 478 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_TYPE, SiliconFrontier_Dialogue_InvalidParty_12
# 480 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_SPECIES_ITEM, SiliconFrontier_Dialogue_InvalidParty_13
# 483 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_SPECIES_TYPE, SiliconFrontier_Dialogue_InvalidParty_14
# 486 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_ITEM_TYPE, SiliconFrontier_Dialogue_InvalidParty_15
# 489 "data/scripts/silicon_frontier/general.pory"
	case SILICON_FRONTIER_ELIGIBILITY_CODE_ALL, SiliconFrontier_Dialogue_InvalidParty_16
SiliconFrontier_Dialogue_InvalidParty_5:
# 494 "data/scripts/silicon_frontier/general.pory"
	addvar VAR_0x8006, 1
# 495 "data/scripts/silicon_frontier/general.pory"
	compare VAR_0x8006, FRONTIER_DOUBLES_PARTY_SIZE
	goto_if_lt SiliconFrontier_Dialogue_InvalidParty_3
# 496 "data/scripts/silicon_frontier/general.pory"
	special LoadPlayerParty
# 497 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_AdjustPartyQuit
	return

SiliconFrontier_Dialogue_InvalidParty_7:
# 469 "data/scripts/silicon_frontier/general.pory"
	delay 1
	goto SiliconFrontier_Dialogue_InvalidParty_5

SiliconFrontier_Dialogue_InvalidParty_8:
# 471 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilityEgg
	goto SiliconFrontier_Dialogue_InvalidParty_5

SiliconFrontier_Dialogue_InvalidParty_9:
# 473 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilityLegendary
	goto SiliconFrontier_Dialogue_InvalidParty_5

SiliconFrontier_Dialogue_InvalidParty_10:
# 475 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilitySpecies
	goto SiliconFrontier_Dialogue_InvalidParty_5

SiliconFrontier_Dialogue_InvalidParty_11:
# 477 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilityItem
	goto SiliconFrontier_Dialogue_InvalidParty_5

SiliconFrontier_Dialogue_InvalidParty_12:
# 479 "data/scripts/silicon_frontier/general.pory"
	call RestrictedSparring_Dialogue_EligibilityType
	goto SiliconFrontier_Dialogue_InvalidParty_5

SiliconFrontier_Dialogue_InvalidParty_13:
# 481 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilitySpecies
# 482 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilityItem
	goto SiliconFrontier_Dialogue_InvalidParty_5

SiliconFrontier_Dialogue_InvalidParty_14:
# 484 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilitySpecies
# 485 "data/scripts/silicon_frontier/general.pory"
	call RestrictedSparring_Dialogue_EligibilityType
	goto SiliconFrontier_Dialogue_InvalidParty_5

SiliconFrontier_Dialogue_InvalidParty_15:
# 487 "data/scripts/silicon_frontier/general.pory"
	call RestrictedSparring_Dialogue_EligibilityType
# 488 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilityItem
	goto SiliconFrontier_Dialogue_InvalidParty_5

SiliconFrontier_Dialogue_InvalidParty_16:
# 490 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilitySpecies
# 491 "data/scripts/silicon_frontier/general.pory"
	call RestrictedSparring_Dialogue_EligibilityType
# 492 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_EligibilityItem
	goto SiliconFrontier_Dialogue_InvalidParty_5


SiliconFrontier_Script_AdjustPartyQuit::
# 502 "data/scripts/silicon_frontier/general.pory"
	call SiliconFrontier_Dialogue_AdjustPartyQuit
# 503 "data/scripts/silicon_frontier/general.pory"
	goto SiliconFrontier_Script_QuitAttendant
	return


SiliconFrontier_Script_FacePlayerUp::
# 508 "data/scripts/silicon_frontier/general.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
	return


SiliconFroniter_Dialogue_AskMenu_Text_0:
# 35 "data/scripts/silicon_frontier/general.pory"
	.string "Start Challenge$"

SiliconFroniter_Dialogue_AskMenu_Text_1:
# 35 "data/scripts/silicon_frontier/general.pory"
	.string "Info$"

SiliconFroniter_Dialogue_AskMenu_Text_2:
# 35 "data/scripts/silicon_frontier/general.pory"
	.string "Never mind.$"

SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_0:
# 57 "data/scripts/silicon_frontier/general.pory"
	.string "Rules$"

SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_1:
# 57 "data/scripts/silicon_frontier/general.pory"
	.string "Pokemon Allowed$"

SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_2:
# 57 "data/scripts/silicon_frontier/general.pory"
	.string "Battle Points$"

SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_3:
# 57 "data/scripts/silicon_frontier/general.pory"
	.string "Saving$"

SiliconFrontier_Dialogue_ExplainFacilityMenu_Text_4:
# 57 "data/scripts/silicon_frontier/general.pory"
	.string "Bosses$"

SiliconFrontier_Script_StartBattle_Text_0:
# 229 "data/scripts/silicon_frontier/general.pory"
	.string "{STR_VAR_1}$"

SiliconFrontier_Script_TryShowRouletteData_Text_0:
# 284 "data/scripts/silicon_frontier/general.pory"
	.string "Roulette Info$"

SiliconFrontier_Script_TryShowQuitMenuOption_Text_0:
# 293 "data/scripts/silicon_frontier/general.pory"
	.string "Quit$"

SiliconFrontier_Script_TryShowQuitMenuOption_Text_1:
# 297 "data/scripts/silicon_frontier/general.pory"
	.string "Leave$"

SiliconFrontier_Script_TryShowHeal_Text_0:
# 314 "data/scripts/silicon_frontier/general.pory"
	.string "Heal$"

SiliconFrontier_Script_TryShowRecord_Text_0:
# 322 "data/scripts/silicon_frontier/general.pory"
	.string "Record$"

SiliconFrontier_Script_BattleMenu_Text_0:
# 337 "data/scripts/silicon_frontier/general.pory"
	.string "Continue$"

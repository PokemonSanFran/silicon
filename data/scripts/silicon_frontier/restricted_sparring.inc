RestrictedSparring_Script_HandleHealsBeforeChallenge::
# 3 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 4 "data/scripts/silicon_frontier/restricted_sparring.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_SPARRING
	goto_if_eq RestrictedSparring_Script_HandleHealsBeforeChallenge_1
# 10 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative SiliconFrontier_EmptyRemainingHeals
	return

RestrictedSparring_Script_HandleHealsBeforeChallenge_1:
# 6 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative SiliconFrontier_ResetRemainingHeals
	return


RestrictedSparring_Script_AskHeal::
# 16 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative Buffer_SiliconFrontier_GetRemainingHeals
# 17 "data/scripts/silicon_frontier/restricted_sparring.pory"
	call RestrictedSparring_Dialogue_YouHaveHeals
# 18 "data/scripts/silicon_frontier/restricted_sparring.pory"
	compare VAR_RESULT, YES
	goto_if_eq RestrictedSparring_Script_AskHeal_2
RestrictedSparring_Script_AskHeal_1:
# 29 "data/scripts/silicon_frontier/restricted_sparring.pory"
	goto SiliconFrontier_Script_BattleMenu
	return

RestrictedSparring_Script_AskHeal_2:
# 20 "data/scripts/silicon_frontier/restricted_sparring.pory"
	setflag FLAG_TEMP_12
# 21 "data/scripts/silicon_frontier/restricted_sparring.pory"
	playse SE_USE_ITEM
# 22 "data/scripts/silicon_frontier/restricted_sparring.pory"
	bypass_healblock
# 23 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative SiliconFrontier_DecreaseRemainingHeals
# 24 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative Script_SiliconFrontier_GetRemainingHeals
# 25 "data/scripts/silicon_frontier/restricted_sparring.pory"
	call RestrictedSparring_Dialogue_YouHaveHealed
# 26 "data/scripts/silicon_frontier/restricted_sparring.pory"
	waitse
# 27 "data/scripts/silicon_frontier/restricted_sparring.pory"
	closemessage
	goto RestrictedSparring_Script_AskHeal_1


RestrictedSparring_Script_AskQuit::
# 34 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative SiliconFrontier_BufferCurrentStreakString
# 35 "data/scripts/silicon_frontier/restricted_sparring.pory"
	call RestrictedSparring_Dialogue_YouHaveWon
# 37 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative BufferCurrentChallengeType
# 38 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative SiliconFrontier_BufferCurrentSparringType
# 39 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative SiliconFrontier_BufferLongestStreakString
# 40 "data/scripts/silicon_frontier/restricted_sparring.pory"
	call RestrictedSparring_Dialogue_YourRecordIs
# 42 "data/scripts/silicon_frontier/restricted_sparring.pory"
	goto_if_eq VAR_RESULT, YES, SiliconFrontier_Script_LossBattle
# 43 "data/scripts/silicon_frontier/restricted_sparring.pory"
	goto SiliconFrontier_Script_BattleMenu
	return


RestrictedSparring_Script_PickSparringType::
# 48 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 49 "data/scripts/silicon_frontier/restricted_sparring.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_SPARRING
	goto_if_eq RestrictedSparring_Script_PickSparringType_2
# 76 "data/scripts/silicon_frontier/restricted_sparring.pory"
	setvar VAR_RESULT, SPARRING_TYPE_COUNT
RestrictedSparring_Script_PickSparringType_1:
# 78 "data/scripts/silicon_frontier/restricted_sparring.pory"
	callnative SiliconFrontier_SetCurrentChallengeSparringTypeFromVarResult
	return

RestrictedSparring_Script_PickSparringType_2:
# 51 "data/scripts/silicon_frontier/restricted_sparring.pory"
	msgbox RestrictedSparring_Script_PickSparringType_Text_0, , SPEAKER_RESTRICTED_SPARRING
# 52 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_1, SPARRING_TYPE_NORMAL
# 53 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_2, SPARRING_TYPE_FIGHTING
# 54 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_3, SPARRING_TYPE_FLYING
# 55 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_4, SPARRING_TYPE_POISON
# 56 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_5, SPARRING_TYPE_GROUND
# 57 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_6, SPARRING_TYPE_ROCK
# 58 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_7, SPARRING_TYPE_BUG
# 59 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_8, SPARRING_TYPE_GHOST
# 60 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_9, SPARRING_TYPE_STEEL
# 61 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_10, SPARRING_TYPE_FIRE
# 62 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_11, SPARRING_TYPE_WATER
# 63 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_12, SPARRING_TYPE_GRASS
# 64 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_13, SPARRING_TYPE_ELECTRIC
# 65 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_14, SPARRING_TYPE_PSYCHIC
# 66 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_15, SPARRING_TYPE_ICE
# 67 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_16, SPARRING_TYPE_DRAGON
# 68 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_17, SPARRING_TYPE_DARK
# 69 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_18, SPARRING_TYPE_FAIRY
# 70 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultipush RestrictedSparring_Script_PickSparringType_Text_19, MULTI_B_PRESSED
# 71 "data/scripts/silicon_frontier/restricted_sparring.pory"
	dynmultistack 0, 0, FALSE, 3, TRUE, 0, NULL
# 72 "data/scripts/silicon_frontier/restricted_sparring.pory"
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SiliconFrontier_Script_QuitAttendant
	goto RestrictedSparring_Script_PickSparringType_1


RestrictedSparring_Script_PickSparringType_Text_0:
# 51 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Which type do you want to register with?$"

RestrictedSparring_Script_PickSparringType_Text_1:
# 52 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Normal$"

RestrictedSparring_Script_PickSparringType_Text_2:
# 53 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Fighting$"

RestrictedSparring_Script_PickSparringType_Text_3:
# 54 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Flying$"

RestrictedSparring_Script_PickSparringType_Text_4:
# 55 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Poison$"

RestrictedSparring_Script_PickSparringType_Text_5:
# 56 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Ground$"

RestrictedSparring_Script_PickSparringType_Text_6:
# 57 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Rock$"

RestrictedSparring_Script_PickSparringType_Text_7:
# 58 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Bug$"

RestrictedSparring_Script_PickSparringType_Text_8:
# 59 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Ghost$"

RestrictedSparring_Script_PickSparringType_Text_9:
# 60 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Steel$"

RestrictedSparring_Script_PickSparringType_Text_10:
# 61 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Fire$"

RestrictedSparring_Script_PickSparringType_Text_11:
# 62 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Water$"

RestrictedSparring_Script_PickSparringType_Text_12:
# 63 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Grass$"

RestrictedSparring_Script_PickSparringType_Text_13:
# 64 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Electric$"

RestrictedSparring_Script_PickSparringType_Text_14:
# 65 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Psychic$"

RestrictedSparring_Script_PickSparringType_Text_15:
# 66 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Ice$"

RestrictedSparring_Script_PickSparringType_Text_16:
# 67 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Dragon$"

RestrictedSparring_Script_PickSparringType_Text_17:
# 68 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Dark$"

RestrictedSparring_Script_PickSparringType_Text_18:
# 69 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Fairy$"

RestrictedSparring_Script_PickSparringType_Text_19:
# 70 "data/scripts/silicon_frontier/restricted_sparring.pory"
	.string "Never mind.$"

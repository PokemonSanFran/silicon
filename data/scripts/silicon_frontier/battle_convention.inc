SiliconFrontier_Script_TryFactorySwap::
# 3 "data/scripts/silicon_frontier/battle_convention.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 4 "data/scripts/silicon_frontier/battle_convention.pory"
	compare VAR_TEMP_F, SILICON_FACILITY_FACTORY
	goto_if_ne SiliconFrontier_Script_TryFactorySwap_2
# 8 "data/scripts/silicon_frontier/battle_convention.pory"
	call SiliconFrontier_Script_TryFactoryReset
# 9 "data/scripts/silicon_frontier/battle_convention.pory"
	callnative SiliconFrontier_SetFactoryNext
# 11 "data/scripts/silicon_frontier/battle_convention.pory"
	callnative SiliconFrontier_GetLastChallengeStreakLength
# 12 "data/scripts/silicon_frontier/battle_convention.pory"
	compare VAR_RESULT, 0
	goto_if_eq SiliconFrontier_Script_TryFactorySwap_5
# 17 "data/scripts/silicon_frontier/battle_convention.pory"
	callnative Script_SiliconFroniter_IsCurrentChallengeTypeMulti
# 18 "data/scripts/silicon_frontier/battle_convention.pory"
	compare VAR_TEMP_E, FALSE
	goto_if_eq SiliconFrontier_Script_TryFactorySwap_8
# 24 "data/scripts/silicon_frontier/battle_convention.pory"
	call BattleConvention_Dialogue_OfferSwapMulti
SiliconFrontier_Script_TryFactorySwap_7:
# 26 "data/scripts/silicon_frontier/battle_convention.pory"
	compare VAR_RESULT, NO
	goto_if_eq SiliconFrontier_Script_TryFactorySwap_12
# 30 "data/scripts/silicon_frontier/battle_convention.pory"
	closemessage
# 31 "data/scripts/silicon_frontier/battle_convention.pory"
	callnative SiliconFrontier_BufferFactoryNextNames
# 32 "data/scripts/silicon_frontier/battle_convention.pory"
	msgbox SiliconFrontier_Script_TryFactorySwap_Text_0
# 33 "data/scripts/silicon_frontier/battle_convention.pory"
	fadescreen FADE_TO_BLACK
# 34 "data/scripts/silicon_frontier/battle_convention.pory"
	factory_swapmons
# 35 "data/scripts/silicon_frontier/battle_convention.pory"
	waitstate
# 36 "data/scripts/silicon_frontier/battle_convention.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SiliconFrontier_Script_TryFactorySwap_15
SiliconFrontier_Script_TryFactorySwap_14:
# 40 "data/scripts/silicon_frontier/battle_convention.pory"
	goto SiliconFrontier_Script_StartBattle
	return

SiliconFrontier_Script_TryFactorySwap_2:
	return

SiliconFrontier_Script_TryFactorySwap_5:
	return

SiliconFrontier_Script_TryFactorySwap_8:
# 20 "data/scripts/silicon_frontier/battle_convention.pory"
	call BattleConvention_Dialogue_OfferSwapSingle
	goto SiliconFrontier_Script_TryFactorySwap_7

SiliconFrontier_Script_TryFactorySwap_12:
	return

SiliconFrontier_Script_TryFactorySwap_15:
# 38 "data/scripts/silicon_frontier/battle_convention.pory"
	factory_setswapped
	goto SiliconFrontier_Script_TryFactorySwap_14


SiliconFrontier_Script_TryFactoryReset::
# 45 "data/scripts/silicon_frontier/battle_convention.pory"
	callnative Script_SiliconFrontier_ShouldFactoryResetParty
# 46 "data/scripts/silicon_frontier/battle_convention.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SiliconFrontier_Script_TryFactoryReset_2
# 50 "data/scripts/silicon_frontier/battle_convention.pory"
	callnative SiliconFrontier_TryResetSavedFactoryMons
# 51 "data/scripts/silicon_frontier/battle_convention.pory"
	buffernumberstring STR_VAR_1, SILICON_FRONTIER_CONVENTION_RESET_POINT
# 52 "data/scripts/silicon_frontier/battle_convention.pory"
	callnative SiliconFrontier_GetLastChallengeStreakLength
# 53 "data/scripts/silicon_frontier/battle_convention.pory"
	compare VAR_RESULT, 0
	goto_if_eq SiliconFrontier_Script_TryFactoryReset_5
SiliconFrontier_Script_TryFactoryReset_4:
# 58 "data/scripts/silicon_frontier/battle_convention.pory"
	msgbox SiliconFrontier_Script_TryFactoryReset_Text_1
# 59 "data/scripts/silicon_frontier/battle_convention.pory"
	closemessage
	return

SiliconFrontier_Script_TryFactoryReset_2:
	return

SiliconFrontier_Script_TryFactoryReset_5:
# 55 "data/scripts/silicon_frontier/battle_convention.pory"
	callnative BufferPartySizeForChallenge
# 56 "data/scripts/silicon_frontier/battle_convention.pory"
	msgbox SiliconFrontier_Script_TryFactoryReset_Text_0
	goto SiliconFrontier_Script_TryFactoryReset_4


SiliconFrontier_Script_TryFactorySwap_Text_0:
# 32 "data/scripts/silicon_frontier/battle_convention.pory"
	.string "You're battling against {STR_VAR_1}.$"

SiliconFrontier_Script_TryFactoryReset_Text_0:
# 56 "data/scripts/silicon_frontier/battle_convention.pory"
	.string "Your Pokemon will stay with us. Please\n"
	.string "choose {STR_VAR_2} Pokemon you will\n"
	.string "use during the Battle Convention.$"

SiliconFrontier_Script_TryFactoryReset_Text_1:
# 58 "data/scripts/silicon_frontier/battle_convention.pory"
	.string "Every {STR_VAR_1} battles at the\n"
	.string "Battle Convention, we give you a full\n"
	.string "swap.$"

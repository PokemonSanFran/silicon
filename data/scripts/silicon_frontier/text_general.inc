SiliconFrontier_Dialogue_WelcomeBackNewChallenge::
# 4 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 5 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 7 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WelcomeBackNewChallenge_2
# 9 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WelcomeBackNewChallenge_3
# 11 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WelcomeBackNewChallenge_4
# 13 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WelcomeBackNewChallenge_5
	return

SiliconFrontier_Dialogue_WelcomeBackNewChallenge_2:
# 8 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WelcomeBackNewChallenge
	return

SiliconFrontier_Dialogue_WelcomeBackNewChallenge_3:
# 10 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WelcomeBackNewChallenge
	return

SiliconFrontier_Dialogue_WelcomeBackNewChallenge_4:
# 12 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WelcomeBackNewChallenge
	return

SiliconFrontier_Dialogue_WelcomeBackNewChallenge_5:
# 14 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WelcomeBackNewChallenge
	return


SiliconFrontier_Dialogue_WelcomeBackContinueChallenge::
# 20 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 21 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 23 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WelcomeBackContinueChallenge_2
# 25 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WelcomeBackContinueChallenge_3
# 27 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WelcomeBackContinueChallenge_4
# 29 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WelcomeBackContinueChallenge_5
	return

SiliconFrontier_Dialogue_WelcomeBackContinueChallenge_2:
# 24 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WelcomeBackContinueChallenge
	return

SiliconFrontier_Dialogue_WelcomeBackContinueChallenge_3:
# 26 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WelcomeBackContinueChallenge
	return

SiliconFrontier_Dialogue_WelcomeBackContinueChallenge_4:
# 28 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WelcomeBackContinueChallenge
	return

SiliconFrontier_Dialogue_WelcomeBackContinueChallenge_5:
# 30 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WelcomeBackContinueChallenge
	return


SiliconFrontier_Dialogue_WelcomeToThe::
# 36 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 37 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 39 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WelcomeToThe_2
# 41 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WelcomeToThe_3
# 43 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WelcomeToThe_4
# 45 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WelcomeToThe_5
	return

SiliconFrontier_Dialogue_WelcomeToThe_2:
# 40 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WelcomeToThe
	return

SiliconFrontier_Dialogue_WelcomeToThe_3:
# 42 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WelcomeToThe
	return

SiliconFrontier_Dialogue_WelcomeToThe_4:
# 44 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WelcomeToThe
	return

SiliconFrontier_Dialogue_WelcomeToThe_5:
# 46 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WelcomeToThe
	return


SiliconFrontier_Dialogue_HopeToSeeYou::
# 52 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 53 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 55 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_HopeToSeeYou_2
# 57 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_HopeToSeeYou_3
# 59 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_HopeToSeeYou_4
# 61 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_HopeToSeeYou_5
	return

SiliconFrontier_Dialogue_HopeToSeeYou_2:
# 56 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_HopeToSeeYou
	return

SiliconFrontier_Dialogue_HopeToSeeYou_3:
# 58 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_HopeToSeeYou
	return

SiliconFrontier_Dialogue_HopeToSeeYou_4:
# 60 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_HopeToSeeYou
	return

SiliconFrontier_Dialogue_HopeToSeeYou_5:
# 62 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_HopeToSeeYou
	return


SiliconFrontier_Dialogue_WhatWouldYouLikeInfo::
# 68 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 69 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 71 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WhatWouldYouLikeInfo_2
# 73 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WhatWouldYouLikeInfo_3
# 75 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WhatWouldYouLikeInfo_4
# 77 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WhatWouldYouLikeInfo_5
	return

SiliconFrontier_Dialogue_WhatWouldYouLikeInfo_2:
# 72 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WhatWouldYouLikeInfo
	return

SiliconFrontier_Dialogue_WhatWouldYouLikeInfo_3:
# 74 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WhatWouldYouLikeInfo
	return

SiliconFrontier_Dialogue_WhatWouldYouLikeInfo_4:
# 76 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WhatWouldYouLikeInfo
	return

SiliconFrontier_Dialogue_WhatWouldYouLikeInfo_5:
# 78 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WhatWouldYouLikeInfo
	return


SiliconFrontier_Dialogue_ExplainFacility::
# 84 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_BufferGetFacilityName
# 85 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 86 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 88 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_ExplainFacility_2
# 90 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_ExplainFacility_3
# 92 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_ExplainFacility_4
# 94 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_ExplainFacility_5
	return

SiliconFrontier_Dialogue_ExplainFacility_2:
# 89 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_ExplainFacility
	return

SiliconFrontier_Dialogue_ExplainFacility_3:
# 91 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_ExplainFacility
	return

SiliconFrontier_Dialogue_ExplainFacility_4:
# 93 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_ExplainFacility
	return

SiliconFrontier_Dialogue_ExplainFacility_5:
# 95 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_ExplainFacility
	return


SiliconFrontier_Dialogue_YouCanCompete::
# 101 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 102 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 104 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_YouCanCompete_2
# 106 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_YouCanCompete_3
# 108 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_YouCanCompete_4
# 110 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_YouCanCompete_5
	return

SiliconFrontier_Dialogue_YouCanCompete_2:
# 105 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_YouCanCompete
	return

SiliconFrontier_Dialogue_YouCanCompete_3:
# 107 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_YouCanCompete
	return

SiliconFrontier_Dialogue_YouCanCompete_4:
# 109 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_YouCanCompete
	return

SiliconFrontier_Dialogue_YouCanCompete_5:
# 111 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_YouCanCompete
	return


SiliconFrontier_Dialogue_YouCannotCompete::
# 117 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 118 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 120 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_YouCannotCompete_2
# 122 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_YouCannotCompete_3
# 124 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_YouCannotCompete_4
# 126 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_YouCannotCompete_5
	return

SiliconFrontier_Dialogue_YouCannotCompete_2:
# 121 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_YouCannotCompete
	return

SiliconFrontier_Dialogue_YouCannotCompete_3:
# 123 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_YouCannotCompete
	return

SiliconFrontier_Dialogue_YouCannotCompete_4:
# 125 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_YouCannotCompete
	return

SiliconFrontier_Dialogue_YouCannotCompete_5:
# 127 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_YouCannotCompete
	return


SiliconFrontier_Dialogue_YouRecieveBP::
# 133 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 134 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 136 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_YouRecieveBP_2
# 138 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_YouRecieveBP_3
# 140 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_YouRecieveBP_4
# 142 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_YouRecieveBP_5
	return

SiliconFrontier_Dialogue_YouRecieveBP_2:
# 137 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_YouRecieveBP
	return

SiliconFrontier_Dialogue_YouRecieveBP_3:
# 139 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_YouRecieveBP
	return

SiliconFrontier_Dialogue_YouRecieveBP_4:
# 141 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_YouRecieveBP
	return

SiliconFrontier_Dialogue_YouRecieveBP_5:
# 143 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_YouRecieveBP
	return


SiliconFrontier_Dialogue_EveryXWins::
# 149 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 150 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 152 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_EveryXWins_2
# 154 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_EveryXWins_3
# 156 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_EveryXWins_4
# 158 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_EveryXWins_5
	return

SiliconFrontier_Dialogue_EveryXWins_2:
# 153 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_EveryXWins
	return

SiliconFrontier_Dialogue_EveryXWins_3:
# 155 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_EveryXWins
	return

SiliconFrontier_Dialogue_EveryXWins_4:
# 157 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_EveryXWins
	return

SiliconFrontier_Dialogue_EveryXWins_5:
# 159 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_EveryXWins
	return


SiliconFrontier_Dialogue_OneTimeBonus::
# 165 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 166 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 168 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_OneTimeBonus_2
# 170 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_OneTimeBonus_3
# 172 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_OneTimeBonus_4
# 174 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_OneTimeBonus_5
	return

SiliconFrontier_Dialogue_OneTimeBonus_2:
# 169 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_OneTimeBonus
	return

SiliconFrontier_Dialogue_OneTimeBonus_3:
# 171 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_OneTimeBonus
	return

SiliconFrontier_Dialogue_OneTimeBonus_4:
# 173 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_OneTimeBonus
	return

SiliconFrontier_Dialogue_OneTimeBonus_5:
# 175 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_OneTimeBonus
	return


SiliconFrontier_Dialogue_OnceYourParty::
# 181 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 182 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 184 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_OnceYourParty_2
# 186 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_OnceYourParty_3
# 188 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_OnceYourParty_4
# 190 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_OnceYourParty_5
	return

SiliconFrontier_Dialogue_OnceYourParty_2:
# 185 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_OnceYourParty
	return

SiliconFrontier_Dialogue_OnceYourParty_3:
# 187 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_OnceYourParty
	return

SiliconFrontier_Dialogue_OnceYourParty_4:
# 189 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_OnceYourParty
	return

SiliconFrontier_Dialogue_OnceYourParty_5:
# 191 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_OnceYourParty
	return


SiliconFrontier_Dialogue_DontTryToCheat::
# 198 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 199 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 201 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_DontTryToCheat_2
# 203 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_DontTryToCheat_3
# 205 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_DontTryToCheat_4
# 207 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_DontTryToCheat_5
	return

SiliconFrontier_Dialogue_DontTryToCheat_2:
# 202 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_DontTryToCheat
	return

SiliconFrontier_Dialogue_DontTryToCheat_3:
# 204 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_DontTryToCheat
	return

SiliconFrontier_Dialogue_DontTryToCheat_4:
# 206 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_DontTryToCheat
	return

SiliconFrontier_Dialogue_DontTryToCheat_5:
# 208 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_DontTryToCheat
	return


SiliconFrontier_Dialogue_WinningSilver::
# 214 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 215 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 217 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WinningSilver_2
# 219 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WinningSilver_3
# 221 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WinningSilver_4
# 223 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WinningSilver_5
	return

SiliconFrontier_Dialogue_WinningSilver_2:
# 218 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WinningSilver
	return

SiliconFrontier_Dialogue_WinningSilver_3:
# 220 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WinningSilver
	return

SiliconFrontier_Dialogue_WinningSilver_4:
# 222 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WinningSilver
	return

SiliconFrontier_Dialogue_WinningSilver_5:
# 224 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WinningSilver
	return


SiliconFrontier_Dialogue_WinningGold::
# 230 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 231 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 233 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WinningGold_2
# 235 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WinningGold_3
# 237 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WinningGold_4
# 239 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WinningGold_5
	return

SiliconFrontier_Dialogue_WinningGold_2:
# 234 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WinningGold
	return

SiliconFrontier_Dialogue_WinningGold_3:
# 236 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WinningGold
	return

SiliconFrontier_Dialogue_WinningGold_4:
# 238 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WinningGold
	return

SiliconFrontier_Dialogue_WinningGold_5:
# 240 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WinningGold
	return


SiliconFrontier_Dialogue_WhichChallenge::
# 246 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 247 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 249 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WhichChallenge_2
# 251 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WhichChallenge_3
# 253 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WhichChallenge_4
# 255 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WhichChallenge_5
	return

SiliconFrontier_Dialogue_WhichChallenge_2:
# 250 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WhichChallenge
	return

SiliconFrontier_Dialogue_WhichChallenge_3:
# 252 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WhichChallenge
	return

SiliconFrontier_Dialogue_WhichChallenge_4:
# 254 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WhichChallenge
	return

SiliconFrontier_Dialogue_WhichChallenge_5:
# 256 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WhichChallenge
	return


SiliconFrontier_Dialogue_WhichPokemon::
# 262 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 263 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 265 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WhichPokemon_2
# 267 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WhichPokemon_3
# 269 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WhichPokemon_4
# 271 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WhichPokemon_5
	return

SiliconFrontier_Dialogue_WhichPokemon_2:
# 266 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WhichPokemon
	return

SiliconFrontier_Dialogue_WhichPokemon_3:
# 268 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WhichPokemon
	return

SiliconFrontier_Dialogue_WhichPokemon_4:
# 270 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WhichPokemon
	return

SiliconFrontier_Dialogue_WhichPokemon_5:
# 272 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WhichPokemon
	return


SiliconFrontier_Dialogue_YourPartyHas::
# 278 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 279 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 281 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_YourPartyHas_2
# 283 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_YourPartyHas_3
# 285 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_YourPartyHas_4
# 287 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_YourPartyHas_5
	return

SiliconFrontier_Dialogue_YourPartyHas_2:
# 282 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_YourPartyHas
	return

SiliconFrontier_Dialogue_YourPartyHas_3:
# 284 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_YourPartyHas
	return

SiliconFrontier_Dialogue_YourPartyHas_4:
# 286 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_YourPartyHas
	return

SiliconFrontier_Dialogue_YourPartyHas_5:
# 288 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_YourPartyHas
	return


SiliconFrontier_Dialogue_IfYouReset::
# 294 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 295 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 297 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_IfYouReset_2
# 299 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_IfYouReset_3
# 301 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_IfYouReset_4
# 303 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_IfYouReset_5
	return

SiliconFrontier_Dialogue_IfYouReset_2:
# 298 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_IfYouReset
	return

SiliconFrontier_Dialogue_IfYouReset_3:
# 300 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_IfYouReset
	return

SiliconFrontier_Dialogue_IfYouReset_4:
# 302 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_IfYouReset
	return

SiliconFrontier_Dialogue_IfYouReset_5:
# 304 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_IfYouReset
	return


SiliconFrontier_Dialogue_YouCannotEnter::
# 310 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 311 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 313 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_YouCannotEnter_2
# 315 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_YouCannotEnter_3
# 317 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_YouCannotEnter_4
# 319 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_YouCannotEnter_5
	return

SiliconFrontier_Dialogue_YouCannotEnter_2:
# 314 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_YouCannotEnter
	return

SiliconFrontier_Dialogue_YouCannotEnter_3:
# 316 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_YouCannotEnter
	return

SiliconFrontier_Dialogue_YouCannotEnter_4:
# 318 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_YouCannotEnter
	return

SiliconFrontier_Dialogue_YouCannotEnter_5:
# 320 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_YouCannotEnter
	return


SiliconFrontier_Dialogue_YourPartyHasBeenHealed::
# 327 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 328 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 330 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_YourPartyHasBeenHealed_2
# 332 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_YourPartyHasBeenHealed_3
# 334 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_YourPartyHasBeenHealed_4
# 336 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_YourPartyHasBeenHealed_5
	return

SiliconFrontier_Dialogue_YourPartyHasBeenHealed_2:
# 331 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WouldYouLikeToContinue
	return

SiliconFrontier_Dialogue_YourPartyHasBeenHealed_3:
# 333 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_YourPartyHasBeenHealed
	return

SiliconFrontier_Dialogue_YourPartyHasBeenHealed_4:
# 335 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_YourPartyHasBeenHealed
	return

SiliconFrontier_Dialogue_YourPartyHasBeenHealed_5:
# 337 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_YourPartyHasBeenHealed
	return


SiliconFrontier_Dialogue_ThereWasAnError::
# 343 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 344 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 346 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_ThereWasAnError_2
# 348 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_ThereWasAnError_3
# 350 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_ThereWasAnError_4
# 352 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_ThereWasAnError_5
	return

SiliconFrontier_Dialogue_ThereWasAnError_2:
# 347 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_ThereWasAnError
	return

SiliconFrontier_Dialogue_ThereWasAnError_3:
# 349 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_ThereWasAnError
	return

SiliconFrontier_Dialogue_ThereWasAnError_4:
# 351 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_ThereWasAnError
	return

SiliconFrontier_Dialogue_ThereWasAnError_5:
# 353 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_ThereWasAnError
	return


SiliconFrontier_Dialogue_YourBattleWasRecorded::
# 359 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 360 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 362 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_YourBattleWasRecorded_2
# 364 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_YourBattleWasRecorded_3
# 366 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_YourBattleWasRecorded_4
# 368 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_YourBattleWasRecorded_5
	return

SiliconFrontier_Dialogue_YourBattleWasRecorded_2:
# 363 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_YourBattleWasRecorded
	return

SiliconFrontier_Dialogue_YourBattleWasRecorded_3:
# 365 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_YourBattleWasRecorded
	return

SiliconFrontier_Dialogue_YourBattleWasRecorded_4:
# 367 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_YourBattleWasRecorded
	return

SiliconFrontier_Dialogue_YourBattleWasRecorded_5:
# 369 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_YourBattleWasRecorded
	return


SiliconFrontier_Dialogue_CongratulationsOnYourWin::
# 375 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 376 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 378 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_CongratulationsOnYourWin_2
# 380 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_CongratulationsOnYourWin_3
# 382 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_CongratulationsOnYourWin_4
# 384 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_CongratulationsOnYourWin_5
	return

SiliconFrontier_Dialogue_CongratulationsOnYourWin_2:
# 379 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_CongratulationsOnYourWin
	return

SiliconFrontier_Dialogue_CongratulationsOnYourWin_3:
# 381 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_CongratulationsOnYourWin
	return

SiliconFrontier_Dialogue_CongratulationsOnYourWin_4:
# 383 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_CongratulationsOnYourWin
	return

SiliconFrontier_Dialogue_CongratulationsOnYourWin_5:
# 385 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_CongratulationsOnYourWin
	return


SiliconFrontier_Dialogue_ForYourWonderfulAchievement::
# 391 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 392 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 394 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_ForYourWonderfulAchievement_2
# 396 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_ForYourWonderfulAchievement_3
# 398 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_ForYourWonderfulAchievement_4
# 400 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_ForYourWonderfulAchievement_5
	return

SiliconFrontier_Dialogue_ForYourWonderfulAchievement_2:
# 395 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_ForYourWonderfulAchievement
	return

SiliconFrontier_Dialogue_ForYourWonderfulAchievement_3:
# 397 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_ForYourWonderfulAchievement
	return

SiliconFrontier_Dialogue_ForYourWonderfulAchievement_4:
# 399 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_ForYourWonderfulAchievement
	return

SiliconFrontier_Dialogue_ForYourWonderfulAchievement_5:
# 401 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_ForYourWonderfulAchievement
	return


SiliconFrontier_Dialogue_WeLookForward::
# 407 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 408 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 410 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WeLookForward_2
# 412 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WeLookForward_3
# 414 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WeLookForward_4
# 416 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WeLookForward_5
	return

SiliconFrontier_Dialogue_WeLookForward_2:
# 411 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WeLookForward
	return

SiliconFrontier_Dialogue_WeLookForward_3:
# 413 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WeLookForward
	return

SiliconFrontier_Dialogue_WeLookForward_4:
# 415 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WeLookForward
	return

SiliconFrontier_Dialogue_WeLookForward_5:
# 417 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WeLookForward
	return


SiliconFrontier_Dialogue_WeHopeContinue::
# 423 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 424 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 426 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WeHopeContinue_2
# 428 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WeHopeContinue_3
# 430 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WeHopeContinue_4
# 432 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WeHopeContinue_5
	return

SiliconFrontier_Dialogue_WeHopeContinue_2:
# 427 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WeHopeContinue
	return

SiliconFrontier_Dialogue_WeHopeContinue_3:
# 429 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WeHopeContinue
	return

SiliconFrontier_Dialogue_WeHopeContinue_4:
# 431 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WeHopeContinue
	return

SiliconFrontier_Dialogue_WeHopeContinue_5:
# 433 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WeHopeContinue
	return


SiliconFrontier_Dialogue_YouWillStop::
# 439 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 440 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 442 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_YouWillStop_2
# 444 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_YouWillStop_3
# 446 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_YouWillStop_4
# 448 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_YouWillStop_5
	return

SiliconFrontier_Dialogue_YouWillStop_2:
# 443 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_YouWillStop
	return

SiliconFrontier_Dialogue_YouWillStop_3:
# 445 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_YouWillStop
	return

SiliconFrontier_Dialogue_YouWillStop_4:
# 447 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_YouWillStop
	return

SiliconFrontier_Dialogue_YouWillStop_5:
# 449 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_YouWillStop
	return


SiliconFrontier_Dialogue_YouTurnedOff::
# 455 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 456 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 458 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_YouTurnedOff_2
# 460 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_YouTurnedOff_3
# 462 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_YouTurnedOff_4
# 464 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_YouTurnedOff_5
	return

SiliconFrontier_Dialogue_YouTurnedOff_2:
# 459 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_YouTurnedOff
	return

SiliconFrontier_Dialogue_YouTurnedOff_3:
# 461 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_YouTurnedOff
	return

SiliconFrontier_Dialogue_YouTurnedOff_4:
# 463 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_YouTurnedOff
	return

SiliconFrontier_Dialogue_YouTurnedOff_5:
# 465 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_YouTurnedOff
	return


SiliconFrontier_Dialogue_WeWillNow::
# 471 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 472 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 474 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_WeWillNow_2
# 476 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_WeWillNow_3
# 478 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_WeWillNow_4
# 480 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_WeWillNow_5
	return

SiliconFrontier_Dialogue_WeWillNow_2:
# 475 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_WeWillNow
	return

SiliconFrontier_Dialogue_WeWillNow_3:
# 477 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_WeWillNow
	return

SiliconFrontier_Dialogue_WeWillNow_4:
# 479 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_WeWillNow
	return

SiliconFrontier_Dialogue_WeWillNow_5:
# 481 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_WeWillNow
	return


SiliconFrontier_Dialogue_SaveFailed::
# 487 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 488 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 490 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_SaveFailed_2
# 492 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_SaveFailed_3
# 494 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_SaveFailed_4
# 496 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_SaveFailed_5
	return

SiliconFrontier_Dialogue_SaveFailed_2:
# 491 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_SaveFailed
	return

SiliconFrontier_Dialogue_SaveFailed_3:
# 493 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_SaveFailed
	return

SiliconFrontier_Dialogue_SaveFailed_4:
# 495 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_SaveFailed
	return

SiliconFrontier_Dialogue_SaveFailed_5:
# 497 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_SaveFailed
	return


SiliconFrontier_Dialogue_NotEnoughMons::
# 503 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 504 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 506 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_NotEnoughMons_2
# 508 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_NotEnoughMons_3
# 510 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_NotEnoughMons_4
# 512 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_NotEnoughMons_5
	return

SiliconFrontier_Dialogue_NotEnoughMons_2:
# 507 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_NotEnoughMons
	return

SiliconFrontier_Dialogue_NotEnoughMons_3:
# 509 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_NotEnoughMons
	return

SiliconFrontier_Dialogue_NotEnoughMons_4:
# 511 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_NotEnoughMons
	return

SiliconFrontier_Dialogue_NotEnoughMons_5:
# 513 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_NotEnoughMons
	return


SiliconFrontier_Dialogue_AdjustPartyQuit::
# 519 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 520 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 522 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_AdjustPartyQuit_2
# 524 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_AdjustPartyQuit_3
# 526 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_AdjustPartyQuit_4
# 528 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_AdjustPartyQuit_5
	return

SiliconFrontier_Dialogue_AdjustPartyQuit_2:
# 523 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_AdjustPartyQuit
	return

SiliconFrontier_Dialogue_AdjustPartyQuit_3:
# 525 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_AdjustPartyQuit
	return

SiliconFrontier_Dialogue_AdjustPartyQuit_4:
# 527 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_AdjustPartyQuit
	return

SiliconFrontier_Dialogue_AdjustPartyQuit_5:
# 529 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_AdjustPartyQuit
	return


SiliconFrontier_Dialogue_EligibilityEgg::
# 535 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 536 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 538 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_EligibilityEgg_2
# 540 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_EligibilityEgg_3
# 542 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_EligibilityEgg_4
# 544 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_EligibilityEgg_5
	return

SiliconFrontier_Dialogue_EligibilityEgg_2:
# 539 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_EligibilityEgg
	return

SiliconFrontier_Dialogue_EligibilityEgg_3:
# 541 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_EligibilityEgg
	return

SiliconFrontier_Dialogue_EligibilityEgg_4:
# 543 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_EligibilityEgg
	return

SiliconFrontier_Dialogue_EligibilityEgg_5:
# 545 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_EligibilityEgg
	return


SiliconFrontier_Dialogue_EligibilityLegendary::
# 550 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 551 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 553 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_EligibilityLegendary_2
# 555 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_EligibilityLegendary_3
# 557 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_EligibilityLegendary_4
# 559 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_EligibilityLegendary_5
	return

SiliconFrontier_Dialogue_EligibilityLegendary_2:
# 554 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_EligibilityLegendary
	return

SiliconFrontier_Dialogue_EligibilityLegendary_3:
# 556 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_EligibilityLegendary
	return

SiliconFrontier_Dialogue_EligibilityLegendary_4:
# 558 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_EligibilityLegendary
	return

SiliconFrontier_Dialogue_EligibilityLegendary_5:
# 560 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_EligibilityLegendary
	return


SiliconFrontier_Dialogue_EligibilitySpecies::
# 565 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 566 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 568 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_EligibilitySpecies_2
# 570 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_EligibilitySpecies_3
# 572 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_EligibilitySpecies_4
# 574 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_EligibilitySpecies_5
	return

SiliconFrontier_Dialogue_EligibilitySpecies_2:
# 569 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_EligibilitySpecies
	return

SiliconFrontier_Dialogue_EligibilitySpecies_3:
# 571 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_EligibilitySpecies
	return

SiliconFrontier_Dialogue_EligibilitySpecies_4:
# 573 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_EligibilitySpecies
	return

SiliconFrontier_Dialogue_EligibilitySpecies_5:
# 575 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_EligibilitySpecies
	return


SiliconFrontier_Dialogue_EligibilityItem::
# 580 "data/scripts/silicon_frontier/text_general.pory"
	callnative Script_SiliconFrontier_GetFacilityFromCurrentChallenge
# 581 "data/scripts/silicon_frontier/text_general.pory"
	switch VAR_TEMP_F
# 583 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_SPARRING, SiliconFrontier_Dialogue_EligibilityItem_2
# 585 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_TOWER, SiliconFrontier_Dialogue_EligibilityItem_3
# 587 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_ARCADE, SiliconFrontier_Dialogue_EligibilityItem_4
# 589 "data/scripts/silicon_frontier/text_general.pory"
	case SILICON_FACILITY_FACTORY, SiliconFrontier_Dialogue_EligibilityItem_5
	return

SiliconFrontier_Dialogue_EligibilityItem_2:
# 584 "data/scripts/silicon_frontier/text_general.pory"
	call RestrictedSparring_Dialogue_EligibilityItem
	return

SiliconFrontier_Dialogue_EligibilityItem_3:
# 586 "data/scripts/silicon_frontier/text_general.pory"
	call BattleJam_Dialogue_EligibilityItem
	return

SiliconFrontier_Dialogue_EligibilityItem_4:
# 588 "data/scripts/silicon_frontier/text_general.pory"
	call BattleStudio_Dialogue_EligibilityItem
	return

SiliconFrontier_Dialogue_EligibilityItem_5:
# 590 "data/scripts/silicon_frontier/text_general.pory"
	call BattleConvention_Dialogue_EligibilityItem
	return


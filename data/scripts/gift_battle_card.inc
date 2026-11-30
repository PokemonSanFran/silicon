MysteryGiftScript_BattleCard::
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	setvaddress MysteryGiftScript_BattleCard
	vgoto_if_set FLAG_MYSTERY_GIFT_DONE, MysteryGiftScript_BattleCardInfo
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	setorcopyvar VAR_RESULT, GET_CARD_BATTLES_WON
	specialvar VAR_0x8008, GetMysteryGiftCardStat
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_ne VAR_0x8008, REQUIRED_CARD_BATTLES, MysteryGiftScript_BattleCardInfo
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	lock
	faceplayer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftBattleCountCard_WonPrize
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	giveitem ITEM_POTION
	release
	setflag FLAG_MYSTERY_GIFT_DONE
	end

MysteryGiftScript_BattleCardInfo:
	lock
	faceplayer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftBattleCountCard
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftBattleCountCard:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.\p"
	.string "Your BATTLE COUNT CARD keeps\n"
	.string "track of your battle record against\l"
	.string "TRAINERS with the same CARD.\p"
	.string "Look for and battle TRAINERS who\n"
	.string "have the same CARD as you.\p"
	.string "You may check the overall rankings\n"
	.string "by reading the NEWS.\p"
	.string "Please do give it a try!$"

sText_MysteryGiftBattleCountCard_WonPrize:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.\p"
	.string "Congratulations!\p"
	.string "You have won a prize for winning\n"
	.string "three battles!\p"
	.string "We hope you will be inspired to\n"
	.string "battle some more.$"

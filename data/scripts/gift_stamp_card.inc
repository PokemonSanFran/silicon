MysteryGiftScript_StampCard::
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	setvaddress MysteryGiftScript_StampCard
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	setorcopyvar VAR_RESULT, GET_MAX_STAMPS
	specialvar VAR_0x8008, GetMysteryGiftCardStat
	setorcopyvar VAR_RESULT, GET_NUM_STAMPS
	specialvar VAR_0x8009, GetMysteryGiftCardStat
	subvar VAR_0x8008, VAR_0x8009
	buffernumberstring STR_VAR_1, VAR_0x8008
	lock
	faceplayer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftStampCard
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftStampCard:
	.string "Thank you for using the STAMP CARD\n"
	.string "System.\p"
	.string "You have {STR_VAR_1} more to collect to\n"
	.string "fill your STAMP CARD.$"

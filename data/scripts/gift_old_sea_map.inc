MysteryGiftScript_OldSeaMap::
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	setvaddress MysteryGiftScript_OldSeaMap
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	lock
	faceplayer
    // Start siliconQuests
    .if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_set FLAG_RECEIVED_OLD_SEA_MAP, OldSeaMap_Obtained
	vgoto_if_set FLAG_CAUGHT_MEW, OldSeaMap_Obtained
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	checkitem ITEM_OLD_SEA_MAP
    // Start siliconQuests
    .if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_eq VAR_RESULT, TRUE, OldSeaMap_Obtained
	vmessage sText_MysteryGiftOldSeaMapForYou
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_OLD_SEA_MAP
    // Start siliconQuests
    .if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_eq VAR_RESULT, FALSE, OldSeaMap_NoBagSpace
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	giveitem ITEM_OLD_SEA_MAP
	setflag FLAG_ENABLE_SHIP_FARAWAY_ISLAND
	setflag FLAG_RECEIVED_OLD_SEA_MAP
    // Start siliconQuests
    .if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftOldSeaMapUseAtPort
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

OldSeaMap_NoBagSpace:
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftOldSeaMapBagFull
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

OldSeaMap_Obtained:
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftOldSeaMapThankYou
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftOldSeaMapForYou:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.\p"
	.string "Let me confirm--you are {PLAYER}?\p"
	.string "We received this OLD SEA MAP\n"
	.string "addressed to you.$"

sText_MysteryGiftOldSeaMapUseAtPort:
	.string "It appears to be for use at the\n"
	.string "LILYCOVE CITY port.\p"
	.string "Why not give it a try and see what\n"
	.string "it is about?$"

sText_MysteryGiftOldSeaMapThankYou:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.$"

sText_MysteryGiftOldSeaMapBagFull:
	.string "Oh, I'm sorry, {PLAYER}.\n"
	.string "Your BAG's KEY ITEMS POCKET is full.\p"
	.string "Please store something on your PC,\n"
	.string "then come back for this.$"

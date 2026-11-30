MysteryGiftScript_SurfPichu::
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	setvaddress MysteryGiftScript_SurfPichu
	vgoto_if_unset FLAG_MYSTERY_GIFT_DONE, SurfPichu_GiveIfPossible
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	returnram

SurfPichu_GiveIfPossible:
	specialvar VAR_GIFT_PICHU_SLOT, CalculatePlayerPartyCount
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_eq VAR_GIFT_PICHU_SLOT, PARTY_SIZE, SurfPichu_FullParty
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	setflag FLAG_MYSTERY_GIFT_DONE
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vcall SurfPichu_GiveEgg
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	lock
	faceplayer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftEgg
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	release
	end

SurfPichu_FullParty:
	lock
	faceplayer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_FullParty
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

SurfPichu_GiveEgg:
	giveegg SPECIES_PICHU
	setmodernfatefulencounter VAR_GIFT_PICHU_SLOT
	setmonmetlocation VAR_GIFT_PICHU_SLOT, METLOC_FATEFUL_ENCOUNTER
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_eq VAR_GIFT_PICHU_SLOT, 1, SurfPichu_Slot1
	vgoto_if_eq VAR_GIFT_PICHU_SLOT, 2, SurfPichu_Slot2
	vgoto_if_eq VAR_GIFT_PICHU_SLOT, 3, SurfPichu_Slot3
	vgoto_if_eq VAR_GIFT_PICHU_SLOT, 4, SurfPichu_Slot4
	vgoto_if_eq VAR_GIFT_PICHU_SLOT, 5, SurfPichu_Slot5
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	return

SurfPichu_Slot1:
	setmonmove 1, 2, MOVE_SURF
	return

SurfPichu_Slot2::
	setmonmove 2, 2, MOVE_SURF
	return

SurfPichu_Slot3:
	setmonmove 3, 2, MOVE_SURF
	return

SurfPichu_Slot4:
	setmonmove 4, 2, MOVE_SURF
	return

SurfPichu_Slot5:
	setmonmove 5, 2, MOVE_SURF
	return

sText_MysteryGiftEgg:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.\p"
	.string "From the POKéMON CENTER we\n"
	.string "have a gift--a POKéMON EGG!\p"
	.string "Please raise it with love and\n"
	.string "kindness.$"

sText_FullParty:
	.string "Oh, your party appears to be full.\p"
	.string "Please come see me after storing\n"
	.string "a POKéMON on a PC.$"

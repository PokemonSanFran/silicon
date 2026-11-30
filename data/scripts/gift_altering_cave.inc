MysteryGiftScript_AlteringCave::
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	setvaddress MysteryGiftScript_AlteringCave
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	addvar VAR_ALTERING_CAVE_WILD_SET, 1
    // Start siliconQuests
    .if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_ne VAR_ALTERING_CAVE_WILD_SET, (NUM_ALTERING_CAVE_TABLES + 1), MysteryGiftScript_AlteringCave_
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	setvar VAR_ALTERING_CAVE_WILD_SET, 0
MysteryGiftScript_AlteringCave_:
	lock
	faceplayer
    // Start siliconQuests
    .if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftAlteringCave
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftAlteringCave:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.\p"
	.string "There appears to be a rumor about\n"
	.string "rare POKéMON sightings.\p"
	.string "The sightings reportedly came from\n"
	.string "the ALTERING CAVE on ROUTE 103.\p"
	.string "Perhaps it would be worthwhile for\n"
	.string "you to investigate this rumor.$"

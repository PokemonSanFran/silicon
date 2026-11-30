MysteryGiftScript_VisitingTrainer::
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	setvaddress MysteryGiftScript_VisitingTrainer
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	special ValidateEReaderTrainer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_eq VAR_RESULT, 0, MysteryGiftScript_VisitingTrainerArrived
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	lock
	faceplayer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftVisitingTrainerInstructions
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

MysteryGiftScript_VisitingTrainerArrived:
	lock
	faceplayer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysteryGiftVisitingTrainerArrived
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftVisitingTrainerInstructions:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.\p"
	.string "By holding this WONDER CARD, you\n"
	.string "may take part in a survey at a\l"
	.string "POKéMON MART.\p"
	.string "Use these surveys to invite\n"
	.string "TRAINERS to SOOTOPOLIS CITY.\p"
	.string "…Let me give you a secret\n"
	.string "password for a survey:\p"
	.string "“GIVE ME\n"
	.string "AWESOME TRAINER”\p"
	.string "Write that in on a survey and send\n"
	.string "it to the WIRELESS\l"
	.string "COMMUNICATION SYSTEM.$"

sText_MysteryGiftVisitingTrainerArrived:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.\p"
	.string "A TRAINER has arrived in\n"
	.string "SOOTOPOLIS CITY looking for you.\p"
	.string "We hope you will enjoy\n"
	.string "battling the visiting TRAINER.\p"
	.string "You may invite other TRAINERS by\n"
	.string "entering other passwords.\p"
	.string "Try looking for other passwords\n"
	.string "that may work.$"

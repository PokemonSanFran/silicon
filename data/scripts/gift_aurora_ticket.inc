MysteryGiftScript_AuroraTicket::
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	setvaddress MysteryGiftScript_AuroraTicket
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	lock
	faceplayer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_set FLAG_RECEIVED_AURORA_TICKET, AuroraTicket_Obtained
	vgoto_if_set FLAG_BATTLED_DEOXYS, AuroraTicket_Obtained
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	checkitem ITEM_AURORA_TICKET
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_eq VAR_RESULT, TRUE, AuroraTicket_Obtained
	vmessage sText_AuroraTicketForYou
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_AURORA_TICKET
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_eq VAR_RESULT, FALSE, AuroraTicket_NoBagSpace
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	giveitem ITEM_AURORA_TICKET
	setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
	setflag FLAG_RECEIVED_AURORA_TICKET
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_AuroraTicketUseAtPort
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

AuroraTicket_NoBagSpace:
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_AuroraTicketBagFull
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

AuroraTicket_Obtained:
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_AuroraTicketThankYou
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

sText_AuroraTicketForYou:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.\p"
	.string "You must be {PLAYER}.\n"
	.string "There is a ticket here for you.$"

sText_AuroraTicketUseAtPort:
	.string "It appears to be for use at the\n"
	.string "LILYCOVE CITY port.\p"
	.string "Why not give it a try and see what\n"
	.string "it is about?$"

sText_AuroraTicketThankYou:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.$"

sText_AuroraTicketBagFull:
	.string "Oh, I'm sorry, {PLAYER}.\n"
	.string "Your BAG's KEY ITEMS POCKET is full.\p"
	.string "Please store something on your PC,\n"
	.string "then come back for this.$"

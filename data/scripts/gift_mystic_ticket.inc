MysteryGiftScript_MysticTicket::
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	setvaddress MysteryGiftScript_MysticTicket
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	lock
	faceplayer
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_set FLAG_RECEIVED_MYSTIC_TICKET, MysticTicket_Obtained
	vgoto_if_set FLAG_CAUGHT_LUGIA, MysticTicket_Obtained
	vgoto_if_set FLAG_CAUGHT_HO_OH, MysticTicket_Obtained
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	checkitem ITEM_MYSTIC_TICKET
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_eq VAR_RESULT, TRUE, MysticTicket_Obtained
	vmessage sText_MysticTicketForYou
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_MYSTIC_TICKET
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vgoto_if_eq VAR_RESULT, FALSE, MysticTicket_NoBagSpace
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	giveitem ITEM_MYSTIC_TICKET
	setflag FLAG_ENABLE_SHIP_NAVEL_ROCK
	setflag FLAG_RECEIVED_MYSTIC_TICKET
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysticTicketUseAtPort
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

MysticTicket_NoBagSpace:
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysticTicketBagFull
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

MysticTicket_Obtained:
// Start siliconQuests
.if FREE_MYSTERY_GIFT == FALSE
	vmessage sText_MysticTicketThankYou
.endif //FREE_MYSTERY_GIFT
// End siliconQuests
	waitmessage
	waitbuttonpress
	release
	end

sText_MysticTicketForYou:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.\p"
	.string "You must be {PLAYER}.\n"
	.string "There is a ticket here for you.$"

sText_MysticTicketUseAtPort:
	.string "It appears to be for use at the\n"
	.string "LILYCOVE CITY port.\p"
	.string "Why not give it a try and see what\n"
	.string "it is about?$"

sText_MysticTicketThankYou:
	.string "Thank you for using the MYSTERY\n"
	.string "GIFT System.$"

sText_MysticTicketBagFull:
	.string "Oh, I'm sorry, {PLAYER}.\n"
	.string "Your BAG's KEY ITEMS POCKET is full.\p"
	.string "Please store something on your PC,\n"
	.string "then come back for this.$"

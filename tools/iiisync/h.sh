# A weapon, health or armour pickup goes to the first player who takes it: the host judges. The guest takes its copy at once and
# tells the host what the take gave (EvTaken.what/gave/before); a take of a pickup the host had already given away comes back to the
# guest as EV_TAKEBACK and the guest's game takes back what it gave (ApplyTaken / GuestLosesPickup, coop_world.cpp). Cash, hidden
# packages, shop weapons, bribes and adrenaline keep their own rules (scn_cash_both_take, scn_pickup_guest).

scn_pickup_first_taker(){	# an uzi 6 m from the host: the host steps on it, the guest on its copy 0.3 s later while the host's word of it is held (COOP_EVDELAY on the host): the host was first, the guest's uzi goes again
	RUN -t 40 -d "guest:pickup taken back, the host gave it away first: model [0-9]+ weapon" -h "COOP_PICKSPAWN=+1000 COOP_TELEPORT2=1306,-875,15 COOP_TELEPORT2_AT=+5000 COOP_EVDELAY=6000" -g "COOP_PICKLISTSTOP=+2500 COOP_TELEPORT2=1306.8,-874.2,15 COOP_TELEPORT2_AT=+5300"
	EXPECT host "test: pickup .* created"
	EXPECT guest "pickup taken: model [0-9]+ at .* \\(gave kind 3: "	# the guest collected it too, and said what it gave
	EXPECT host "guest took pickup model [0-9]+ at .* the host had already given away: taken back \\(kind 3"
	EXPECT guest "pickup taken back, the host gave it away first: model [0-9]+ weapon [0-9]+ \\(ammo [0-9]+\\) removed"	# a new game's guest had no uzi: it goes
	REJECT host "guest took pickup model [0-9]+ at .*\\(guest wanted now"	# not counted as the guest's
}

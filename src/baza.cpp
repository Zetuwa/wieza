#include <iostream>
#include "h/dialogue.h"
#include "h/colors.h"
#include "h/global.h"

std::vector<item> swords;
std::vector<item> shields;
std::vector<item> dep_swords;
std::vector<item> dep_shields;
std::vector<item> pots;
std::vector<item> player_eq;
std::vector<item> mob_eq;
std::vector<staty> mobs;
std::vector<staty> boss;
std::vector<status> reforge_status;
std::vector<status> stat_baseus;
std::vector<status> player_status;
std::vector<status> mob_status;
tracker gold_earned;
tracker gold_spent;
tracker battles_fought;
tracker battles_won;
tracker escapes;

std::vector<tracker*> trackers = {
	&gold_earned,
	&gold_spent,
	&battles_fought,
	&battles_won,
	&escapes
};

bool shop_ref = false;

bool event5_done = false , event5_ip = false, event10_done = false, event10_ip = false;

void baza_init(staty& player)
{

	player.set_name("glupek");
	player.set_hp(10);
	player.set_max_hp(10);
	player.set_atk(1);
	player.set_gold(10);
	player.set_pots(0);
	player.set_count(0);
	player.set_level(1);
	player.set_steps(0);
	player.set_steps_remaining(300);
	player.set_subtype_name("");

	swords.clear();
	shields.clear();
	pots.clear();
	player_eq.clear();
	mobs.clear();
	trackers.clear();
	reforge_status.clear();

	status_init();
	
	// swords

	item sw_0;
	sw_0.set_name("Nic");
	swords.push_back(sw_0);

	// shields

	item sh_0;
	sh_0.set_name("Nic");
	shields.push_back(sh_0);

	// pots

	item empty_potion;
	empty_potion.set_name("Pusta butelka");
	pots.push_back(empty_potion);

	item hp_potion;
	hp_potion.set_name("Potka HP");
	hp_potion.set_name_rand("Zwykla potka leczaca");
	hp_potion.set_name_ref("");
	hp_potion.set_id(1);
	hp_potion.set_price(10);
	hp_potion.set_sell_price(5);
	hp_potion.set_stat_base(0);
	pots.push_back(hp_potion);

	item save_potion;
	save_potion.set_name("Savegamium");
	save_potion.set_name_rand("Potka pozwalajaca na chwilowe zatrzymanie w czasie");
	save_potion.set_name_ref("");
	save_potion.set_id(2);
	save_potion.set_price(200);
	save_potion.set_sell_price(100);
	save_potion.set_stat_base(0);
	pots.push_back(save_potion);

	item gold_potion;
	gold_potion.set_name("Corvus");
	gold_potion.set_name_rand("Potka wyostrzajaca wzrok na swiecidelka");
	gold_potion.set_name_ref("");
	gold_potion.set_id(3);
	gold_potion.set_price(100);
	gold_potion.set_sell_price(25);
	gold_potion.set_stat_base(0);
	pots.push_back(gold_potion);

	item dmg_to_gold;
	dmg_to_gold.set_name("Huitzipochtli");
	dmg_to_gold.set_name_rand("Potka zmieniajaca przelana krew w zloto");
	dmg_to_gold.set_name_ref("");
	dmg_to_gold.set_id(4);
	dmg_to_gold.set_price(50);
	dmg_to_gold.set_sell_price(25);
	dmg_to_gold.set_stat_base(0);
	pots.push_back(dmg_to_gold);

	item fire_cure;
	fire_cure.set_name("Woda z lodowca");
	fire_cure.set_name_rand("Napoj zimny jak serce diabla");
	fire_cure.set_name_ref("");
	fire_cure.set_id(5);
	fire_cure.set_price(50);
	fire_cure.set_sell_price(50);
	fire_cure.set_stat_base(0);
	pots.push_back(fire_cure);

	item frost_cure;
	frost_cure.set_name("Filizanka wrzatku");
	frost_cure.set_name_rand("Tradycyjny napoj wysp polnocnych");
	frost_cure.set_name_ref("");
	frost_cure.set_id(6);
	frost_cure.set_price(50);
	frost_cure.set_sell_price(50);
	frost_cure.set_stat_base(0);
	pots.push_back(frost_cure);

	//player eq

	item player_eq_empty, player_eq_sword, player_eq_shield;

	player_eq_empty.set_name("Nic");
	player_eq.push_back(player_eq_empty);

	player_eq_sword.set_name("Nic");
	player_eq.push_back(player_eq_sword);

	player_eq_shield.set_name("Nic");
	player_eq.push_back(player_eq_shield);


	item mob_eq_empty, mob_eq_sword, mob_eq_shield;

	mob_eq_empty.set_name("Nic");
	mob_eq.push_back(mob_eq_empty);

	mob_eq_sword.set_name("Nic");
	mob_eq.push_back(mob_eq_sword);

	mob_eq_shield.set_name("Nic");
	mob_eq.push_back(mob_eq_shield);


	staty echo;
	echo.set_name(MAGENTA + "Echo" + RESET);
	echo.set_type(1);
	echo.set_subtype(0);
	echo.set_count(0);
	echo.set_subtype_name("");
	boss.push_back(echo);

	staty sk;
	sk.set_name(SK_NAME);
	sk.set_type(2);
	sk.set_subtype(0);
	sk.set_count(0);
	sk.set_subtype_name("");
	boss.push_back(sk);

	// trackers

	gold_earned.set_name("Zdobyty gold");
	gold_earned.set_value(0);
	gold_spent.set_name("Wydany gold");
	gold_spent.set_value(0);
	trackers.push_back(&gold_earned);
	trackers.push_back(&gold_spent);

	battles_fought.set_name("Odbyte ekspedycje");
	battles_fought.set_value(0);
	battles_won.set_name("Wygrane pojedynki");
	battles_won.set_value(0);
	escapes.set_name("Ucieczki");
	escapes.set_value(0);
	trackers.push_back(&battles_fought);
	trackers.push_back(&battles_won);
	trackers.push_back(&escapes);


	// mobs

	staty mob1, mob2, mob3;
	mob1.set_name(NAME + "Poszukiwacz" + RESET);
	mob1.set_type(1);
	mob1.set_count(0);
	enemies(player, mob1);
	mobs.push_back(mob1);

	mob2.set_name(NAME + "Lotr" + RESET);
	mob2.set_type(2);
	mob2.set_count(0);
	enemies(player, mob2);
	mobs.push_back(mob2);

	mob3.set_name(NAME + "Rycerz" + RESET);
	mob3.set_type(3);
	mob3.set_count(0);
	enemies(player, mob3);
	mobs.push_back(mob3);
}

void status_init()
{
	// active: 1 = x turns; 2 = the entire fight; 3, 4 = until changed (sword/shield)
	// v item status v

	status rs_0;
	rs_0.set_id(0);
	rs_0.set_name(CYAN + "POSPOLITY " + RESET);
	rs_0.set_value(0);
	reforge_status.push_back(rs_0);

	status rs_1, rs_2, rs_3;
	rs_1.set_id(1);
	rs_1.set_name(CYAN + "NIETUZINKOWY "+ RESET);
	rs_1.set_value(0);
	reforge_status.push_back(rs_1);

	rs_2.set_id(2);
	rs_2.set_name(CYAN + "FAJOWY " + RESET);
	rs_2.set_value(0);
	reforge_status.push_back(rs_2);

	rs_3.set_id(3);
	rs_3.set_name(RED + "EPICKI " + RESET);
	rs_3.set_value(0);
	reforge_status.push_back(rs_3);

	status fire, ice, stun;
	fire.set_id(4);
	fire.set_name(MAGENTA + "GORACY " + RESET);
	fire.set_value(0);
	reforge_status.push_back(fire);

	ice.set_id(5);
	ice.set_name(MAGENTA + "ZIMNY " + RESET);
	ice.set_value(0);
	reforge_status.push_back(ice);

	stun.set_id(6);
	stun.set_name(MAGENTA + "OSZALAMIAJACY " + RESET);
	stun.set_value(0);
	reforge_status.push_back(stun);



	// v character status v
	status s_0;
	s_0.set_name("");
	s_0.set_id(0);
	s_0.set_value(0);
	s_0.set_active(0);
	s_0.set_dur(0);
	s_0.set_dur_rem(0);
	stat_baseus.push_back(s_0);


	status s_1, s_2;
	s_1.set_name(YELLOW + "[SIKORA]" + RESET);
	s_1.set_id(1);
	s_1.set_value(0);
	s_1.set_active(2);
	s_1.set_dur(0);
	s_1.set_dur_rem(0);
	stat_baseus.push_back(s_1);

	s_2.set_name(YELLOW + "[GORACZKA ZLOTA]" + RESET);
	s_2.set_id(2);
	s_2.set_value(0);
	s_2.set_active(1);
	s_2.set_dur(5);
	s_2.set_dur_rem(5);
	stat_baseus.push_back(s_2);

	//fire
	status s_3, s_3_at, s_3_prot, s_3_c;
	s_3.set_name(RED + "[PODPALENIE]" + RESET);
	s_3.set_id(3);
	s_3.set_value(0);
	s_3.set_active(1);
	s_3.set_dur(3);
	s_3.set_dur_rem(3);
	stat_baseus.push_back(s_3);

	s_3_at.set_name(CYAN + "[DOTYK OGNIA]" + RESET);
	s_3_at.set_id(4);
	s_3_at.set_value(0);
	s_3_at.set_active(3);
	s_3_at.set_dur(0);
	s_3_at.set_dur_rem(0);
	stat_baseus.push_back(s_3_at);

	s_3_prot.set_name(BLUE + "[PLOMIENNA OCHRONA]" + RESET);
	s_3_prot.set_id(5);
	s_3_prot.set_value(0);
	s_3_prot.set_active(4);
	s_3_prot.set_dur(0);
	s_3_prot.set_dur_rem(0);
	stat_baseus.push_back(s_3_prot);

	s_3_c.set_name(GREEN + "[UGASZENIE]" + RESET);
	s_3_c.set_id(6);
	s_3_c.set_value(0);
	s_3_c.set_active(1);
	s_3_c.set_dur(1);
	s_3_c.set_dur_rem(1);
	stat_baseus.push_back(s_3_c);

	// ice
	status s_4, s_4_at, s_4_prot, s_4_c;
	s_4.set_name(RED + "[ZMROZENIE]" + RESET);
	s_4.set_id(7);
	s_4.set_value(0);
	s_4.set_active(1);
	s_4.set_dur(3);
	s_4.set_dur_rem(3);
	stat_baseus.push_back(s_4);

	s_4_at.set_name(CYAN + "[DOTYK LODU]" + RESET);
	s_4_at.set_id(8);
	s_4_at.set_value(0);
	s_4_at.set_active(3);
	s_4_at.set_dur(0);
	s_4_at.set_dur_rem(0);
	stat_baseus.push_back(s_4_at);

	s_4_prot.set_name(BLUE + "[CHLODNA OCHRONA]" + RESET);
	s_4_prot.set_id(9);
	s_4_prot.set_value(0);
	s_4_prot.set_active(4);
	s_4_prot.set_dur(0);
	s_4_prot.set_dur_rem(0);
	stat_baseus.push_back(s_4_prot);

	s_4_c.set_name(GREEN + "[ROZGRZANIE]" + RESET);
	s_4_c.set_id(10);
	s_4_c.set_value(0);
	s_4_c.set_active(1);
	s_4_c.set_dur(1);
	s_4_c.set_dur_rem(1);
	stat_baseus.push_back(s_4_c);

	//stun
	status s_5, s_5_at, s_5_prot, s_5_c;
	s_5.set_name(RED + "[OSZOLOMIENIE]" + RESET);
	s_5.set_id(11);
	s_5.set_value(0);
	s_5.set_active(1);
	s_5.set_dur(2);
	s_5.set_dur_rem(2);
	stat_baseus.push_back(s_5);

	s_5_at.set_name(CYAN + "[STALOWA PIESC]" + RESET);
	s_5_at.set_id(12);
	s_5_at.set_value(0);
	s_5_at.set_active(3);
	s_5_at.set_dur(0);
	s_5_at.set_dur_rem(0);
	stat_baseus.push_back(s_5_at);

	s_5_prot.set_name(BLUE + "[WYTRWALOSC]" + RESET);
	s_5_prot.set_id(13);
	s_5_prot.set_value(0);
	s_5_prot.set_active(4);
	s_5_prot.set_dur(0);
	s_5_prot.set_dur_rem(0);
	stat_baseus.push_back(s_5_prot);

	s_5_c.set_name(GREEN + "[POBUDKA]" + RESET);
	s_5_c.set_id(14);
	s_5_c.set_value(0);
	s_5_c.set_active(1);
	s_5_c.set_dur(1);
	s_5_c.set_dur_rem(1);
	stat_baseus.push_back(s_5_c);


	// v player and mob vectors v
	status ps_0;
	ps_0.set_name("");
	ps_0.set_id(0);
	ps_0.set_value(0);
	ps_0.set_active(0);
	ps_0.set_dur(0);
	ps_0.set_dur_rem(0);
	player_status.push_back(ps_0);

	status ms_0;
	ms_0.set_name("");
	ms_0.set_id(0);
	ms_0.set_value(0);
	ms_0.set_active(0);
	ms_0.set_dur(0);
	ms_0.set_dur_rem(0);
	mob_status.push_back(ms_0);
}
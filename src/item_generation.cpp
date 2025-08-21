#include <iostream>
#include "h/staty.h"
#include "h/dialogue.h"
#include "h/global.h"

void gen_sword(staty& player)
{
		int desc_idx = losowanie(0, dial_item_descs.size() - 1);
		int name_idx = losowanie(0, dial_sword_names.size() - 1);
		std::string name = dial_item_descs[desc_idx] + " " + dial_sword_names[name_idx];
		int stat = (losowanie(1, (10 * (player.get_level()+1))));
		if (player.get_level() >= 3) { stat = (losowanie((5 * player.get_level()), (10 * player.get_level()))); }
		int price = stat * losowanie(15, 30);
		int sell_price = price / 2;

		item new_sword;
		new_sword.set_id(swords.size());
		new_sword.set_name_rand(name);
		new_sword.set_name_ref("");
		new_sword.set_name(new_sword.get_name_ref() + new_sword.get_name_rand());
		new_sword.set_stat_base(stat);
		new_sword.set_stat_total(stat);
		new_sword.set_price(price);
		new_sword.set_sell_price(sell_price);
		
		int ref_chance = (losowanie(1, 10) + player.get_level());
		if (ref_chance >= 13)
		{
			reforge_types(player, new_sword);
			new_sword.set_price(((new_sword.get_price() * 10) * (new_sword.get_ref_id() + 1)) / 20);
		}

		swords.push_back(new_sword);
}

void new_swords(staty& player)
{
	if (swords.size() > 1) { swords.erase(swords.begin() + 1, swords.end()); }
	int items = losowanie(3, 6);
	for (int z = 0; z < items; ++z)
	{
		
		gen_sword(player);
	}
}

void gen_shield(staty& player)
{
	int desc_idx = losowanie(0, dial_item_descs.size() - 1);
	int name_idx = losowanie(0, dial_shield_names.size() - 1);
	std::string name = dial_item_descs[desc_idx] + " " + dial_shield_names[name_idx];
	int stat = (losowanie(1, (10 * (player.get_level() + 1))));
	if (player.get_level() >= 3) { stat = (losowanie((5 * player.get_level()), (10 * player.get_level()))); }

	int price = stat * losowanie(15, 30);
	int sell_price = price / 2;

	item new_shield;
	new_shield.set_id(shields.size());
	new_shield.set_name_rand(name);
	new_shield.set_name_ref("");
	new_shield.set_name(new_shield.get_name_ref() + new_shield.get_name_rand());
	new_shield.set_stat_base(stat);
	new_shield.set_stat_total(stat);
	new_shield.set_price(price);
	new_shield.set_sell_price(sell_price);
	
	int ref_chance = (losowanie(1, 10) + player.get_level());
	if (ref_chance >= 13)
	{
		reforge_types(player, new_shield);
		new_shield.set_price(((new_shield.get_price() * 10) * (new_shield.get_ref_id()+1)) / 20);
	}

	shields.push_back(new_shield);
}

void new_shields(staty& player)
{
	if (shields.size() > 1) { shields.erase(shields.begin() + 1, shields.end()); }
	int items = losowanie(3, 6);
	for (int z = 0; z < items; ++z)
	{
		
		gen_shield(player);
	}
}

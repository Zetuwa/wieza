#include <iostream>
#include <random>
#include "h/staty.h"
#include "h/global.h"
#include "h/colors.h"
#include "h/dialogue.h"


void workshop_sk_greet(staty& player)
{
	int mood = 1;
	if (player.get_hp() <= (player.get_max_hp() / 2)) mood = 2;
	switch (mood)
	{
	case 1:
	{
		int greet_idx = losowanie(0, dial_shopkeep_workshop_greet.size() - 1);
		int petname_idx = losowanie(0, dial_shopkeep_petname.size() - 1);
		int dial_idx = losowanie(0, dial_shopkeep_workshop.size() - 1);
		int tone_idx = losowanie(0, dial_tone.size() - 1);
		std::cout << dial_shopkeep_workshop_greet[greet_idx] << ", " << PLAYERNAME << dial_shopkeep_petname[petname_idx] << RESET << dial_shopkeep_workshop[dial_idx] << dial_tone[tone_idx] << SK_NAME << ".\n\n";
		break;
	}
	case 2:
	{
		int greet_idx = losowanie(0, dial_shopkeep_shock_greet.size() - 1);
		int petname_idx = losowanie(0, dial_shopkeep_petname.size() - 1);
		int dial_idx = losowanie(0, dial_shopkeep_workshop.size() - 1);
		int tone_idx = losowanie(0, dial_tone.size() - 1);
		std::cout << dial_shopkeep_shock_greet[greet_idx] << ", " << PLAYERNAME << dial_shopkeep_petname[petname_idx] << RESET << dial_shopkeep_workshop[dial_idx] << dial_tone[tone_idx] << SK_NAME << ".\n\n";
		break;
	}
	}
}


int losowanie_low(int min, int max)
{
	static std::mt19937 gen(std::random_device{}());

	int n = max - min + 1;
	std::vector<double> weights(n);

	for (int i = 0; i < n; ++i)
	{
		weights[i] = 1.0 / (i + 1);
	}
	std::discrete_distribution<> dist(weights.begin(), weights.end());
	return min + dist(gen);

}

int reforge_price_check(staty& player, item& shop_item)
{
	system("cls");
	if (player.get_gold() >= shop_item.get_price())
	{
		return 1;
	}
	if (player.get_gold() < shop_item.get_price())
	{
		system("cls");
		std::cout << "nie masz wystarczajaco golda, wroc jak nie bedziesz biedakiem\n\n";
		return 0;
	}
	return 1;
}


int reforge_alert(staty& player, item& reforged_item, int slot)
{
	if (reforged_item.get_ref() == 1)
	{
		system("cls");
		eq_check(player, player_eq);
		display_item(reforged_item, slot);
		//int best_ref = reforged_item.get_stat_base() + (reforged_item.get_stat_base() * 0.8);

		std::cout << "Chcesz ponownie przetopic: " << reforged_item.get_name() << " za " << YELLOW << reforged_item.get_price() << RESET << " golda.";
	
		/*
		std::cout << "\n\nJego najlepsze obecnie mozliwe przetopienie to: ";
			
			if (slot == 1) { std::cout << reforge_status[3].get_name() << "| " << RED << best_ref << RESET << " ATK."; }
			if (slot == 2) { std::cout << reforge_status[3].get_name() << "| " << BLUE << best_ref << RESET << " DEF."; }
		*/

		std::cout << "\n\nPrzetopic?\n1. Tak\n2. Nie\n\n";
		int x = 0;
		int w = walidacja(x);
			switch (w)
			{
			case 1:
			{
				if (reforged_item.get_id() == 1) { passive_status_remove(1, player_status); }
				if (reforged_item.get_id() == 2) { passive_status_remove(2, player_status); }
				system("cls");
				return 1;
			}
			case 2:
			{
				system("cls");
				return 0;
			}
			default:
			{
				std::cout << "Nieprawidlowa opcja!\n";
			}
			}
	}
	return 1;
}

int reforging(staty& player, int slot)
{
	std::string disp_color = "";
	std::string disp_stat = "";
	disp_color = slot == 1 ? RED : BLUE;
	disp_stat = slot == 1 ? " ATK" + RESET : " DEF" + RESET;

	item& reforged_item = player_eq[slot];
	if (reforge_price_check(player, reforged_item) == 0) { return 0; }
	if (reforge_alert(player, reforged_item, slot) == 0) { return 0; }
	player.set_gold(player.get_gold() - reforged_item.get_price());
	
	std::cout << "Przetopiono:\n";
	display_item(reforged_item, slot);
	std::cout << "!\n\n";
	reforge_types(player, reforged_item);

	equip_item(player, player_eq, slot, reforged_item, player_status);
	reforged_item = player_eq[slot];
	std::cout << "Nowy przedmiot to:\n";
	display_item(reforged_item, slot);
	std::cout << "!\n\n";

	return 1;
}

void reforge_types(staty& player, item& reforged_item)
{
	int reforge_type = losowanie_low(1, 100);
	int w = reforge_type < 80 ? losowanie_low(0, 3) : losowanie_low(4, 6);
	int stat = reforged_item.get_stat_base();

	reforge_status[0].set_value(losowanie((stat * 0.1), (stat * 0.2)));
	reforge_status[1].set_value(losowanie((stat * 0.3), (stat * 0.4)));
	reforge_status[2].set_value(losowanie((stat * 0.5), (stat * 0.6)));
	reforge_status[3].set_value(losowanie((stat * 0.7), (stat * 0.8)));

	reforge_status[4].set_value(losowanie((stat * 0.2), (stat * 0.3)));
	reforge_status[5].set_value(losowanie((stat * 0.2), (stat * 0.3)));
	reforge_status[6].set_value(losowanie((stat * 0.2), (stat * 0.3)));
	
	reforged_item.set_stat_ref(reforge_status[w].get_value());
	reforged_item.set_stat_total(reforged_item.get_stat_base() + reforged_item.get_stat_ref());
	reforged_item.set_sell_price((reforged_item.get_sell_price() + (reforged_item.get_sell_price() * 25) / 100));
	reforged_item.set_price((reforged_item.get_price() + (reforged_item.get_price() * 50) / 100));
	reforged_item.set_name_ref(reforge_status[w].get_name());
	reforged_item.set_name(reforge_status[w].get_name() + reforged_item.get_name_rand());
	reforged_item.set_ref(1);
	reforged_item.set_ref_id(w);
}

int reforge_menu(staty& player)
{
	reforge_status.clear();
	status_init();

	int i = 1;
	while (i == 1)
	{
		eq_check(player, player_eq);
		std::cout << "Co chcesz przetopic?\n\n";
		std::cout << "1. Przetop: " << player_eq[1].get_name() << " | " << YELLOW << player_eq[1].get_price() << " GOLDA\n" << RESET;
		std::cout << "2. Przetop: " << player_eq[2].get_name() << " | " << YELLOW << player_eq[2].get_price() << " GOLDA\n" << RESET;
		std::cout << "3. Wroc do warsztatu\n\n";
		int x = 0;
		int w = walidacja(x);
		switch (w)
		{
		case 1:
		case 2:
		{
			if (player_eq[w].get_id() == 0) { system("cls"); std::cout << "Nie masz czego przetopic!\n\n"; break; }
			system("cls");
			reforging(player, w);
			break;
		}
		case 3:
		{
			system("cls");
			return 0;
			break;
		}
		default:
		{
			std::cout << "Nieprawidlowa opcja!\n";
			break;
		}
		}
	}
}


int workshop_menu(staty& player, int& atk_cost, int& hp_cost)
{
	workshop_sk_greet(player);
	int i = 1;
	while (i == 1)
	{
		stat_check(player, player_eq, player_status);
		std::cout << "\nCo chcesz zrobic?\n\n1. Ulepsz zdrowie (+5) | " << YELLOW << hp_cost << RESET << " golda\n2. Ulepsz sile (+1) | " << YELLOW << atk_cost << RESET << " golda\n3. Kowadlo\n4. Powrot na pietro\n\n";
		int x = 0;
		int w = walidacja(x);
		switch (w)
		{
		case 1:
		{
			system("cls");
			if (player.get_gold() >= hp_cost) {
				player.set_gold(player.get_gold() - hp_cost);
				player.set_max_hp(player.get_max_hp() + 5);
				gold_spent.set_value(gold_spent.get_value() + hp_cost);
				hp_cost += 5;
				std::cout << "Jestes teraz jurniejszy! Twoje HP to " << player.get_max_hp() << "!\n\n";
			}
			else {
				std::cout << "Nie masz wystarczajaco golda, wroc jak nie bedziesz biedakiem\n\n";
			}
			break;
		}
		case 2:
		{
			system("cls");
			if (player.get_gold() >= atk_cost) {
				player.set_gold(player.get_gold() - atk_cost);
				player.set_atk(player.get_atk() + 1);
				gold_spent.set_value(gold_spent.get_value() + atk_cost);
				atk_cost += 10;
				std::cout << "Jestes teraz silniejszy! Twoj power to " << player.get_atk() << "!\n\n";
			}
			else {
				std::cout << "Nie masz wystarczajaco golda, wroc jak nie bedziesz biedakiem\n\n";
			}
			break;
		}
		case 3:
		{
			system("cls");
			reforge_menu(player);
			break;
		}
		case 4:
		{
			system("cls");
			shopkeep_farewell();
			return 0;
		}
		default:
		{
			system("cls");
			std::cout << "Nieprawidlowa opcja!\n";
			break;
		}
		}
	}
}

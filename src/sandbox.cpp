//#include <iostream>
//#include "h/staty.h"
//#include "h/dialogue.h"
//#include "h/colors.h"
//#include "h/global.h"
//
//int buy_item(staty& player, item& shop_item, int slot, std::vector<item>& shop_item_vector);
//
//int buy_potion_menu(staty& player);
//
//void shopkeep_greet(staty& player)
//{
//	int mood = 1;
//	if (player.get_hp() <= (player.get_max_hp() / 2)) mood = 2;
//	switch (mood)
//	{
//	case 1:
//	{
//		int greet_idx = losowanie(0, dial_shopkeep_greet.size() - 1);
//		int petname_idx = losowanie(0, dial_shopkeep_petname.size() - 1);
//		int dial_idx = losowanie(0, dial_shopkeep.size() - 1);
//		int tone_idx = losowanie(0, dial_tone.size() - 1);
//		std::cout << dial_shopkeep_greet[greet_idx] << ", " << PLAYERNAME << dial_shopkeep_petname[petname_idx] << RESET << dial_shopkeep[dial_idx] << dial_tone[tone_idx] << SK_NAME << ".\n\n";
//		break;
//	}
//	case 2:
//	{
//		int greet_idx = losowanie(0, dial_shopkeep_shock_greet.size() - 1);
//		int petname_idx = losowanie(0, dial_shopkeep_petname.size() - 1);
//		int dial_idx = losowanie(0, dial_shopkeep.size() - 1);
//		int tone_idx = losowanie(0, dial_tone.size() - 1);
//		std::cout << dial_shopkeep_shock_greet[greet_idx] << ", " << PLAYERNAME << dial_shopkeep_petname[petname_idx] << RESET << dial_shopkeep[dial_idx] << dial_tone[tone_idx] << SK_NAME << ".\n\n";
//		break;
//	}
//	}
//}
//
//void shopkeep_farewell()
//{
//	int farewell_idx = losowanie(0, dial_shopkeep_farewell.size() - 1);
//	int petname_idx = losowanie(0, dial_shopkeep_petname.size() - 1);
//	int tone_idx = losowanie(0, dial_tone.size() - 1);
//	std::cout << dial_shopkeep_farewell[farewell_idx] << ", " << PLAYERNAME << dial_shopkeep_petname[petname_idx] << RESET << dial_tone[tone_idx] << SK_NAME << ".\n\n";
//}
//
//void shop_refresh(staty& player)
//{
//	if (!shop_ref)
//	{
//		shopkeep_greet(player);
//		new_swords(player);
//		new_shields(player);
//		for (auto& sword : dep_swords)
//		{
//			sword.set_name(sword.get_name_ref() + sword.get_name_rand());
//			swords.push_back(sword);
//		}
//		for (auto& shield : dep_shields)
//		{
//			shield.set_name(shield.get_name_ref() + shield.get_name_rand());
//			shields.push_back(shield);
//		}
//		shop_ref = true;
//	}
//	else
//	{
//		int greet_idx = losowanie(0, dial_shopkeep_return_greet.size() - 1);
//		int petname_idx = losowanie(0, dial_shopkeep_petname.size() - 1);
//		int tone_idx = losowanie(0, dial_tone.size() - 1);
//		std::cout << dial_shopkeep_return_greet[greet_idx] << ", " << PLAYERNAME << dial_shopkeep_petname[petname_idx] << RESET << dial_tone[tone_idx] << SK_NAME << ".\n\n";
//	}
//}
//
//
//int deposit_menu(staty& player, item& shop_item, int slot)
//{
//	eq_check(player, player_eq);
//	std::vector<item>& shop_item_vector = slot == 1 ? swords : shields;
//	std::vector<item>& dep_item_vector = slot == 1 ? dep_swords : dep_shields;
//	std::cout << "\nRezerwujesz przedmiot: ";
//	display_shop_item(shop_item, slot);
//	std::cout << " za " << YELLOW << shop_item.get_price()/2 << " GOLDA" << RESET << "\n\n1. Zarezerwuj\n2. Wroc do sklepa\n\n";
//	int x = 0;
//	int w = walidacja(x);
//	switch (w)
//	{
//	case 1:
//	{
//		system("cls");
//		player.set_gold(player.get_gold() - (shop_item.get_price() / 2));
//		shop_item.set_price(shop_item.get_price() / 2);
//		shop_item.set_dep(1);
//		std::cout << "Zarezerwowano: " << shop_item.get_name() << "!\n\n";
//		dep_item_vector.push_back(shop_item);
//		dep_item_vector.erase(
//			std::remove_if(dep_item_vector.begin(), dep_item_vector.end(),
//				[&](const item& i) { return i.get_id() == shop_item.get_id(); }),
//		dep_item_vector.end());
//		return 1;
//	}
//	case 2:
//	{
//		system("cls");
//		return 0;
//	}
//	default:
//	{
//		std::cout << "miales wybrac jedno z 3 cymbale\n";
//		break;
//	}
//	}
//}
//
//int deposit_take(staty& player, item& shop_item, int slot)
//{
//	while (true)
//	{
//		std::string disp_color = "";
//		std::string disp_stat = "";
//		disp_color = slot == 1 ? RED : BLUE;
//		disp_stat = slot == 1 ? " ATK" + RESET : " DEF" + RESET;
//		std::vector<item>& shop_item_vector = slot == 1 ? swords : shields;
//		std::vector<item>& dep_item_vector = slot == 1 ? dep_swords : dep_shields;
//		eq_check(player, player_eq);
//		std::cout << "\nDepozyt: " << shop_item.get_name() << " | " << YELLOW << shop_item.get_price() << RESET << " golda, ";
//		std::cout << disp_color << shop_item.get_stat_total() << disp_stat << "\n";
//		std::cout << "\nCo chcesz zrobic?\n\n1. Wykup przedmiot\n2. Wyciagnij pieniadze z depozytu\n3. Wroc do sklepu\n\n";
//		int x = 0;
//		int w = walidacja(x);
//		switch (w)
//		{
//		case 1:
//		{
//			if (player.get_gold() < shop_item.get_price()) { system("cls"); std::cout << "Nie stac cie na wykupienie!\n\n"; break; }
//			else
//			{
//				system("cls");
//				shop_item.set_dep(0);
//				player.set_gold(player.get_gold() + shop_item.get_price());
//				shop_item.set_price(shop_item.get_price() * 2);
//				buy_item(player, shop_item, slot, shop_item_vector);
//
//				dep_item_vector.erase(
//					std::remove_if(dep_item_vector.begin(), dep_item_vector.end(),
//						[&](const item& i) { return i.get_id() == shop_item.get_id(); }),
//					dep_item_vector.end()
//				);
//				shop_item_vector.erase(
//					std::remove_if(shop_item_vector.begin(), shop_item_vector.end(),
//						[&](const item& i) { return i.get_id() == shop_item.get_id(); }),
//					shop_item_vector.end()
//				);
//				return 0;
//			}
//		}
//		case 2:
//		{
//			system("cls");
//			player.set_gold(player.get_gold() + shop_item.get_price());
//			shop_item.set_price(shop_item.get_price() * 2);
//			shop_item.set_dep(0);
//			std::cout << SK_NAME << " zwrocil ci " << YELLOW << shop_item.get_price() / 2 << RESET << " golda za: " << shop_item.get_name() << "!\n\n";
//			dep_item_vector.erase(
//				std::remove_if(dep_item_vector.begin(), dep_item_vector.end(),
//					[&](const item& i) { return i.get_id() == shop_item.get_id(); }),
//				dep_item_vector.end()
//			);
//			return 0;
//		}
//		case 3:
//		{
//			system("cls");
//			return false;
//		}
//		default:
//		{
//			std::cout << "Nieprawidlowa opcja!\n";
//			break;
//		}
//		}
//	}
//	return 0;
//}
//
//
//
//int price_validate(staty& player, item& shop_item, int slot)
//{
//	if (shop_item.get_dep() == 1)
//	{
//		system("cls");
//		if (deposit_take(player, shop_item, slot) == 1) {
//			return 2;
//		}
//		else
//		{
//			return 0;
//		}
//	}
//	if (player.get_gold() >= shop_item.get_price())
//	{
//		return 1;
//	}
//	if (player.get_gold() >= shop_item.get_price() / 2)
//	{
//		system("cls");
//		deposit_menu(player, shop_item, slot);
//		return 0;
//	}
//
//	if (player.get_gold() < shop_item.get_price())
//	{
//		system("cls");
//		std::cout << "nie masz wystarczajaco golda, wroc jak nie bedziesz biedakiem\n\n";
//		return 0;
//	}
//	return 1;
//}
//
//int price_check(staty player, item shop_item)
//{
//	if (shop_item.get_dep() == 1) { std::cout << GREEN << "[ZAREZERWOWANE] " << RESET; return 3; }
//	if (shop_item.get_price() <= player.get_gold()) { return 0; }
//	if ((shop_item.get_price() / 2) <= player.get_gold()) { std::cout << CYAN << "[DO REZERWACJI] " << RESET; return 1; }
//	if ((shop_item.get_price() / 2) > player.get_gold()) { std::cout << RED << "[ZA DROGIE] " << RESET; return 2; }
//	return -1;
//}
//
//
//int buy_item(staty& player, item& shop_item, int slot, std::vector<item>& shop_item_vector)
//{
//	if (player_eq[slot].get_stat_total() > 0)
//	{
//		player.set_gold(player.get_gold() + player_eq[slot].get_sell_price());
//		std::cout << SK_NAME << " zwrocil ci " << YELLOW << player_eq[slot].get_sell_price() << RESET << " za " << player_eq[slot].get_name() << "!\n\n";
//		shop_item_vector.push_back(player_eq[slot]);
//	}
//	player.set_gold(player.get_gold() - shop_item.get_price());
//	gold_spent.set_value(gold_spent.get_value() + shop_item.get_price());
//	unequip_item(player, player_eq, slot, player_status);
//	equip_item(player, player_eq, slot, shop_item, player_status);
//	std::cout << "Kupiles " << shop_item.get_name() << "!\n\n";
//	return 0;
//}
//
//int buy_item_list(staty& player, std::vector<item>& shop_item_vector, int slot)
//{
//	while (true)
//	{
//		eq_check(player, player_eq);
//
//		std::string disp_name = "";
//		disp_name = slot == 1 ? "Bronie" : "Oslony";
//
//		std::cout << disp_name << ":\n\n";
//		for (int i = 1; i < shop_item_vector.size(); ++i)
//		{
//			item item = shop_item_vector[i];
//			price_check(player, item);
//			std::cout << i << ". ";
//			display_shop_item(item, slot);
//			std::cout << "\n";
//		}
//		std::cout << "\nwez se przedmiot, albo kliknij " << shop_item_vector.size() << " zeby wrocic do sklepu\n\n";
//
//		int w = 0;
//		do
//		{
//			int x = 0;
//			w = walidacja(x);
//			if (w == shop_item_vector.size()) { system("cls"); return false; }
//			if (w >= 1 && w < shop_item_vector.size()) { break; }
//			std::cout << "miales wybrac jedno z " << shop_item_vector.size() << " czrombel";
//		} while (true);
//
//		system("cls");
//		item& shop_item = shop_item_vector[w];
//		if (price_validate(player, shop_item, slot) == 0) { return 0; }
//		else
//		{
//			buy_item(player, shop_item, slot, shop_item_vector);
//			shop_item_vector.erase(shop_item_vector.begin() + w);
//			return 0;
//		}
//	}
//	return 0;
//}
//
//int buy_menu(staty& player)
//{
//	while (true)
//	{
//		eq_check(player, player_eq);
//		std::cout << "Co chcesz kupic mordzia?\n\n1. Bron\n2. Oslone\n3. Potki\n4. Wyjdz do menu\n\n";
//		int x = 0;
//		int w = walidacja(x);
//		switch (w)
//		{
//		case 1:
//		{
//			system("cls");
//			buy_item_list(player, swords, 1);
//			break;
//		}
//		case 2:
//		{
//			system("cls");
//			buy_item_list(player, shields, 2);
//			break;
//		}
//		case 3:
//		{
//			buy_potion_menu(player);
//			system("cls");
//			break;
//		}
//		case 4:
//		{
//			system("cls");
//			return false;
//		}
//		default:
//		{
//			std::cout << "\nMiales wybrac jedno z 3\n\n";
//			break;
//		}
//		}
//	}
//
//}
//
//int buy_potion_menu(staty& player)
//{
//	system("cls");
//	eq_check(player, player_eq);
//	pots_check(pots);
//	int w3;
//	int x = 0;
//	std::cout << "Potki:\n\n";
//	for (int z = 1; z < pots.size(); ++z)
//	{
//		item pot = pots[z];
//		if (pot.get_price() > player.get_gold()) { std::cout << RED << "[ZA DROGIE] " << RESET; }
//		std::cout << (z) << ". " << pot.get_name() << " | " << YELLOW << pot.get_price() << " GOLDA" << RESET << " | " << pot.get_name_rand() << "\n";
//	}
//	std::cout << "\nwez se pote, albo kliknij " << (pots.size()) << " zeby wrocic do sklepu\n\n";
//	do
//	{
//		w3 = walidacja(x);
//		if ((w3 >= 1 && w3 < pots.size()) || w3 == pots.size()) { system("cls"); break; }
//		std::cout << "miales wybrac jedno z " << pots.size() << "\n";
//	} while (true);
//
//	if (w3 >= 1 && w3 < pots.size())
//	{
//		system("cls");
//		item pot = pots[w3];
//		if (player.get_gold() < pot.get_price()) { system("cls"); std::cout << "Nie stac cie na zadne potki!\n\n"; return 0; }
//		eq_check(player, player_eq);
//		std::cout << "Mozesz kupic maksymalnie " << (player.get_gold() / pot.get_price()) << " potek\n\nIle chcesz ich zakupic?\n\n";
//		int pots_amount = walidacja(x);
//
//		if (pots_amount <= (player.get_gold() / pot.get_price()))
//		{
//			if (w3 == 1) { player.set_pots(player.get_pots() + pots_amount); }
//			pots[w3].set_ref(pots[w3].get_ref() + pots_amount);
//			player.set_gold(player.get_gold() - (pot.get_price() * pots_amount));
//			gold_spent.set_value(gold_spent.get_value() + (pot.get_price() * pots_amount));
//			system("cls");
//			std::cout << "Kupiles " << pots_amount << " " << pot.get_name() << "!\n\n";
//		}
//		else { system("cls"); std::cout << "Nie masz tyle zlota golodupcu!\n\n"; }
//	}
//}
//
//
//int sell_item(staty& player, item shop_item, std::vector<item>& shop_item_vector, int slot)
//{
//	eq_check(player, player_eq);
//	std::cout << "Sprzedajesz:\n";
//	display_item(shop_item, slot);
//	std::cout << "\n\n1. Sprzedaj \n2. Powrot do menu\n\n";
//	int x = 0;
//	int w = walidacja(x);
//	switch (w)
//	{
//	case 1:
//	{
//		system("cls");
//		player.set_gold(player.get_gold() + shop_item.get_sell_price());
//		unequip_item(player, player_eq, slot, player_status);
//		shop_item_vector.push_back(shop_item);
//		std::cout << "Sprzedano: " << shop_item.get_name() << "!\n\n";
//
//		return 0;
//	}
//	case 2:
//	{
//		return 0;
//	}
//	default:
//	{
//		std::cout << "Miales wybrac jedno z 2 !!!!!\n\n";
//		break;
//	}
//	}
//}
//
//int sell_menu(staty& player)
//{
//	while (true)
//	{
//		if (player_eq[1].get_stat_base() == 0 && player_eq[2].get_stat_base() == 0) { std::cout << "Nie masz nic na sprzedaz!\n\n"; return false; }
//		eq_check(player, player_eq);
//		std::cout << "Co chcesz sprzedac?\n\n1. Bron\n2. Oslone\n3. Wroc do sklepa\n\n";
//		int x = 0;
//		int w = walidacja(x);
//		switch (w)
//		{
//		case 1:
//		case 2:
//		{
//			system("cls");
//			if (player_eq[w].get_stat_base() == 0) { std::cout << "Nie masz nic na sprzedaz!\n\n"; break; }
//			std::vector<item>& shop_item_vector = w == 1 ? swords : shields;
//			sell_item(player, player_eq[w], shop_item_vector, w);
//			break;
//		}
//		case 3:
//		{
//			system("cls");
//			return false;
//		}
//		default:
//		{
//			std::cout << "\n\nWybierz jedno z 3!!!\n\n";
//			break;
//		}
//
//		}
//	}
//	return 0;
//}
//
//
//int shop(staty& player) 
//{
//	shop_refresh(player);
//
//	while (true)
//	{
//		eq_check(player, player_eq);
//
//		std::cout << "Co cie interesi?\n\n1. Kupowanie\n2. Sprzedawanie\n3. Wracaj goonowac\n\n";
//
//		int x = 0;
//		int w1 = walidacja(x);
//		switch (w1)
//		{
//		case 1:
//		{
//			system("cls");
//			buy_menu(player);
//			break;
//		}
//		case 2:
//		{
//			system("cls");
//			sell_menu(player);
//			break;
//		}
//		case 3:
//		{
//			system("cls");
//			shopkeep_farewell();
//			return false;
//		}
//		default:
//		{
//			system("cls");
//			std::cout << "miales wybrac jedno z 3 debilu\n";
//			break;
//		}
//		}
//	}
//	return 0;
//}
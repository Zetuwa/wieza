#include <iostream>
#include "h/colors.h"
#include <fstream>
#include "h/staty.h"
#include "h/global.h"

bool saved(const std::string& filename = "save.txt")
{
	std::ifstream file(filename);
	return file.good();
}

int start_menu()
{
	staty player;
	tracker battles_fought, escapes, battles_won, gold_earned, gold_spent;
	int atk_cost = 10, hp_cost = 10;

	std::cout << RED;
	std::cout << "         _________ _______  _______  _______ \n";
	std::cout << "||     /||__   __/(  ____ |/ ___   )(  ___  )\n";
	std::cout << "| )   ( |   ) (   | (    |/|/   )  || (   ) |\n";
	std::cout << "| | _ | |   | |   | (__        /   )| (___) |\n";
	std::cout << "| |( )| |   | |   |  __)      /   / |  ___  |\n";
	std::cout << "| || || |   | |   | (        /   /  | (   ) |\n";
	std::cout << "| () () |___) (___| (____/| /   (_/|| )   ( |\n";
	std::cout << "(_______)|_______/(_______/(_______/|/     ||\n\n\n\n" << RESET;

	if (!saved()) { std::cout << "1. Nowa gra\n2. Wyjscie\n\n"; }
	else { std::cout << "1. Nowa gra\n2. Kontynuuj od ostatniego zapisu\n3. Wyjście\n\n"; }

	mus_play("music/start.wav");
	int x = 0;
	int w = walidacja(x);
	while (true)
	{
		switch (w)
		{
		case 1:
		{
			baza_init(player);
			intro();
			name(player);
			menu(player, atk_cost, hp_cost);
			return 0;
		}
		case 2:
		{
			if (!saved())
			{
				system("cls");
				std::cout << "Do zobaczenia!\n\n";
				return 0;
			}
			else
			{
				system("cls");
				baza_init(player);
				load_game(player, atk_cost, hp_cost, mobs, boss, player_eq, swords, shields, pots);
				menu(player, atk_cost, hp_cost);
				return 0;
			}
		}
		case 3:
		{
			if (saved())
			{
				system("cls");
				std::cout << "Do zobaczenia!\n\n";
				return 0;
			}
			break;
		}
		default:
		{

			std::cout << "Nieprawidlowa opcja!\n";
		}
		}
	}
}
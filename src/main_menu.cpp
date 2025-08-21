#include <iostream>
#include "h/staty.h"
#include "h/colors.h"
#include "h/dialogue.h"
#include "h/global.h"

void levelling(staty& player, int& atk_cost, int& hp_cost)
{
    if (player.get_steps() >= player.get_steps_remaining())
    {
        player.set_level(player.get_level() + 1);
        player.set_steps_remaining(player.get_steps_remaining() * 2);
        std::cout << player.get_name() << " wspina sie na poziom " << player.get_level() << "! Przeciwnicy sa teraz silniejsi, a sklep ma nowe, potezniejsze przedmioty!\n\n";
        player.set_steps(0);
        save_game(player, atk_cost, hp_cost);
    }
}

void red_ledger(staty& player)
{
    system("cls");
    std::cout << "Czerwona ksiega: \n\n";
    eq_check(player, player_eq);
    std::cout << "Polowania:\n";
    for (int z1 = 0; z1 < mobs.size(); ++z1)
    {
        staty mob = mobs[z1];
        std::cout << " - " << mob.get_name() << " | Zabitych: " << mob.get_count() << ".\n";
    }
    if (boss[0].get_count() >= 1) { std::cout << " - " << boss[0].get_name() << " | Zabitych: " << boss[0].get_count() << ".\n"; }
    if (boss[1].get_count() >= 1) { std::cout << " - " << boss[1].get_name() << " | Zabitych: " << boss[1].get_count() << ".\n"; }
    std::cout << " - Lacznie: " << player.get_count() << ".\n\n";
    std::cout << "Statystyki ogolne:\n - Poziom: " << player.get_level() << ".\n - Kroki do kolejnego poziomu: " << (player.get_steps_remaining() - player.get_steps()) << ".\n";
    for (int z = 0; z < trackers.size(); ++z)
    {
        std::cout << " - " << trackers[z]->get_name() << ": " << trackers[z]->get_value() << ".\n";
    }
    w();
}

void check_event(staty& player)
{

    if (player.get_level() >= 5 && !event5_done && !event5_ip) { event5_warning(player); event5_ip = true; }
    if (player.get_level() >= 10 && !event10_done && !event10_ip) { event10_warning(player); event10_ip = true; }

}

int menu(staty& player, int& atk_cost, int& hp_cost)
{
    mus_menu();
    if (battles_fought.get_value() == 0) { std::cout << player.get_name() << " wraz z kompanem, kupcem imieniem " << SK_NAME << ", staja u progu wiezy.\n\n"; }
    else { std::cout << "Witaj z powrotem, " << player.get_name() << "!\n\n"; }
    while (true)
    {
        levelling(player, atk_cost, hp_cost);
        check_event(player);
        stat_check(player, player_eq, player_status);
        std::cout << "Gdzie teraz?\n\n1. Wspinaj sie\n2. Sklep - " << SK_NAME << "\n3. Warsztat - " << SK_NAME << "\n4. Uzyj potki\n5. Czerwona ksiega\n6. Wyjdz z gry\n\n";
        int x = 0;
        int w = walidacja(x);
        switch (w)
        {
        case 1:
        {
            system("cls");
            if (event5_ip == true) { event5_fight(player, atk_cost, hp_cost); mus_menu(); break; }
            if (event10_ip == true) { event10_fight(player, atk_cost, hp_cost); mus_menu(); break; }
            if (polowanie_menu(player, atk_cost, hp_cost) == -1) return 0;
            mus_menu();
            break;
        }
        case 2:
        {
            system("cls");
            shop(player);
            break;
        }
        case 3:
        {
            system("cls");
            workshop_menu(player, atk_cost, hp_cost);
            break;
        }
        case 4:
        {
            system("cls");
            bool combat = false;
            pots_menu(player, atk_cost, hp_cost, combat);
            break;

        }
        case 5:
        {
            red_ledger(player);
            break;
        }
        case 6:
        {
            system("cls");
            std::cout << "Wychodzisz z gry! Niezapisany postep bedzie stracony.\n\n1. Wyjdz bez zapisywania\n2. Powrot\n";
            if (pots[2].get_ref() > 0) { std::cout << "3. Zapisz gre i wyjdz\n"; }
            std::cout << "\n";
            x = 0;
            do
            {
                int w1 = walidacja(x);
                if (w1 == 1) { std::cout << "\n\nNara :D\n\n"; return 0; }
                if (w1 == 2) { std::cout << "\n\n"; break; }
                if (w1 == 3 && pots[2].get_ref() > 0) { pots[2].set_ref(pots[2].get_ref() - 1); save_game(player, atk_cost, hp_cost); std::cout << "\n\nNara :D\n\n"; return 0; }
                else { std::cout << "Nieprawidlowa opcja!\n"; }
            } while (true);
            break;
        }
        case 7:
        {
            for (int z = 0; z < 100; ++z)
            {
                std::cout << z << "\n";
                int mob_idx = losowanie(0, mobs.size() - 1);
                staty& mob = mobs[mob_idx];
                player.set_level(z);
                std::cout << "lvl gracza: " << player.get_level() << "\n\n";
                enemies(player, mob);
                stat_check(mob, mob_eq, mob_status);

				std::cout << "\n\n";
            }
            break;
        }
        case 8:
        {
            player.set_gold(1000000);
            break;
        }
        default:
            system("cls");
            std::cout << "Nieprawidlowa opcja!\n";
            break;
        }
    }
    return 0;
}

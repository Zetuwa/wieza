#include <iostream>
#include <ctime>
#include "h/staty.h"
#include "h/dialogue.h"
#include "h/colors.h"
#include "h/global.h"

int sknewitem(staty& player, staty& mob)
{
    int rand = losowanie(1, 3);
    switch (rand) 
    {
    case 1:
    {
        unequip_item(mob, mob_eq, 1, mob_status);
        swords.clear();
        new_swords(player);
        int sword_idx = losowanie(0, swords.size() - 1);
        item sword = swords[sword_idx];
        mob_item_reforge(player, sword);
        equip_item(mob, mob_eq, 1, sword, mob_status);
        std::cout << SK_NAME << " lapie nowa bron. Teraz dzierzy " << sword.get_name() << " | " << RED << sword.get_stat_total() << RESET << " ATK.\n\n";
        break;
    }
    case 2:
    {
        unequip_item(mob, mob_eq, 2, mob_status);
        shields.clear();
        new_shields(player);
        int shield_idx = losowanie(0, shields.size() - 1);
        item shield = shields[shield_idx];
        mob_item_reforge(player, shield);
        equip_item(mob, mob_eq, 2, shield, mob_status);
        std::cout << SK_NAME << " lapie nowa oslone. Teraz dzierzy " << shield.get_name() << " | " << BLUE << shield.get_stat_total() << RESET << " DEF.\n\n";
        break;
    }
    case 3:
    {
        unequip_item(mob, mob_eq, 1, mob_status);
        unequip_item(mob, mob_eq, 2, mob_status);
        shields.clear();
        new_shields(player);
        swords.clear();
        new_swords(player);
        int shield_idx = losowanie(0, shields.size() - 1);
        item shield = shields[shield_idx];
        int sword_idx = losowanie(0, swords.size() - 1);
        item sword = swords[sword_idx];
        mob_item_reforge(player, sword);
        equip_item(mob, mob_eq, 1, sword, mob_status);
        mob_item_reforge(player, shield);
        equip_item(mob, mob_eq, 2, shield, mob_status);
        std::cout << SK_NAME << " lapie nowe bron i oslone. Teraz dzierzy " << shield.get_name() << " | " << BLUE << shield.get_stat_total() << RESET << " DEF i " << sword.get_name() << " | " << RED << sword.get_stat_total() << RESET << " ATK.\n\n";
        break;
    }
    }
    return 0;
}

int skturn(staty& player, staty& mob, int& atk_cost, int& hp_cost)
{
    int w = losowanie(1, 4);
    switch (w)
    {
    case 1:
    {
        std::cout << mob.get_name() << " chybia i nie zadaje zadnych obrazen!\n\n";
        return 1;
        break;
    }
    case 2:
    {
        attack(mob, player, mob_status, player_status, mob_eq, player_eq);
        if (player.get_hp() <= 0) return 0;
        return 1;
        break;
    }
    case 3:
    {
        if (mob.get_pots() > 0 && mob.get_hp() < mob.get_max_hp())
        {
            heal(mob);
            return 1;
        }
        else
        {
            attack(mob, player, mob_status, player_status, mob_eq, player_eq);
            if (player.get_hp() <= 0) return 0;
            return 1;
        }
        break;
    }
    case 4:
    {
        sknewitem(player, mob);
        return 1;
        break;
    }
    default:
    {
        std::cout << mob.get_name() << " chybia i nie zadaje zadnych obrazen!\n\n";
        return 1;
    }
    }
}

void skdialogue(staty& player, staty& mob)
{
    int chance = losowanie(1, 4);
    int slot = losowanie(1, 2);
    if (chance > 3)
    {
        int tone1_idx; int tone2_idx; int sk_dial_idx; int player_dial_idx;
        switch (slot)
        {
        case 1:
        {
            tone1_idx = losowanie(0, dial_tone.size() - 1);
            tone2_idx = losowanie(0, dial_tone.size() - 1);
            sk_dial_idx = losowanie(0, dial_end_boss.size() - 1);
            player_dial_idx = losowanie(0, dial_end_player_response.size() - 1);
            std::cout << dial_end_boss[sk_dial_idx] << dial_tone[tone1_idx] << SK_NAME << "\n\n";
            std::cout << dial_end_player_response[player_dial_idx] << " " << SK_NAME << dial_tone[tone2_idx] << player.get_name() << "\n\n";
            break;
        }
        case 2:
        {
            tone1_idx = losowanie(0, dial_tone.size() - 1);
            tone2_idx = losowanie(0, dial_tone.size() - 1);
            player_dial_idx = losowanie(0, dial_end_player.size() - 1);
            sk_dial_idx = losowanie(0, dial_end_boss_response.size() - 1);
            std::cout << dial_end_player[player_dial_idx] << " " << SK_NAME << dial_tone[tone1_idx] << player.get_name() << "\n\n";
            std::cout << dial_end_boss_response[sk_dial_idx] <<  dial_tone[tone2_idx] << SK_NAME << "\n\n";
            break;
        }
        }
    }
}

int event10_fight(staty& player, int& atk_cost, int& hp_cost)
{
    shop_ref = false;
    bool turn0 = false;
    battles_fought.set_value(battles_fought.get_value() + 1);

    staty& mob = boss[1];
    boss2(player, mob);

    event10(player);

    std::cout << SK_NAME << " stawia wyzwanie. Nie ma innej opcji, bron sie!\n\n";


    int i = 1;
    while (i == 1)
    {
        if (turn0 == true) { status_countdown(mob_status); status_countdown(player_status); }
        skdialogue(player, mob);

        stat_check(mob, mob_eq, mob_status);
        std::cout << "\n";
        stat_check(player, player_eq, player_status);
        
        if (status_stun_effect(player, player_status) == true) { w(); if (mobturn(player, mob, atk_cost, hp_cost) == 0) { death(player, atk_cost, hp_cost); return -1; }; status_countdown(mob_status); status_countdown(player_status); continue; }

        std::cout << "Co teraz?\n1. Atakuj\n2. Szybkie leczenie\n3. Porownaj ekwipunki\n\n";
        int x = 0;
        int w1 = walidacja(x);

        switch (w1)
        {
        case 1:
        {
            turn0 = true;
            system("cls");
            if (attack(player, mob, player_status, mob_status, player_eq, mob_eq) == 2)
            {
                end(player);
                std::cout << "Wrog pokonany!\n\nDostajesz " << YELLOW << mob.get_gold() << RESET << " golda!\n\n\n";

                player.set_gold(player.get_gold() + mob.get_gold());
                if (status_corvus_effect(player_status) == true) { int add_gold = losowanie(((mob.get_gold() * 3) / 10), ((mob.get_gold() * 13) / 10));  player.set_gold(player.get_gold() + add_gold); std::cout << player.get_name() << " znajduje dodatkowe " << YELLOW << add_gold << " golda!\n\n" << RESET; }

                mob.set_count(mob.get_count() + 1);
                player.set_count(player.get_count() + 1);
                battles_won.set_value(battles_won.get_value() + 1);
                gold_earned.set_value(gold_earned.get_value() + mob.get_gold());

                status_clear(mob_status); status_clear(player_status);

                event5_ip = false; event10_done = true;

                return 0;
            }
            if (skturn(player, mob, atk_cost, hp_cost) == 0) { death(player, atk_cost, hp_cost); return -1; }
            break;
        }
        case 2:
        {
            system("cls");
            heal(player);
            if (pots[1].get_ref() >= 1) { pot_delete(1); }
            break;
        }
        case 3:
        {
            system("cls");
            eq_check(player, player_eq);
            std::cout << "\n";
            eq_check(mob, mob_eq);
            w();
            break;
        }
        default:
        {
            std::cout << "Nieprawidlowa opcja!\n";
            break;
        }
        }
    }
    return 0;
}
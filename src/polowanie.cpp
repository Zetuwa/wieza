#include <iostream>
#include "h/staty.h"
#include "h/dialogue.h"
#include "h/colors.h"
#include "h/global.h"

int attack(staty& attacker, staty& target, std::vector<status>& attacker_status, std::vector<status>& target_status, std::vector<item> attacker_eq, std::vector<item> target_eq)
{
    int basedmg = attacker.get_atk();
    int add_dmg = static_cast<int>(attacker_eq[1].get_stat_total() * losowanie(75, 125) / 100);
    int def = 0;

    if (target_eq[2].get_stat_total() > 0) { def = static_cast<int>(target_eq[2].get_stat_total() * losowanie(75, 125) / 100); }

    int base_crit_chance = losowanie(1, 10);
    int dmg_total = (basedmg + add_dmg) - def;

    if (dmg_total <= 0)
    {
        std::cout << attacker.get_name() << " nie zadaje zadnych obrazen!\n\n"; 
    }
    else 
    {
        std::cout << attacker.get_name() << " atakuje za " << RED << dmg_total << " = " << basedmg << " + " << add_dmg << BLUE << " - " << def << RESET << "\n\n";
        target.set_hp(target.get_hp() - dmg_total);
        if (base_crit_chance == 10) 
        { 
            std::cout << RED << "CZULY PUNKT! | -" << basedmg << "!\n\n" << RESET; target.set_hp(target.get_hp() - basedmg); 
            dmg_total += basedmg;
            if (losowanie(1, 4) == 1)
            {
                apply_status(STUN, 1, target, target_status);
            }
        
        }
    }

    passive_status_activation(attacker, attacker_status, target, target_status);
    status_effect_check(attacker, attacker_status, target, target_status, dmg_total);

    if (target.get_hp() > 0) { return 1; }
    else { return 2; }
}

int mobturn(staty& player, staty& mob, int& atk_cost, int& hp_cost)
{
    if (status_stun_effect(mob, mob_status) == true) { return 1; }
    switch (losowanie(1, 3))
    {
    case 1:
    {
        std::cout << mob.get_name() << " chybia i nie zadaje zadnych obrazen!\n\n";
        passive_status_activation(mob, mob_status, player, player_status);
        status_effect_check(mob, mob_status, player, player_status, 0);
        if (player.get_hp() <= 0) { return 0; }
        return 1;
    }
    case 2:
    {
        if (attack(mob, player, mob_status, player_status, mob_eq, player_eq) == 2) return 0;
        return 1;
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
            if (attack(mob, player, mob_status, player_status, mob_eq, player_eq) == 2) return 0;
            return 1;
        }
    }
    }
}

void dialogue(staty& player, staty& mob)
{
    int mood = 1; int dial_idx = 0;
    int tone_idx = losowanie(0, dial_tone.size() - 1);

    if (player.get_hp() < (player.get_max_hp() / 2)) { mood = 2; } // player dostaje po dziobie
    if (mob.get_hp() < (mob.get_max_hp() / 2)) { mood = 3; } // mob dostaje po dziobie

    switch (mood)
    {
    case 1:
    {
        dial_idx = losowanie(0, dial_mob.size() - 1);
        std::cout << dial_mob[dial_idx] << dial_tone[tone_idx] << mob.get_name() + mob.get_title_name() << "!\n\n";
        break;
    }
    case 2:
    {
        dial_idx = losowanie(0, dial_mob_happy.size() - 1);
        std::cout << dial_mob_happy[dial_idx] << dial_tone[tone_idx] << mob.get_name() + mob.get_title_name() << "!\n\n";
        break;
    }
    case 3:
    {
        dial_idx = losowanie(0, dial_mob_sad.size() - 1);
        std::cout << dial_mob_sad[dial_idx] << dial_tone[tone_idx] << mob.get_name() + mob.get_title_name() << "!\n\n";
        break;
    }
    }
}

int polowanie_menu(staty& player, int& atk_cost, int& hp_cost) {

    mus_battle();
    shop_ref = false;
    bool turn0 = false;
    player.set_escape_tries(0);
    battles_fought.set_value(battles_fought.get_value() + 1);

    int mob_idx = losowanie(0, mobs.size() - 1);
    staty& mob = mobs[mob_idx];
    enemies(player, mob);

    std::cout << player.get_name() << " napotyka wroga w trakcie wspinaczki. To " << mob.get_subtype_name() << mob.get_name() << "!\n\n";
    while (true)
    {
        if (turn0 == true) { status_countdown(mob_status); status_countdown(player_status); }

        dialogue(player, mob);
        stat_check(mob, mob_eq, mob_status);
        std::cout << "\n";
        stat_check(player, player_eq, player_status);

        if (status_stun_effect(player, player_status) == true) { w(); if (mobturn(player, mob, atk_cost, hp_cost) == 0) { death(player, atk_cost, hp_cost); return -1; }; status_countdown(mob_status); status_countdown(player_status); continue; }

        std::cout << "\nCo teraz?\n\n1. Atakuj\n2. Szybkie leczenie\n3. Uzyj potki\n4. Porownaj ekwipunki\n5. Uciekaj\n\n";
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
                std::cout << "Wrog pokonany!\n\nDostajesz " << YELLOW << mob.get_gold() << " GOLDA " << RESET << "i wspinasz sie " << MAGENTA << (mob.get_gold() / 2) << " stopni" << RESET << "!\n\n\n";
                player.set_gold(player.get_gold() + mob.get_gold());
                if (status_corvus_effect(player_status) == true) { int add_gold = losowanie(((mob.get_gold() * 3) / 10), ((mob.get_gold() * 13) / 10));  player.set_gold(player.get_gold() + add_gold); std::cout << player.get_name() << " znajduje dodatkowe " << YELLOW << add_gold << " golda!\n\n" << RESET; }

                mob.set_count(mob.get_count() + 1);
                player.set_count(player.get_count() + 1);
                battles_won.set_value(battles_won.get_value() + 1);
                gold_earned.set_value(gold_earned.get_value() + mob.get_gold());

                player.set_steps(player.get_steps() + (mob.get_gold() / 2));

                status_clear(mob_status); status_clear(player_status);

                return 0;
            }
            if (mobturn(player, mob, atk_cost, hp_cost) == 0) { death(player, atk_cost, hp_cost); return -1; }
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
            bool combat = true;
            if (pots_menu(player, atk_cost, hp_cost, combat) == 1) { std::cout << "\n"; break; }
            std::cout << "\n";
            if (mobturn(player, mob, atk_cost, hp_cost) == 0) { death(player, atk_cost, hp_cost); return -1; }
            break;
        }
        case 4:
        {
            system("cls");
            eq_check(player, player_eq);
            std::cout << "\n";
            eq_check(mob, mob_eq);
            w();
            break;
        }
        case 5:
        {
            system("cls");
            std::cout << "Probujesz uciec i... ";
            if (player.get_escape_tries() == 2)
            {
                system("cls");
                std::cout << "Bogowie sie nad toba zlitowali!\n\n";
                escapes.set_value(escapes.get_value() + 1);
                status_clear(mob_status); status_clear(player_status);
                return false;
            }
            else if (losowanie(0, 1) == 0)
            {
                player.set_escape_tries(player.get_escape_tries() + 1);
                if (mobturn(player, mob, atk_cost, hp_cost) == 0) { death(player, atk_cost, hp_cost); return -1; }
            }
            else {
                system("cls");
                std::cout << "Uciekasz!\n\n";
                escapes.set_value(escapes.get_value() + 1);
                status_clear(mob_status); status_clear(player_status);
                return false;
            }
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
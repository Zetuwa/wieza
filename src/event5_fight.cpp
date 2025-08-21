#include <iostream>
#include "h/staty.h"
#include "h/dialogue.h"
#include "h/colors.h"
#include "h/global.h"

bool stolen_sword = false;
bool stolen_shield = false;

void echoheal(staty& healer, staty& opp)
{
    int heal_amount = losowanie(1, (healer.get_max_hp() - healer.get_hp()));
    int opp_heal = losowanie(1, (heal_amount/4));
    if (opp_heal == 0) { opp_heal = 1; }
    if ((opp.get_hp() + opp_heal) > opp.get_max_hp()) { opp_heal = (opp.get_max_hp() - opp.get_hp()); }
    if (healer.get_hp() < healer.get_max_hp()) {
        if (healer.get_pots() > 0) {
            healer.set_pots(healer.get_pots() - 1);
            healer.set_hp(healer.get_hp() + heal_amount);
            std::cout << healer.get_name() << " leczy sie o " << GREEN << heal_amount << RESET << " HP i ma teraz " << GREEN << healer.get_hp() << RESET << " HP!\n\n";
            if (opp_heal > 0) { std::cout << opp.get_name() << " czuje efekt leczenia, zdobywa o " << GREEN << opp_heal << RESET << " HP i ma teraz " << GREEN << opp.get_hp() << RESET << " HP!\n\n"; 
            opp.set_hp(opp.get_hp()+opp_heal); }
        }
        else {
            std::cout << "Nie posiadasz zadnych mikstur leczenia!\n\n";
        }
    }
    else {
        std::cout << "Nie potrzebujesz teraz leczenia!\n\n";
    }
}

int echoattack(staty& attacker, staty& target, std::vector<status>& attacker_status, std::vector<status>& target_status, std::vector<item> attacker_eq, std::vector<item> target_eq)
{
    int basedmg = attacker.get_atk();
    int add_dmg = static_cast<int>(attacker_eq[1].get_stat_total() * losowanie(75, 125) / 100);
    int def = 0;

    if (target_eq[2].get_stat_total() > 0) { def = static_cast<int>(attacker_eq[2].get_stat_total() * losowanie(75, 125) / 100); }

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
        int frac = losowanie(3, 5);
        int dmg_mirr = dmg_total / frac;
        if (dmg_mirr == 0) { dmg_mirr = 1; }
        std::cout << "\n\n" << attacker.get_name() << " czuje ten cios na wlasnej skorze!" << RED << " -" << dmg_mirr << RESET << "!\n\n";
        attacker.set_hp(attacker.get_hp() - dmg_mirr);
    }

    passive_status_activation(attacker, attacker_status, target, target_status);
    status_effect_check(attacker, attacker_status, target, target_status, dmg_total);

    if (target.get_hp() > 0) { return 1; }
    else { return 2; }
}

int echoturn(staty& player, staty& mob, int& atk_cost, int& hp_cost)
{
    switch (losowanie(1, 4))
    {
    case 1:
    {
        std::cout << mob.get_name() << " chybia i nie zadaje zadnych obrazen!\n\n";
        return 1;
    }
    case 2:
    {
        echoattack(mob, player, mob_status, player_status, mob_eq, player_eq);
        if (player.get_hp() <= 0) return 0;
        return 1;
    }
    case 3:
    {
        if (mob.get_pots() > 0 && mob.get_hp() < mob.get_max_hp())
        {
            echoheal(mob, player);
            return 1;
        }
        else
        {
            echoattack(mob, player, mob_status, player_status, mob_eq, player_eq);
            if (player.get_hp() <= 0) return 0;
            return 1;
        }
    }
    case 4:
    {
        if (stolen_sword == true && stolen_shield == true)
        {
            echoattack(mob, player, mob_status, player_status, mob_eq, player_eq);
            if (player.get_hp() <= 0) return 0;
            return 1;
        }

        int swap_slot = 0;

        if (!stolen_sword && !stolen_shield) swap_slot = losowanie(1, 2);

        else if (stolen_sword && !stolen_shield) swap_slot = 2;
        else if (!stolen_sword && stolen_shield) swap_slot = 1;
        
        if (item_swap(mob, player, mob_eq, player_eq, swap_slot, mob_status, player_status) == 1) 
        {
            if (swap_slot == 1) stolen_sword = true;
            if (swap_slot == 2) stolen_shield = true;
        }
        return 1;
    }
    }
    return 1;
}

void echo_dialogue(staty& player, staty& mob)
{
    int dial_echo_idx; int dial_echo_resp_idx; int dial_echo_mock_idx;
    int tone_idx = losowanie(0, dial_tone.size() - 1);
    int slot = losowanie(1, 3);
    switch (slot)
    {
    case 1:
    {
        dial_echo_idx = losowanie(0, dial_echo.size() - 1);
        dial_echo_resp_idx = losowanie(0, dial_echo_response.size() - 1);
        std::cout << dial_echo[dial_echo_idx] << dial_tone[tone_idx] << mob.get_name() << "!\n";
        std::cout << dial_echo[dial_echo_idx] << dial_echo_response[dial_echo_resp_idx] << dial_tone[tone_idx] << player.get_name() << "!\n\n";
        break;
    }
    case 2:
    {
        dial_echo_idx = losowanie(0, dial_echo.size() - 1);
        dial_echo_mock_idx = losowanie(0, dial_echo_mock.size() - 1);
        std::cout << dial_echo[dial_echo_idx] << dial_tone[tone_idx] << player.get_name() << "!\n";
        std::cout << dial_echo[dial_echo_idx] << dial_tone[tone_idx] << mob.get_name() << "!\n";
        tone_idx = losowanie(0, dial_tone.size() - 1);
        std::cout << dial_echo_mock[dial_echo_mock_idx] << dial_tone[tone_idx] << player.get_name() << "!\n\n";
        break;
    }
    case 3:
    {
        break;
    }
    }

}

int item_swap(staty& attacker, staty& target, std::vector<item>& attacker_eq, std::vector<item>& target_eq, int swap_slot, std::vector<status>& attacker_status, std::vector<status>& target_status)
{
    int swap_chance = losowanie(1, 3);

    if (swap_chance == 1)
    {
        std::cout << attacker.get_name() << " kradnie " << target_eq[swap_slot].get_name() << "!\n\n";
        item stolen = target_eq[swap_slot];
        unequip_item(target, target_eq, swap_slot, target_status);
        equip_item(attacker, attacker_eq, swap_slot, stolen, attacker_status);
        return 1;
    }
    else
    {
        std::cout << attacker.get_name() << " probuje ukrasc " << target_eq[swap_slot].get_name() << " i ponosi porazke!\n\n";
        return 0;
    }
}

int event5_fight(staty& player, int& atk_cost, int& hp_cost)
{
    stolen_sword = false;
    stolen_shield = false;
    shop_ref = false;
    bool turn0 = false;
    battles_fought.set_value(battles_fought.get_value() + 1);


    staty& mob = boss[0];
    int event_branch = event5(player);

    boss1(player, mob);

    if (event_branch == 1 && player_eq[1].get_stat_total() > 0) { mob.set_hp(mob.get_max_hp() - ((player.get_atk() + player_eq[1].get_stat_total())/3)); }
    if ((event_branch == 1 && player_eq[2].get_stat_total() < 1) || event_branch == 0) { player.set_hp(mob.get_max_hp() - ((mob.get_atk() + mob_eq[1].get_stat_total())/3)); }

    std::cout << player.get_name() << " wpada w pulapke zastawiona przez " << mob.get_name() << "! Bron sie!\n\n";
    
    int swap_slot = losowanie(1, 2);
    if (item_swap(mob, player, mob_eq, player_eq, swap_slot, mob_status, player_status) == 1)
    {
        swap_slot == 1 ? stolen_sword = true : stolen_shield = true;
    }

    int i = 1;
    while (i == 1)
    {
        if (turn0 == true) { status_countdown(mob_status); status_countdown(player_status); }

        echo_dialogue(player, mob);
        stat_check(mob, mob_eq, mob_status);
        std::cout << "\n";
        stat_check(player, player_eq, player_status);

        if (status_stun_effect(player, player_status) == true) { w(); if (mobturn(player, mob, atk_cost, hp_cost) == 0) { death(player, atk_cost, hp_cost); return -1; }; status_countdown(mob_status); status_countdown(player_status); continue; }

        if (stolen_sword == true || stolen_shield == true) { std::cout << "\nCo teraz? \n1. Atakuj\n2. Szybkie leczenie\n3. Porownaj ekwipunki\n4. Sprobuj odebrac skradziony przedmiot\n\n"; }
        else { std::cout << "\nCo teraz? \n1. Atakuj\n2. Szybkie leczenie\n3. Porownaj ekwipunki\n\n"; }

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
                std::cout << "Wrog pokonany!\n\nDostajesz " << YELLOW << mob.get_gold() << RESET << " golda!\n\n\n";
                player.set_gold(player.get_gold() + mob.get_gold());

                if (status_corvus_effect(player_status) == true) { int add_gold = losowanie(((mob.get_gold() * 3) / 10), ((mob.get_gold() * 13) / 10));  player.set_gold(player.get_gold() + add_gold); std::cout << player.get_name() << " znajduje dodatkowe " << YELLOW << add_gold << " golda!\n\n" << RESET; }

                mob.set_count(mob.get_count() + 1);
                player.set_count(player.get_count() + 1);
                battles_won.set_value(battles_won.get_value() + 1);
                gold_earned.set_value(gold_earned.get_value() + mob.get_gold());

                status_clear(mob_status); status_clear(player_status);

                event5_ip = false; event5_done = true;

                return 0;
            }
            if (echoturn(player, mob, atk_cost, hp_cost) == 0) { death(player, atk_cost, hp_cost); return -1; }
            break;
        }
        case 2:
        {
            system("cls");
            echoheal(player, mob);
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
        case 4:
        {
            system("cls");
            if (!stolen_sword && !stolen_shield)
            {
                std::cout << "Nieprawidlowa opcja!\n";
            }
            else
            {
                int swap_slot = 0;
                if (stolen_sword) swap_slot = 1;
                else if (stolen_shield) swap_slot = 2;
                if (item_swap(player, mob, player_eq, mob_eq, swap_slot, player_status, mob_status) == 1)
                {
                    if (swap_slot == 1) stolen_sword = false;
                    if (swap_slot == 2) stolen_shield = false;
                }
                if (echoturn(player, mob, atk_cost, hp_cost) == 0) { death(player, atk_cost, hp_cost); return -1; }
                break;
            }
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
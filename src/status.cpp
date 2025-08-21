#include <iostream>
#include "h/global.h"
#include "h/colors.h"
#include "h/dialogue.h"


void apply_status(int s_idx, int active_type, staty target, std::vector<status>& target_status)
{
    status s = stat_baseus[s_idx];
    s.set_active(active_type);
    s.set_dur_rem(s.get_dur());
    target_status.push_back(s);
    std::cout << target.get_name() << " otrzymuje efekt: " << s.get_name() << "!\n\n";
}

void status_countdown(std::vector <status>& target_status)
{
    for (int i = 0; i < target_status.size(); ++i)
    {
        if (target_status[i].get_active() == 1)
        {
            target_status[i].set_dur_rem(target_status[i].get_dur_rem() - 1);
            if (target_status[i].get_dur_rem() == 0) { target_status[i].set_active(0); }
        }
    }
    target_status.erase(std::remove_if(target_status.begin(), target_status.end(), [](const status& stat) {return stat.get_active() == 0; }), target_status.end());
}

void status_clear(std::vector<status>& target_status)
{
    target_status.erase(std::remove_if(target_status.begin(), target_status.end(), [](const status& stat)
        {
            return stat.get_active() == 1 || stat.get_active() == 2;
        }),
        target_status.end());
}


void passive_status_apply(staty& player, item& equipped_item, std::vector<status>& player_status, int slot)
{
    int w = equipped_item.get_ref_id();
    if (w == 4 && slot == 1) { apply_status(4, 3, player, player_status); }
    if (w == 4 && slot == 2) { apply_status(5, 4, player, player_status); }

    if (w == 5 && slot == 1) { apply_status(8, 3, player, player_status); }
    if (w == 5 && slot == 2) { apply_status(9, 4, player, player_status); }

    if (w == 6 && slot == 1) { apply_status(12, 3, player, player_status); }
    if (w == 6 && slot == 2) { apply_status(13, 4, player, player_status); }
}

void passive_status_remove(int eq_idx,std::vector <status>& target_status)
{
    int c = 0;
    if (eq_idx == 1) { c = 3; }
    else if (eq_idx == 2) { c = 4; }
    if (c == 0) { return; }
    for (int i = 0; i < target_status.size(); ++i)
    {
        if (target_status[i].get_active() == c)
        {
            target_status[i].set_active(0);
        }
    }
    target_status.erase(std::remove_if(target_status.begin(), target_status.end(), [](const status& stat) {return stat.get_active() == 0; }), target_status.end());
}

int passive_status_check(int s_idx, std::vector<status>& target_status)
{
    bool active = false;
    for (const auto& s : target_status)
    {
        if (s.get_id() == s_idx)
        {
            active = true;
            break;
        }
    }
    if (active == true) { return 1; }
    else { return 0; }
}


void passive_status_activation(staty& attacker, std::vector<status>& attacker_status, staty& target, std::vector<status>& target_status)
{
    for (int i = 0; i < attacker_status.size(); ++i)
    {
        if (attacker_status[i].get_active() == 3 && losowanie(1, 3) == 1)
        {
            passive_status_effect(i, attacker, attacker_status, target, target_status);
        }
    }
    for (int i = 0; i < target_status.size(); ++i)
    {
        if (target_status[i].get_active() == 4 && losowanie(1, 3) == 3)
        {
            passive_status_effect(i, target, target_status, attacker, attacker_status);
        }
    }
}

void passive_status_effect(int& status_idx, staty& attacker, std::vector<status>& attacker_status, staty& target, std::vector<status>& target_status)
{
    if (attacker_status[status_idx].get_id() == 4) { apply_status(3, 1, target, target_status); }
    if (attacker_status[status_idx].get_id() == 5) { apply_status(3, 1, target, target_status); }

    if (attacker_status[status_idx].get_id() == 8) { apply_status(7, 1, target, target_status); }
    if (attacker_status[status_idx].get_id() == 9) { apply_status(7, 1, target, target_status); }

    if (attacker_status[status_idx].get_id() == 13) { apply_status(11, 1, target, target_status); }
    if (attacker_status[status_idx].get_id() == 14) { apply_status(11, 1, target, target_status); }
}

void status_effect_check(staty& attacker, std::vector<status>& attacker_status, staty& target, std::vector<status>& target_status, int totaldmg)
{
    for (int i = 0; i < target_status.size(); ++i)
    {
        if (target_status[i].get_active() == 1)
        {
            if (target_status[i].get_id() == 3) { status_dmgperturn_effect(attacker, target, target_status[i].get_id(), 5); }
            if (target_status[i].get_id() == 7) { status_dmgperturn_effect(attacker, target, target_status[i].get_id(), 3); }
            if (target_status[i].get_id() == 11) { std::cout << target_status[i].get_name() << RED << "!\n\n" << RESET; }
        }
    }
    for (int i = 0; i < attacker_status.size(); ++i)
    {
        if (attacker_status[i].get_active() == 1)
        {
            if (attacker_status[i].get_id() == 2) { status_bloodtogoold_effect(attacker, totaldmg); }
        }
    }
}


void status_dmgperturn_effect(staty& attacker, staty& target, int status_idx, int impact)
{
    int dmg = (target.get_max_hp() / impact) + 1;
    std::cout << stat_baseus[status_idx].get_name() << RED << "! | -" << dmg << "!\n\n" << RESET;
    target.set_hp(target.get_hp() - dmg);
}

void status_bloodtogoold_effect(staty& attacker, int totaldmg)
{
    attacker.set_gold(attacker.get_gold() + totaldmg);
    std::cout << stat_baseus[2].get_name() << YELLOW << "! | +" << totaldmg << "!\n\n" << RESET;
}

bool status_stun_effect(staty& target, std::vector<status>& target_status)
{
    for (int i = 0; i < target_status.size(); ++i)
    {
        if (target_status[i].get_id() == 11)
        {
            if (target_status[i].get_active() == 1) { std::cout << target_status[i].get_name() << "! " << target.get_name() << " omija ture!\n\n"; return true; }
        }
    }
    return false;
}

bool status_corvus_effect(std::vector<status>& target_status)
{
    for (int i = 0; i < target_status.size(); ++i)
    {
        if (target_status[i].get_id() == 1)
        {
            return true;
        }
    }
    return false;
}


void status_cure(staty target, std::vector<status>& target_status, int s_idx)
{
    for (int i = 0; i < target_status.size(); ++i)
    {
        if (target_status[i].get_id() == s_idx)
        {
            target_status[i].set_active(0);
            apply_status(s_idx + 3, 1, target, target_status);
        }
    }
    target_status.erase(std::remove_if(target_status.begin(), target_status.end(), [](const status& stat) {return stat.get_active() == 0; }), target_status.end());
}

int status_search_id(std::vector<status>& target_status, int s_idx)
{
    for (int i = 0; i < target_status.size(); ++i)
    {
        if (target_status[i].get_id() == s_idx)
        {
            return 1;
        }
    }
    return 0;
}

//status& status_search_enum(StatusEffect effect, int subindex = 0) 
//{
//    return stat_baseus[(int)effect + subindex];
//}
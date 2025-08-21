#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include "h/staty.h"
#include "h/colors.h"
#include "h/itemclass.h"
#include "h/global.h"
#include "h/dialogue.h"
#include "h/status.h"

#undef max

bool issaved(const std::string& filename = "save.txt")
{
    std::ifstream file(filename);
    return file.good();
}

void save_game(const staty& player, const int& atk_cost, const int& hp_cost)
{
    std::ofstream file("save.txt");

    file << player.get_name() << "\n" 
        << player.get_title_name() << "\n"
        << player.get_hp() << "\n" 
        << player.get_atk() << "\n" 
        << player.get_max_hp() << "\n" 
        << player.get_gold() << "\n" 
        << player.get_pots() << "\n" 
        << player.get_count() << "\n" 
        << player.get_level() << "\n" 
        << player.get_steps() << "\n" 
        << player.get_steps_remaining() << "\n";

    file << atk_cost << "\n" << hp_cost << "\n";

    file << player_eq.size() << "\n";
    for (const auto& it : player_eq)
    {
        file << it.get_id() << "\n" 
            << it.get_name() << "\n" 
            << it.get_name_rand() << "\n"

            << it.get_price() << "\n" 
            << it.get_sell_price() << "\n" 

            << it.get_stat_base() << "\n" 

            << it.get_ref() << "\n" 
            << it.get_name_ref() << "\n" 
            << it.get_stat_ref() << "\n" 
            << it.get_ref_id() << "\n";
    }

    file << swords.size() << "\n";
    for (const auto& it : swords)
    {
        file << it.get_id() << "\n"
            << it.get_name() << "\n"
            << it.get_name_rand() << "\n"

            << it.get_price() << "\n"
            << it.get_sell_price() << "\n"

            << it.get_stat_base() << "\n"

            << it.get_ref() << "\n"
            << it.get_name_ref() << "\n"
            << it.get_stat_ref() << "\n"
            << it.get_ref_id() << "\n";
    }

    file << shields.size() << "\n";
    for (const auto& it : shields)
    {
        file << it.get_id() << "\n"
            << it.get_name() << "\n"
            << it.get_name_rand() << "\n"

            << it.get_price() << "\n"
            << it.get_sell_price() << "\n"

            << it.get_stat_base() << "\n"

            << it.get_ref() << "\n"
            << it.get_name_ref() << "\n"
            << it.get_stat_ref() << "\n"
            << it.get_ref_id() << "\n";
    }

    file << pots.size() << "\n";
    for (const auto& it : pots)
    {
        file << it.get_id() << "\n"
            << it.get_name() << "\n"
            << it.get_name_rand() << "\n"

            << it.get_price() << "\n"
            << it.get_sell_price() << "\n"

            << it.get_stat_base() << "\n"

            << it.get_ref() << "\n"
            << it.get_name_ref() << "\n"
            << it.get_stat_ref() << "\n"
            << it.get_ref_id() << "\n";
    }

    file << trackers.size() << "\n";
    for (const auto& tr : trackers)
    {
        file << tr->get_name() << "\n" << tr->get_value() << "\n";
    }

    file << event5_done << "\n" << event5_ip << "\n" << event10_done << "\n" << event10_ip << "\n";


    file << mobs.size() << "\n";
    for (const auto& mob : mobs)
    {
        file << mob.get_name() << "\n"
            << mob.get_subtype_name() << "\n"
            << mob.get_title_name() << "\n"
            << mob.get_hp() << "\n"
            << mob.get_atk() << "\n"
            << mob.get_max_hp() << "\n"
            << mob.get_gold() << "\n"
            << mob.get_pots() << "\n"
            << mob.get_count() << "\n";
    }

    file << boss.size() << "\n";
    for (const auto& boss : boss)
    {
        file << boss.get_name() << "\n"
            << boss.get_subtype_name() << "\n"
            << boss.get_title_name() << "\n"
            << boss.get_hp() << "\n"
            << boss.get_atk() << "\n"
            << boss.get_max_hp() << "\n"
            << boss.get_gold() << "\n"
            << boss.get_pots() << "\n"
            << boss.get_count() << "\n";
    }

    file << player_status.size() << "\n";
    for (const auto& ps : player_status)
    {
        file << ps.get_name() << "\n" << ps.get_id() << "\n" << ps.get_value() << "\n" << ps.get_active() 
            << "\n" << ps.get_dur() << "\n" << ps.get_dur_rem() << "\n";
    }

    file << dep_swords.size() << "\n";
    for (const auto& it : dep_swords)
    {
        file << it.get_id() << "\n"
            << it.get_name() << "\n"
            << it.get_name_rand() << "\n"

            << it.get_price() << "\n"
            << it.get_sell_price() << "\n"

            << it.get_stat_base() << "\n"

            << it.get_ref() << "\n"
            << it.get_name_ref() << "\n"
            << it.get_stat_ref() << "\n"
            << it.get_ref_id() << "\n";
    }

    file << dep_shields.size() << "\n";
    for (const auto& it : dep_shields)
    {
        file << it.get_id() << "\n"
            << it.get_name() << "\n"
            << it.get_name_rand() << "\n"

            << it.get_price() << "\n"
            << it.get_sell_price() << "\n"

            << it.get_stat_base() << "\n"

            << it.get_ref() << "\n"
            << it.get_name_ref() << "\n"
            << it.get_stat_ref() << "\n"
            << it.get_ref_id() << "\n";
    }

    file << PLAYERNAME << "\n";

    file << SK_NAME << "\n";

    std::cout << GREEN << "Zapisano gre!\n\n" << RESET;

    file.close();
}

void load_game(staty& player, int& atk_cost, int& hp_cost, std::vector<staty>& mobs, std::vector<staty>& boss, std::vector<item>& player_eq, std::vector<item>& swords, std::vector<item>& shields, std::vector<item>& pots)
{

    std::ifstream file("save.txt");
    if (!file) { std::cout << "nie mozna wczytac."; return; }

    baza_init(player);

    std::string name, title;
    std::getline(file, name);
    std::getline(file, title);
    player.set_name(name);
    player.set_title_name(title);

    int hp, atk, max_hp, gold, epots, count, level, steps, steps_remaining;
    file >> hp >> atk >> max_hp >> gold >> epots >> count >> level >> steps >> steps_remaining;
    player.set_hp(hp);
    player.set_atk(atk);
    player.set_max_hp(max_hp);
    player.set_gold(gold);
    player.set_pots(epots);
    player.set_count(count);
    player.set_level(level);
    player.set_steps(steps);
    player.set_steps_remaining(steps_remaining);

    file >> atk_cost >> hp_cost;

    size_t eq_size;
    file >> eq_size;
    player_eq.clear();
    for (size_t i = 0; i < eq_size; ++i) {
        int id, price, sell_price, base, ref, stat_ref, ref_id;
        std::string eq_name, eq_rand, eq_ref;
        file >> id;
        file.ignore();
        std::getline(file, eq_name);
        std::getline(file, eq_rand);
        file >> price >> sell_price >> base;
        file >> ref;
        file.ignore();
        std::getline(file, eq_ref);
        file >> stat_ref >> ref_id;
        item eq;
        eq.set_id(id);
        eq.set_name(eq_name);
        eq.set_name_rand(eq_rand);
        eq.set_price(price);
        eq.set_sell_price(sell_price);
        eq.set_stat_base(base);
        eq.set_ref(ref);
        eq.set_name_ref(eq_ref);
        eq.set_stat_ref(stat_ref);
        eq.set_ref_id(ref_id);
        eq.set_stat_total(stat_ref + base);
        player_eq.push_back(eq);
    }

    size_t swords_size;
    file >> swords_size;
    swords.clear();
    for (size_t i = 0; i < swords_size; ++i) {
        int id, price, sell_price, base, ref, stat_ref, ref_id;
        std::string sw_name, sw_rand, sw_ref;
        file >> id;
        file.ignore();
        std::getline(file, sw_name);
        std::getline(file, sw_rand);
        file >> price >> sell_price >> base;
        file >> ref;
        file.ignore();
        std::getline(file, sw_ref);
        file >> stat_ref >> ref_id;
        item sw;
        sw.set_id(id);
        sw.set_name(sw_name);
        sw.set_name_rand(sw_rand);
        sw.set_price(price);
        sw.set_sell_price(sell_price);
        sw.set_stat_base(base);
        sw.set_ref(ref);
        sw.set_name_ref(sw_ref);
        sw.set_stat_ref(stat_ref);
        sw.set_ref_id(ref_id);
        sw.set_stat_total(stat_ref + base);
        swords.push_back(sw);
    }

    size_t shields_size;
    file >> shields_size;
    shields.clear();
    for (size_t i = 0; i < shields_size; ++i) {
        int id, price, sell_price, base, ref, stat_ref, ref_id;
        std::string sh_name, sh_rand, sh_ref;
        file >> id;
        file.ignore();
        std::getline(file, sh_name);
        std::getline(file, sh_rand);
        file >> price >> sell_price >> base;
        file >> ref;
        file.ignore();
        std::getline(file, sh_ref);
        file >> stat_ref >> ref_id;
        item sh;
        sh.set_id(id);
        sh.set_name(sh_name);
        sh.set_name_rand(sh_rand);
        sh.set_price(price);
        sh.set_sell_price(sell_price);
        sh.set_stat_base(base);
        sh.set_ref(ref);
        sh.set_name_ref(sh_ref);
        sh.set_stat_ref(stat_ref);
        sh.set_ref_id(ref_id);
        sh.set_stat_total(stat_ref + base);
        shields.push_back(sh);
    }

    size_t pots_size;
    file >> pots_size;
    pots.clear();
    for (size_t i = 0; i < pots_size; ++i) {
        int id, price, sell_price, base, ref, stat_ref, ref_id;
        std::string pot_name, pot_rand, pot_ref;
        file >> id;
        file.ignore();
        std::getline(file, pot_name);
        std::getline(file, pot_rand);
        file >> price >> sell_price >> base;
        file >> ref;
        file.ignore();
        std::getline(file, pot_ref);
        file >> stat_ref >> ref_id;
        item p;
        p.set_id(id);
        p.set_name(pot_name);
        p.set_name_rand(pot_rand);
        p.set_price(price);
        p.set_sell_price(sell_price);
        p.set_stat_base(base);
        p.set_ref(ref);
        p.set_name_ref(pot_ref);
        p.set_stat_ref(stat_ref);
        p.set_ref_id(ref_id);
        p.set_stat_total(stat_ref + base);
        pots.push_back(p);
    }

    size_t trackers_size;
    file >> trackers_size;
    for (int i = 0; i < trackers_size; ++i) {
        std::string tracker_name;
        int value;
        file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(file, tracker_name);
        file >> value;
        switch (i) {
        case 0: gold_earned.set_name(tracker_name); gold_earned.set_value(value); break;
        case 1: gold_spent.set_name(tracker_name);  gold_spent.set_value(value);  break;
        case 2: battles_fought.set_name(tracker_name); battles_fought.set_value(value); break;
        case 3: battles_won.set_name(tracker_name); battles_won.set_value(value); break;
        case 4: escapes.set_name(tracker_name); escapes.set_value(value); break;
        }
    }

    file >> event5_done >> event5_ip >> event10_done >> event10_ip;


    size_t mobs_size;
    file >> mobs_size;
    for (size_t i = 0; i < mobs_size; ++i) {
        std::string name, subtype, title;
        int hp, atk, max_hp, gold, pots_, count;
        file.ignore();
        std::getline(file, name);
        std::getline(file, subtype);
        std::getline(file, title);
        file >> hp >> atk >> max_hp >> gold >> pots_ >> count;
        staty m;
        m.set_name(name);
        m.set_subtype_name(subtype);
        m.set_title_name(title);
        m.set_hp(hp); m.set_atk(atk); m.set_max_hp(max_hp);
        m.set_gold(gold);
        m.set_pots(pots_);
        m.set_count(count);
        mobs.push_back(m);
        mobs.erase(mobs.begin() + 1);
    }

    size_t boss_size;
    file >> boss_size;
    boss.clear();
    for (size_t i = 0; i < boss_size; ++i) {
        std::string name, subtype, title;
        int hp, atk, max_hp, gold, pots_, count;
        file.ignore();
        std::getline(file, name);
        std::getline(file, subtype);
        std::getline(file, title);
        file >> hp >> atk >> max_hp >> gold >> pots_ >> count;
        staty b;
        b.set_name(name);
        b.set_subtype_name(subtype);
        b.set_title_name(title);
        b.set_hp(hp); b.set_atk(atk); b.set_max_hp(max_hp);
        b.set_gold(gold);
        b.set_pots(pots_);
        b.set_count(count);
        boss.push_back(b);
    }

    size_t ps_size;
    file >> ps_size;
    player_status.clear();
    for (size_t i = 0; i < ps_size; ++i) {
        std::string ps_name;
        int ps_id, ps_val, ps_act, ps_dur, ps_dur_rem;
        file.ignore();
        std::getline(file, ps_name);
        file >> ps_id >> ps_val >> ps_act >> ps_dur >> ps_dur_rem;
        status s; s.set_name(ps_name); s.set_id(ps_id); s.set_value(ps_val); s.set_active(ps_act); s.set_dur(ps_dur); s.set_dur_rem(ps_dur_rem);
        player_status.push_back(s);
    }

    size_t dep_sw_size;
    file >> dep_sw_size;
    dep_swords.clear();
    for (size_t i = 0; i < dep_sw_size; ++i) {
        int id, price, sell_price, base, ref, stat_ref, ref_id;
        std::string sw_name, sw_rand, sw_ref;
        file >> id;
        file.ignore();
        std::getline(file, sw_name);
        std::getline(file, sw_rand);
        file >> price >> sell_price >> base;
        file >> ref;
        file.ignore();
        std::getline(file, sw_ref);
        file >> stat_ref >> ref_id;
        item sw;
        sw.set_id(id);
        sw.set_name(sw_name);
        sw.set_name_rand(sw_rand);
        sw.set_price(price);
        sw.set_sell_price(sell_price);
        sw.set_stat_base(base);
        sw.set_ref(ref);
        sw.set_name_ref(sw_ref);
        sw.set_stat_ref(stat_ref);
        sw.set_ref_id(ref_id);
        sw.set_stat_total(stat_ref + base);
        dep_swords.push_back(sw);
    }

    size_t dep_sh_size;
    file >> dep_sh_size;
    dep_shields.clear();
    for (size_t i = 0; i < dep_sh_size; ++i) {
        int id, price, sell_price, base, ref, stat_ref, ref_id;
        std::string sh_name, sh_rand, sh_ref;
        file >> id;
        file.ignore();
        std::getline(file, sh_name);
        std::getline(file, sh_rand);
        file >> price >> sell_price >> base;
        file >> ref;
        file.ignore();
        std::getline(file, sh_ref);
        file >> stat_ref >> ref_id;
        item sh;
        sh.set_id(id);
        sh.set_name(sh_name);
        sh.set_name_rand(sh_rand);
        sh.set_price(price);
        sh.set_sell_price(sell_price);
        sh.set_stat_base(base);
        sh.set_ref(ref);
        sh.set_name_ref(sh_ref);
        sh.set_stat_ref(stat_ref);
        sh.set_ref_id(ref_id);
        sh.set_stat_total(stat_ref + base);
        dep_shields.push_back(sh);
    }

    std::string pcolor;
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(file, pcolor);
    PLAYERNAME = pcolor;

    std::string skname;
    std::getline(file, skname);
    SK_NAME = skname;

    shop_ref = true;

    for (auto& mob : mobs) {
        enemies(player, mob);
        typmoba(player, mob);
        mob.set_hp(mob.get_max_hp());
    }

    std::cout << GREEN << "Wczytano.\n\n" << RESET;
}


int losowanie(int min, int max) {
    if (max < min) std::swap(min, max);
    return min + rand() % (max - min + 1);
}

void heal(staty& healer)
{
    int heal_amount = losowanie(1, (healer.get_max_hp() - healer.get_hp()));
    if (healer.get_hp() < healer.get_max_hp()) {
        if (healer.get_pots() > 0) 
        {
            healer.set_pots(healer.get_pots() - 1);
            healer.set_hp(healer.get_hp() + heal_amount);
            std::cout << healer.get_name() << " leczy sie o " << GREEN << heal_amount << RESET << " HP i ma teraz " << GREEN << healer.get_hp() << RESET << " HP!\n\n";
        }
        else {
            std::cout << "Nie posiadasz zadnych mikstur leczenia!\n\n";
        }
    }
    else {
        std::cout << "Nie potrzebujesz teraz leczenia!\n\n";
    }
}

int walidacja(int& x) {
    while (true) {
        std::cin >> x;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\nMusisz wpisac liczbe!\n\n";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n";
            return x;
        }
    }
}


void reset(staty& player, int& atk_cost, int& hp_cost)
{
    atk_cost = 10;
    hp_cost = 10;
    std::string tempname = player.get_name();
    baza_init(player);
    dep_swords.clear();
    dep_shields.clear();
    new_shields(player);
    new_swords(player);
    player_status.clear();
    mob_status.clear();
    player.set_name(PLAYERNAME + tempname + RESET);
}

int death(staty& player, int& atk_cost, int& hp_cost)
{
    int x = 0;
    std::cout << player.get_name() <<" umiera!\nCo teraz?\n\n";
    if (!issaved()) { std::cout << "1. Reset\n2. Wyjdz z gry!\n"; }
    else { std::cout << "1. Reset\n2. Wczytaj ostatni zapis\n3. Wyjdz z gry!\n"; }
    int w = walidacja(x);
    switch (w) {
    case 1:
    {
        system("cls");
        reset(player, atk_cost, hp_cost);
        std::cout << "Witamy z powrotem!\n\n";
        return 0;
        break;
    }
    case 2:
    {
        system("cls");
        if (!issaved()) {}
        else
        {
            
            load_game(player, atk_cost, hp_cost, mobs, boss, player_eq, swords, shields, pots);
            return 0;
            break;
        }
        
    }
    break;
    case 3:
    {
        system("cls");
        std::cout << "nara!\n\n";
        return 0;
    }
    default:
        std::cout << "Nieprawidlowa opcja!\n";
        break;
    }
}


void eq_check(const staty checker, const std::vector<item> checker_eq)
{
    std::cout << checker.get_name() << ", ekwipunek:\n - " << YELLOW << checker.get_gold() << " GOLDA" << RESET;
    std::cout << "\n - bron: ";
    display_item(checker_eq[1], 1);
    std::cout << "\n - oslona: ";
    display_item(checker_eq[2], 2);
    std::cout << "\n - mikstur leczniczych: " << checker.get_pots() << "\n\n";
}

void stat_check(const staty checker, const std::vector<item> checker_eq, const std::vector<status> checker_stat)
{
    std::cout << checker.get_subtype_name() << checker.get_name() << checker.get_title_name() << "\n" 
        << checker.get_hp() << "/" << checker.get_max_hp() << " HP | "
        << RED << checker.get_atk() + checker_eq[1].get_stat_total() << " = " << checker.get_atk() << " + "
        << checker_eq[1].get_stat_total() << " ATK" << RESET << " | "
        << BLUE << checker_eq[2].get_stat_total()  << " DEF" << RESET << " | "
        << checker.get_pots() << " POT | "
        << YELLOW << checker.get_gold() << " GOLDA\n" << RESET;
    status_check(checker_stat);
}

void status_check(const std::vector<status> checker_stat)
{
    bool disp = false;
    for (int i = 0; i < checker_stat.size(); ++i)
    {
        if (checker_stat[i].get_active() >= 1)
        {
            if (disp == true) { std::cout << " | "; }
            std::cout << checker_stat[i].get_name();
            if (checker_stat[i].get_active() == 1) { std::cout << " (" << checker_stat[i].get_dur_rem() << ")"; }
            else;
            disp = true;
        }
    }
    if (disp == true)
    {
        std::cout << "\n\n";
    }
    else { std::cout << "\n"; }
}

void display_item(const item disp_item, int slot)
{
    std::string disp_color = "";
    std::string disp_stat = "";
    disp_color = slot == 1 ? RED : BLUE;
    disp_stat = slot == 1 ? " ATK" + RESET : " DEF" + RESET;

    std::cout << disp_item.get_name() << " | " << disp_color << disp_item.get_stat_total() << disp_stat << ", " << YELLOW << disp_item.get_sell_price() << " GOLDA" << RESET;
}

void display_shop_item(const item disp_item, int slot)
{
    std::string disp_color = "";
    std::string disp_stat = "";
    disp_color = slot == 1 ? RED : BLUE;
    disp_stat = slot == 1 ? " ATK" + RESET : " DEF" + RESET;

    std::cout << disp_item.get_name() << " | " << disp_color << disp_item.get_stat_total() << disp_stat << ", " << YELLOW << disp_item.get_price() << " GOLDA" << RESET;
}


void equip_item(staty& player, std::vector<item>& player_eq, int slot, item& shop_item, std::vector<status>& player_status)
{
    if (slot >= 0 && slot < player_eq.size()) { player_eq[slot] = shop_item; }
    passive_status_apply(player, player_eq[slot], player_status, slot);
}

void unequip_item(staty& player, std::vector<item>& player_eq, int slot, std::vector<status>& player_status)
{
    item eq_empty;
    eq_empty.set_name("Nic");
    eq_empty.set_id(0);
    eq_empty.set_price(0);
    eq_empty.set_sell_price(0);
    eq_empty.set_stat_base(0);
    eq_empty.set_stat_ref(0);
    eq_empty.set_stat_total(0);
    player_eq[slot] = eq_empty; 
    passive_status_remove(slot, player_status);
}

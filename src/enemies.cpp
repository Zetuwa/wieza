#include <iostream>
#include "h/staty.h"
#include "h/global.h"
#include "h/dialogue.h"
#include "h/colors.h"


int typmoba(staty& player, staty& mob)
{
    swords.clear();
    shields.clear();
    new_swords(player);
    new_shields(player);
    int subtype_chance = losowanie(1, 4) + (player.get_level()-1);
    int random_subtype = losowanie(1, 4);
    if (subtype_chance > 4)
    {
        switch (random_subtype)
        {
        case 1:
        {
            mob.set_subtype_name(NAME + "Pospolity " + RESET);
            mob.set_gold(losowanie((mob.get_max_hp() * 13)/10, (mob.get_max_hp() * 17)/10));
            break;
        }
        case 2:
        {
            int shield_idx = losowanie(0, shields.size()-1);
            item shield = shields[shield_idx];
            if ((losowanie(1, 13) + player.get_level()) >= 13) { mob_item_reforge(player, shield); }
            equip_item(mob, mob_eq, 2, shield, mob_status);
            mob.set_subtype_name(NAME + "Bojazliwy " + RESET);
            (losowanie((mob.get_max_hp() * 15)/10, (mob.get_max_hp() * 2)));
            break;
        }
        case 3:
        {
            int sword_idx = losowanie(0, swords.size()-1);
            item sword = swords[sword_idx];
            if ((losowanie(1, 13) + player.get_level()) >= 13) { mob_item_reforge(player, sword); }
            mob.set_subtype_name(NAME + "Lajdacki " + RESET);
            equip_item(mob, mob_eq, 1, sword, mob_status);
            (losowanie((mob.get_max_hp() * 2), (mob.get_max_hp() * 3)));
            break;
        }
        case 4:
        {
            int sword_idx = losowanie(0, swords.size()-1);
            item sword = swords[sword_idx];
            int shield_idx = losowanie(0, shields.size()-1);
            item shield = shields[shield_idx];
            if ((losowanie(1, 10) + player.get_level()) >= 13) { mob_item_reforge(player, sword); }
            if ((losowanie(1, 10) + player.get_level()) >= 13) { mob_item_reforge(player, shield); }
            equip_item(mob, mob_eq, 2, shield, mob_status);
            equip_item(mob, mob_eq, 1, sword, mob_status);
            mob.set_subtype_name(NAME + "Doswiadczony " + RESET);
            break;
        }
        }
    }
    return 0;
}

void mob_item_reforge(staty& player, item& reforged_item)
{
    int w = losowanie(0, reforge_status.size() - 1);
    int stat = reforged_item.get_stat_base();

    reforge_status[0].set_value((stat * 2) / 10);
    reforge_status[1].set_value((stat * 4) / 10);
    reforge_status[2].set_value((stat * 6) / 10);
    reforge_status[3].set_value((stat * 8) / 10);

    reforge_status[4].set_value((stat * 3) / 10);
    reforge_status[5].set_value((stat * 3) / 10);
    reforge_status[6].set_value((stat * 3) / 10);

    reforged_item.set_stat_ref(reforge_status[w].get_value());
    reforged_item.set_stat_total(reforged_item.get_stat_base() + reforged_item.get_stat_ref());
    reforged_item.set_sell_price((reforged_item.get_sell_price() + (reforged_item.get_sell_price() * 25) / 100));
    reforged_item.set_price((reforged_item.get_price() + (reforged_item.get_price() * 50) / 100));
    reforged_item.set_name_ref(reforge_status[w].get_name());
    reforged_item.set_name(reforge_status[w].get_name() + reforged_item.get_name_rand());
    reforged_item.set_ref(1);
    reforged_item.set_ref_id(w);
}

void enemies(staty& player, staty& mob)
{
    passive_status_remove(1, mob_status);
    passive_status_remove(2, mob_status);
    unequip_item(mob, mob_eq, 1, mob_status); unequip_item(mob, mob_eq, 2, mob_status);
    mob.set_subtype_name(NAME + "Pospolity " + RESET);

        switch (mob.get_type())
        {
        case 1:
        {
            mob.set_name(NAME + "Poszukiwacz" + RESET);
            mob.set_max_hp(losowanie((player.get_max_hp() * 3) / 10, (player.get_max_hp() * 5) / 10) + (((mob.get_count() + 1) * 5) / 10) * (player.get_level() * 5 / 10));
            if (mob.get_max_hp() == 0) { mob.set_max_hp(1); }
            mob.set_hp(mob.get_max_hp());
			mob.set_atk(losowanie((mob.get_max_hp()*3)/10, (mob.get_max_hp() * 5)/10 + (((mob.get_count() + 1) * 5) / 10) * (player.get_level() * 5 / 10)));
			mob.set_gold(losowanie((mob.get_max_hp() * 8)/10, (mob.get_max_hp() * 16)/10));
            mob.set_pots(losowanie(0, 2));
            mob.set_subtype(typmoba(player, mob));
            break;
        }
        case 2:
        {
            mob.set_name(NAME + "Lotr" + RESET);
            mob.set_max_hp(losowanie(static_cast<int>(player.get_max_hp() * 4)/10, (player.get_max_hp() * 6)/10) + (((mob.get_count() + 1) * 5) / 10) * (player.get_level() * 5 / 10));
            if (mob.get_max_hp() == 0) { mob.set_max_hp(1); }
            mob.set_hp(mob.get_max_hp());
            mob.set_atk(losowanie(static_cast<int>(mob.get_max_hp() * 4)/10, (mob.get_max_hp() * 6)/10 + (((mob.get_count() + 1) * 5) / 10) * (player.get_level() * 5 / 10)));
            mob.set_gold(losowanie((mob.get_max_hp() * 11)/10, (mob.get_max_hp() * 18)/10));
            mob.set_pots(losowanie(1, 5));
            mob.set_subtype(typmoba(player, mob));
            break;

        }
        case 3:
        {
            mob.set_name(NAME + "Rycerz" + RESET);
            int base_hp_min = static_cast<int>(player.get_max_hp() * 0.7);
            int base_hp_max = static_cast<int>(player.get_max_hp() * 1.4);
            int base_hp = losowanie(base_hp_min, base_hp_max);

            int extra_hp = static_cast<int>((mob.get_count() + 1) * 0.5) * static_cast<int>(player.get_level() * 0.5);

            int total_hp = base_hp + extra_hp;
            if (total_hp < 1) total_hp = 1;

            mob.set_max_hp(total_hp);
            mob.set_hp(total_hp);

            int atk_min = static_cast<int>(mob.get_max_hp() * 0.2);
            int atk_max = static_cast<int>(mob.get_max_hp() * 0.4) + extra_hp;
            mob.set_atk(losowanie(atk_min, atk_max));

            int gold_min = static_cast<int>((mob.get_max_hp() * 12) / 10);
            int gold_max = mob.get_max_hp() * 2;
            mob.set_gold(losowanie(gold_min, gold_max));

            mob.set_pots(losowanie(2, 6));
            mob.set_subtype(typmoba(player, mob));
            break;
        }
    }
        mob.set_gold(mob.get_gold() + (mob_eq[1].get_price() / 10) + (mob_eq[2].get_price() / 10));
        int name = losowanie(0, mob_names.size() - 1);
        mob.set_title_name(NAME + " - " + mob_names[name] + RESET);
}

int boss1(staty& player, staty& mob)
{
    mob_status.clear();
    mob.set_max_hp(player.get_max_hp()*10);
    mob.set_hp(mob.get_max_hp());

    mob.set_atk(player.get_atk());
    mob.set_gold(losowanie((player.get_gold() / 10),(player.get_gold() / 6)));
    mob.set_pots(losowanie(0, 4));
    mob.set_subtype_name("");
    return 0;
}

int boss2(staty& player, staty& mob)
{
    mob_status.clear();
    int sword_idx = losowanie(0, swords.size() - 1);
    item sword = swords[sword_idx];
    int shield_idx = losowanie(0, shields.size() - 1);
    item shield = shields[shield_idx];
    mob.set_name(SK_NAME);
    mob_item_reforge(player, shield);
    mob_item_reforge(player, sword);
    equip_item(mob, mob_eq, 2, shield, mob_status);
    equip_item(mob, mob_eq, 1, sword, mob_status);
    mob.set_max_hp(player.get_max_hp()*20);
    mob.set_hp(mob.get_max_hp());
    mob.set_atk(player.get_atk());
    mob.set_gold(losowanie((player.get_gold() / 2), player.get_gold()));
    mob.set_pots(losowanie(player.get_pots() / 2, player.get_pots()));
    return 0;
}
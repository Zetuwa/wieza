#include <iostream>
#include "h/global.h"
#include "h/dialogue.h"

void pots_check(const std::vector<item>& pots)
{
    int count = 0;
    bool disp = false;
    for (int i = 1; i < pots.size(); ++i)
    {
        if (pots[i].get_ref() >= 1)
        {
            std::cout << count +1 << ". " << pots[i].get_name() << " | " << pots[i].get_ref() << " w ekwipunku\n";
            count = count + 1;
            disp = true;
        }
    }
    if (disp == true)
    {
        std::cout << "\n\n";
    }
}

std::vector<int> pots_to_use(const std::vector<item>& pots)
{
    std::vector<int> av_pots;
    int count = 0;
    for (int i = 1; i < pots.size(); ++i)
    {
        if (pots[i].get_ref() >= 1)
        {
        av_pots.push_back(i);
        ++count;
        }
    }
    return av_pots;
}

void pot_use(int pot, staty& player, int& atk_cost, int& hp_cost, bool& combat)
{
    system("cls");
    if (pot == 1) 
    {
        if (player.get_hp() >= player.get_max_hp())
        {
            std::cout << "Nie potrzebujesz teraz leczenia!\n\n";
            return;
        }
        else 
        {
            if (combat == false)
            {
                player.set_hp(player.get_max_hp());
                std::cout << player.get_name() << " leczy sie calkowicie!\n\n";
                pot_delete(pot);
                player.set_pots(player.get_pots() - 1);
            }
            else { heal(player); pot_delete(pot);}
        }
        return;
    }
    
    if (pot == 2) 
    {
        if (combat == false) {
            pot_delete(pot); system("cls"); save_game(player, atk_cost, hp_cost);
        }
        else { system("cls"); std::cout << "Nie mozesz teraz zapisac!\n\n"; return;}
    }
    if (pot == 3) { apply_status(1, 2, player, player_status); pot_delete(pot); }
    if (pot == 4) { apply_status(2, 1, player, player_status); pot_delete(pot); }
    if (pot == 5) { if (status_search_id(player_status, 3) == 1) { status_cure(player, player_status, 3); pot_delete(pot);
    } else { std::cout << "Nie potrzebujesz teraz leczenia!\n\n"; return; } }
    if (pot == 6) { if (status_search_id(player_status, 7) == 1) { status_cure(player, player_status, 7); pot_delete(pot);
    } else { std::cout << "Nie potrzebujesz teraz leczenia!\n\n"; return; } }

    
}

void pot_delete(int pot)
{
    std::cout << "Zuzyto: " << pots[pot].get_name() << "!\n";
    pots[pot].set_ref(pots[pot].get_ref() - 1);
}

int pots_menu(staty& player, int& atk_cost, int& hp_cost, bool& combat)
{
    std::vector<int> av_pots = pots_to_use(pots);
    if (av_pots.empty()) { system("cls"); std::cout << "Nie masz zadnych potek!\n\n"; return 0; }
    while (true)
    {
        stat_check(player, player_eq, player_status);
        std::vector<int> av_pots = pots_to_use(pots);
        pots_check(pots);
        if (av_pots.empty()) { std::cout << "Nie masz zadnych potek!\n\n"; return w(); }
        std::cout << "Wybierz potke lub kliknij " << av_pots.size() + 1 << " zeby wrocic\n\n";
        int x = 0;
        int w = walidacja(x);

        if (w < 0 || w > av_pots.size()+1)
        {
            std::cout << "Wybierz jedno z " << av_pots.size() + 1 << " cymbale!!!!!!!!\n";
        }
        
        if (w == av_pots.size() + 1)
        {
            system("cls");
            return 0;
        }
        int idx = av_pots[w - 1];

        if (pots[idx].get_id() == 3 && passive_status_check(1, player_status) == 1) { system("cls"); std::cout << "Nie mozesz uzyc ponownie tej potki!\n\n"; }
        else 
        {
            pot_use(idx, player, atk_cost, hp_cost, combat);
            if (combat == true) { return pots[idx].get_id(); }
        }
    }
}
#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "h/staty.h"
#include "h/itemclass.h"
#include "h/status.h"
#include "h/tracker.h"
#include "miniaudio.h"

extern std::vector<item> swords;
extern std::vector<item> shields;
extern std::vector<item> dep_swords;
extern std::vector<item> dep_shields;
extern std::vector<item> pots;
extern std::vector<item> player_eq;
extern std::vector<item> mob_eq;

extern std::vector<staty> mobs;
extern std::vector<staty> boss;

extern std::vector<tracker*> trackers;

extern std::vector<status> reforge_status;
extern std::vector<status> stat_baseus;
extern std::vector<status> player_status;
extern std::vector<status> mob_status;

extern tracker gold_earned;
extern tracker gold_spent;
extern tracker battles_fought;
extern tracker battles_won;
extern tracker escapes;

extern bool shop_ref;

extern bool event5_done, event5_ip, event10_done, event10_ip;

extern bool music_act;

extern ma_engine engine;
extern ma_sound music;

void baza_init(staty& player);
void status_init();


int typmoba(staty& player, staty& mob);
void enemies(staty& player, staty& mob);
int boss1(staty& player, staty& mob);
int boss2(staty& player, staty& mob);
void mob_item_reforge(staty& player, item& reforged_item);

void echoheal(staty& healer, staty& opp);
int echoattack(staty& attacker, staty& target, std::vector<status>& attacker_status, std::vector<status>& target_status, std::vector<item> attacker_eq, std::vector<item> target_eq);
int echoturn(staty& player, staty& mob, int& atk_cost, int& hp_cost);
int item_swap(staty& attacker, staty& target, std::vector<item>& attacker_eq, std::vector<item>& target_eq, int swap_slot, std::vector<status>& attacker_status, std::vector<status>& target_status);
void echo_dialogue(staty& player, staty& mob);
int event5_fight(staty& player, int& atk_cost, int& hp_cost);


int sknewitem(staty& player, staty& mob);
int skturn(staty& player, staty& mob, int& atk_cost, int& hp_cost);
void skdialogue(staty& player, staty& mob);
int event10_fight(staty& player, int& atk_cost, int& hp_cost);


int w();
int intro();
int event5_warning(staty& player);
int event5(staty& player);
int event10_warning(staty& player);
int event10(staty& player);
int end(staty& player);


void gen_sword(staty& player);
void new_swords(staty& player);
void gen_shield(staty& player);
void new_shields(staty& player);


void levelling(staty& player, int& atk_cost, int& hp_cost);
void red_ledger(staty& player);
void check_event(staty& player);
int menu(staty& player, int& atk_cost, int& hp_cost);


int attack(staty& attacker, staty& target, std::vector<status>& attacker_status, std::vector<status>& target_status, std::vector<item> attacker_eq, std::vector<item> target_eq);
int mobturn(staty& player, staty& mob, int& atk_cost, int& hp_cost);
void dialogue(staty& player, staty& mob);
int polowanie_menu(staty& player, int& atk_cost, int& hp_cost);


void shop_refresh(staty& player);
void shopkeep_greet(staty& player);
void shopkeep_farewell();
int deposit_menu(staty& player, item& shop_item, int slot);
int deposit_take(staty& player, item& shop_item, int slot);
int price_validate(staty& player, item& shop_item, int slot);
int price_check(staty player, item shop_item);
int buy_item(staty& player, item& shop_item, int slot, std::vector<item>& shop_item_vector);
int buy_item_list(staty& player, std::vector<item>& shop_item_vector, int slot);
int buy_menu(staty& player);
int buy_potion_menu(staty& player);
int sell_item(staty& player, item shop_item, std::vector<item>& shop_item_vector, int slot);
int sell_menu(staty& player);
int shop(staty& player);


void workshop_sk_greet(staty& player);
int losowanie_low(int min, int max);
int reforge_price_check(staty& player, item& shop_item);
int reforge_alert(staty& player, item& reforged_item, int slot);
int reforging(staty& player, int slot);
void reforge_types(staty& player, item& reforged_item);
int reforge_menu(staty& player);
int workshop_menu(staty& player, int& atk_cost, int& hp_cost);

void save_game(const staty& player, const int& atk_cost, const int& hp_cost);
void load_game(staty& player, int& atk_cost, int& hp_cost, std::vector<staty>& mobs, std::vector<staty>& boss, std::vector<item>& player_eq, std::vector<item>& swords, std::vector<item>& shields, std::vector<item>& pots);

int losowanie(int min, int max);
void heal(staty& healer);
int walidacja(int& x);

void reset(staty& player, int& atk_cost, int& hp_cost);
int death(staty& player, int& atk_cost, int& hp_cost);

void eq_check(const staty checker, const std::vector<item> checker_eq);
void stat_check(const staty checker, const std::vector<item> checker_eq, const std::vector<status> checker_stat);
void status_check(const std::vector<status> checker_stat);
void display_item(const item disp_item, int slot);
void display_shop_item(const item disp_item, int slot);

void name(staty& player);

void equip_item(staty& player, std::vector<item>& player_eq, int slot, item& shop_item, std::vector<status>& player_status);
void unequip_item(staty& player, std::vector<item>& player_eq, int slot, std::vector<status>& player_status);


int pots_menu(staty& player, int& atk_cost, int& hp_cost, bool& combat);
void pots_check(const std::vector<item>& pots);
std::vector<int> pots_to_use(const std::vector<item>& pots);
void pot_use(int pot, staty& player, int& atk_cost, int& hp_cost, bool& combat);
void pot_delete(int pot);


void status_countdown(std::vector <status>& stat);
void apply_status(int s_idx, int active_type, staty target, std::vector<status>& target_status);
void status_clear(std::vector<status>& target_status);

int passive_status_check(int s_idx, std::vector<status>& target_status);
void passive_status_activation(staty& attacker, std::vector<status>& attacker_status, staty& target, std::vector<status>& target_status);
void passive_status_remove(int eq_idx, std::vector <status>& target_status);
void passive_status_apply(staty& player, item& equipped_item, std::vector<status>& player_status, int slot);

void passive_status_effect(int& status_idx, staty& attacker, std::vector<status>& attacker_status, staty& target, std::vector<status>& target_status);
void status_effect_check(staty& attacker, std::vector<status>& attacker_status, staty& target, std::vector<status>& target_status, int totaldmg);

void status_dmgperturn_effect(staty& attacker, staty& target, int status_idx, int impact);
void status_bloodtogoold_effect(staty& attacker, int totaldmg);
bool status_stun_effect(staty& target, std::vector<status>& target_status);
bool status_corvus_effect(std::vector<status>& target_status);

void status_cure(staty target, std::vector<status>& target_status, int s_idx);

int status_search_id(std::vector<status>& target_status, int s_idx);


void mus_play(const char* filename);

void mus_stop();
void mus_play_loop(const char* filename);
void mus_play(const char* filename);
void mus_menu();
void mus_battle();
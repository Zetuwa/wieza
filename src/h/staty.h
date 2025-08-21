 #pragma once

class staty
{
private:
    std::string name = "";
    int hp = 0;
    int atk = 0;
    int max_hp = 0;
    int gold = 0;
    int pots = 0;
    int type = 0;
    int subtype = 0;
    std::string subtype_name = "";
    std::string title_name = "";
    int count = 0 ;
    int escape_tries = 0;
    int level = 0;
    int steps = 0;
    int steps_remaining = 0;

public:
    void set_name(const std::string name_val) { name = name_val; }
    void set_hp(int hp_val) { hp = hp_val; }
    void set_atk(int atk_val) { atk = atk_val; }
    void set_max_hp(int max_hp_val) { max_hp = max_hp_val; }
    void set_gold(int gold_val) { gold = gold_val; }
    void set_pots(int pots_val) { pots = pots_val; }
    void set_type(int type_val) { type = type_val; }
    void set_subtype(int subtype_val) { subtype = subtype_val; }
    void set_subtype_name(const std::string subtypename_val) { subtype_name = subtypename_val; }
    void set_title_name(const std::string title_val) { title_name = title_val; }
    void set_count(int count_val) { count = count_val; }
    void set_escape_tries(int escape_tries_val) { escape_tries = escape_tries_val; }
    void set_level(int level_val) { level = level_val; }
    void set_steps(int steps_val) { steps = steps_val; }
    void set_steps_remaining(int steps_remaining_val) { steps_remaining = steps_remaining_val; }

    std::string get_name() const { return name; }
    int get_hp() const { return hp; }
    int get_atk() const { return atk; }
    int get_max_hp() const { return max_hp; }
    int get_gold() const { return gold; }
    int get_pots() const { return pots; }
    int get_type() const { return type; }
    int get_subtype() const { return subtype; }
    std::string get_subtype_name() const { return subtype_name; }
    std::string get_title_name() const { return title_name; }
    int get_count() const { return count; }
    int get_escape_tries() const { return escape_tries; }
    int get_level() const { return level; }
    int get_steps() const { return steps; }
    int get_steps_remaining() const { return steps_remaining; }
};
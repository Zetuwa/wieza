#pragma once
#include <string>

class status
{
private:
	std::string name = "";
	int id = 0;
	int value = 0;
	int active = 0;
	int dur = 0;
	int dur_rem = 0;

public:
	void set_name(const std::string name_val) { name = name_val; }
	void set_id(const int id_val) { id = id_val; }
	void set_value(const int value_val) { value = value_val; }
	void set_active(const int active_val) { active = active_val; }
	void set_dur(const int dur_val) { dur = dur_val; }
	void set_dur_rem(const int dur_rem_val) { dur_rem = dur_rem_val; }

	std::string get_name() const { return name; }
	int get_id() const { return id; }
	int get_value() const { return value; }
	int get_active() const { return active; }
	int get_dur() const { return dur; }
	int get_dur_rem() const { return dur_rem; }
};

enum StatusEffect
{
	FIRE = 3, ICE = 7, STUN = 11
};
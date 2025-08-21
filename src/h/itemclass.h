#pragma once
#include <iostream>
#include <string>

class item {
private:
	std::string name = "";
	std::string name_rand = "";
	std::string name_ref = "";
	int id = 0;
	int price = 0;
	int sell_price = 0;
	int ref = 0;
	int ref_id = 0;
	int stat_ref = 0;
	int stat_base = 0;
	int stat_total = 0;
	int dep = 0;
	
public:
	void set_name(const std::string& name_val){name = name_val;}
	void set_name_ref(const std::string& name_ref_val) { name_ref = name_ref_val; }
	void set_name_rand(const std::string& name_rand_val) { name_rand = name_rand_val; }
	void set_id(int id_val){id = id_val;}
	void set_price(int price_val){price = price_val;}
	void set_sell_price(int sell_price_val){sell_price = sell_price_val;}
	void set_ref(int ref_val) { ref = ref_val; }
	void set_ref_id(int ref_id_val) { ref_id = ref_id_val; }
	void set_stat_ref(int stat_ref_val) { stat_ref = stat_ref_val; }
	void set_stat_base(int stat_base_val) { stat_base = stat_base_val; }
	void set_stat_total(int stat_total_val) { stat_total = stat_total_val; }
	void set_dep(int dep_val) { dep = dep_val; }

	std::string get_name() const{return name;}
	std::string get_name_ref() const { return name_ref; }
	std::string get_name_rand() const { return name_rand; }
	int get_id() const {return id;}
	int get_price() const {return price;}
	int get_sell_price() const {return sell_price;}
	int get_ref() const { return ref; }
	int get_ref_id() const { return ref_id; }
	int get_stat_ref() const { return stat_ref; }
	int get_stat_base() const { return stat_base; }
	int get_stat_total() const { return stat_total; }
	int get_dep() const { return dep; }
	
};
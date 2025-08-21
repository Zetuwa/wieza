#pragma once
#include <string>

class tracker 
{
private:
	
	std::string name;
	int value;

public:
	void set_name(const std::string& name_val) { name = name_val; }
	void set_value(int value_val) { value = value_val; }
	std::string get_name() { return name; }
	int get_value() { return value; }
};

#pragma once
#include <vector>
#include <string>
// Create a Character struct in a new file
struct Character
{
	// The character should store a name,   
	const char* name;
	// health,
	int health;
	// attack power,
	int attackPower;
	// and inventory(collection of strings)
	std::vector<std::string> inventory;
};
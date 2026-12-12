#pragma once
#include "Helper.h"
#include "Character.h"
#include <iostream>
#include <string>
// Create a namespace in a new file for the CharacterFunctions
namespace CharacterFunctions
{
	// Make the below methods

	// Create Character
	// Pass in parameters for the name, 
	inline Character CreateCharacter(const char* name, // // Name should be immutable(const)
		// health,
		int health,
		// and attack power
		int attackPower)
		// (not the inventory!)
	{
		// // You will be using the scope braces to do this similar to how you use 
		return Character{ name, health, attackPower,{} };
		// the parenthesis in a constructor.
	}

	// Attack		
	// Pass in an immutable Character reference for the invoking character and an immutable character reference for the receiving character
	inline Character Attack(const Character& attacker, const Character& receiver)
	{
		// Return a Character with the attack damage applied to their health in a single return statement
		return Character{
			receiver.name, // all members values of receiver assigned to new returned Character, starting with char pointer array of name
			// Note : Use a ternary statement for changing the health to ensure health does not drop below 0.
			receiver.health - attacker.attackPower < 0
			? 0
			: receiver.health - attacker.attackPower, // assign the difference of receiver's health and attacker's attack power values to new Character as health
			receiver.attackPower, // assign receiver's attack power to new Character
			receiver.inventory }; // assign receiver's inventory vector of strings to new Character
	}

	// creating random dialogue for Evelyn to add to the immersive experience
	inline std::string GetEvelynDialogue()
	{
		// creating a static immutable vector of strings to detail what random dialogue has been spoken
		static const std::vector<std::string> dialogue =
		{
			"I was supposed to be doing laundry today!",
			"I know kung fu in at least one universe!",
			"I have no idea what is happening anymore!",
			"Maybe we should try being nice for once.",
			"My taxes are still not finished?!",
			"I am literally fighting the meaning of existence!",
			"I am paying attention!",
			"I am fighting the chew chew backa!",
			"I will never stop. I am your MOTHER!",
			"I have a tax appointment tomorrow. \nCan we PLEASE do this quickly?",
			"I don't understand what's happening, \nbut I'm going to hit you anyway!",
			"I run a laundromat! I am NOT qualified for this!",
			"Is this covered by my insurance?",
			"I have made so many mistakes today.",
			"I just wanted to file my taxes!",
			"Why does every universe have to be so complicated?",
			"I'm too old for this multiversal nonsense!",
			"You know what? I'm done being reasonable!",
			"I have absolutely no idea what I'm doing!"
		};
		// use the size of the vector to randomly generate one of the random lines and return the dialogue string
		return dialogue[rand() % dialogue.size()];
	}

	// creating random dialogue for Jobu to add to the immersive experience
	inline std::string GetJobuDialogue()
	{
		// creating a static immutable vector of strings to detail what random dialogue has been spoken
		static const std::vector<std::string> dialogue =
		{
			"Nothing matters. Pass the snacks.",
			"I have seen infinite universes. This is still \n...disappointing.",
			"Your reality has terrible interior decorating.",
			"I could destroy everything, but I'm just lazy.",
			"Do you ever wonder if the universe is just a \ngiant mistake?",
			"Nice one. You have confused an infinite being.",
			"Nothing matters. Not even your inventory.",
			"I haven't transcended the need for dialogue.",
			"Nothing matters. Especially this conversation.",
			"I've seen infinite universes. \nYou're not particularly impressive.",
			"Do you ever wonder why we're even doing this?",
			"I could be anywhere right now. And yet, here we are.",
			"Reality is just a suggestion.",
			"I'm bored. Entertain me.",
			"I have transcended your concept of consequences.",
			"What if the real enemy was the friends we made \nalong the way?",
			"I've experienced everything. \nIncluding this disappointing interaction.",
			"Welcome to the end of everything. Please enjoy your stay.",
			"Pain is temporary. The void is forever.",
			"I can be anything. Literally anything.",
			"Another universe, another disappointment.",
			"I think I'll try being invincible today.",
			"The possibilities are endless. ...Unfortunately."
		};
		// use the size of the vector to randomly generate one of the random lines and return the dialogue string
		return dialogue[rand() % dialogue.size()];
	}

	// Heal
	// Pass in an immutable Character reference for the character and the amount of health to heal.
	inline Character Heal(const Character& character, int healingAmount) // Note : There no maximum health value so no need to cap this
	{
		// Return a Character with the healing applied to their health in a single return statement
		return Character{
			character.name, // assign name of immutable character reference to new Character
			character.health + healingAmount, // assign sum of immutable character reference health and the healing amount values to new Character health
			character.attackPower, // assign attack power of immutable character reference to new Character
			character.inventory // assign inventory vector of immutable character reference to new Character
		};
	}

	// AddItem
	// Pass in an immutable Character reference for the character we are updating the inventory for, and an immutable string for the name of the item we are making
	inline Character AddItem(const Character& character, const std::string& item)
	{
		// Make a Character object that is assigned the Character parameter
		Character updatedCharacter = character;
		// Update the Character object’s inventory with the item being passed in
		updatedCharacter.inventory.push_back(item);
		// Return the Character object with the updated inventory.
		return updatedCharacter;
	}

	inline Character RemoveItem(Character character)
	{
		if (character.inventory.empty()) // check for empty inventory
		{
			return character; // return invoking character if inventory is empty
		}
		int randomIndex = rand() % character.inventory.size(); // choose a random index of the inventory vector of string items
		std::cout << Helper::YELLOW
			<< character.name << " dropped: "
			<< character.inventory[randomIndex] << "!\n"
			<< Helper::RESET;
		// use the random index to erase an item from the inventory vector of strings for the character
		character.inventory.erase(character.inventory.begin() + randomIndex);

		return character; // return invoking character with inventory change
	}

	// Display Inventory
	// Pass in an immutable Character reference
	inline void DisplayInventory(const Character& character)
	{
		// output to the console the character name and that this will be their inventory list
		std::cout << Helper::CYAN << "----------------------------------------------\n"; // horizontal divide for formatting
		std::cout << character.name << "'s Inventory:\n";
		// iterate through the vector of string items for the character inventory
		for (const std::string& item : character.inventory)
		{
			// Print the Inventory of that Character
			std::cout << "\t- " << item << '\n';
		}
		std::cout << Helper::RESET;
		// This method has no return
	}


	inline void PrintHealthBar(const Character& character)
	{
		const int MAX_HEALTH = 100;
		const int BAR_WIDTH = 20;

		int currentHealth = character.health;

		if (currentHealth > MAX_HEALTH)
			currentHealth = MAX_HEALTH;

		if (currentHealth < 0)
			currentHealth = 0;

		int filledBars = currentHealth * BAR_WIDTH / MAX_HEALTH;

		std::cout << character.name << " ";

		// Determine the filled bar color.
		if (currentHealth > 50)
			std::cout << Helper::GREEN;
		else if (currentHealth > 25)
			std::cout << Helper::YELLOW;
		else
			std::cout << Helper::RED;

		for (int i = 0; i < filledBars; i++)
			std::cout << "█";

		// Display the remaining empty portion.
		std::cout << Helper::RED;

		for (int i = filledBars; i < BAR_WIDTH; i++)
			std::cout << "█";

		std::cout << Helper::RESET << " "
			<< character.health << " / "
			<< MAX_HEALTH << " HP\n";
	}

	inline void PrintStats(const Character& character)
	{
		std::cout << Helper::CYAN;
		PrintHealthBar(character);
		std::cout << Helper::RESET;
	}

	inline void PrintDetailedStats(const Character& character)
	{
		std::cout << Helper::CYAN
			<< "\n========== CHARACTER STATUS ==========\n";

		PrintHealthBar(character);

		std::cout << "Attack Power: "
			<< character.attackPower << '\n';

		std::cout << "Inventory:\n";

		for (const std::string& item : character.inventory)
		{
			std::cout << "- " << item << '\n';
		}

		std::cout << "======================================\n"
			<< Helper::RESET;
	}
}
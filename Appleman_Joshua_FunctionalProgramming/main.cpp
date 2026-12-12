// Appleman_Joshua_FunctionalProgramming.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include "CharacterFunctions.h"
#include "Helper.h"
#include "GameEvents.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <Windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    // Seed the random number generator with time(NULL)
    srand(time(NULL));
    // This should be the only seed in your project as rand only needs to be seeded once.
    // If you have more than one srand() call to seed the random number generator 
    // then it can result in weird things happening with the numbers generated.
    std::cout << "Welcome to Bad RPG\n"; // Print out "Welcome to Bad RPG\n"
    Helper::BannerRPG(); // Call the function to display my multicolor banner
    // this is a new Helper namespace function I created for this lab
    // For it to work, I also defined the string color values to call throughout the lab
    // to format my output text based on type of information: stats, random multiverse occurrences (20% chance), item drops (20% chance),
    // dialogue, healing, attack, and so on
    // Create two Character objects
        // One will have an identifier of hero, the other an identifier of villain.
        // Choose a hero / villain pair using whatever names you wish.
        // For example :
        // Joe vs Jason
        // Cloud vs Sephiroth
        // Goku vs Frieza
    // Give the both Character objects 100 health and 15 attack power
    Character hero = CharacterFunctions::CreateCharacter("Evelyn Wang", 100, 15);
    Character villain = CharacterFunctions::CreateCharacter("Jobu Tupaki", 100, 15);
    // printing out the VS information under the top banner now that I have created the characters and can display their names here
    std::cout << "        " << hero.name << " VS. " << villain.name << "\n";
    // Hero Inventory
    // Give the hero 5 items, you can choose what they are
    // Use the AddItem Method
    hero = CharacterFunctions::AddItem(hero, "Auditor of the Year Award");
    hero = CharacterFunctions::AddItem(hero, "Waymand's Fanny Pack");
    hero = CharacterFunctions::AddItem(hero, "Laundromat Receipt");
    hero = CharacterFunctions::AddItem(hero, "IRS Tax Documents");
    hero = CharacterFunctions::AddItem(hero, "Spinning Sign");
    // Villain Inventory
    // Give the villain 3 items, you can choose what they are
    // Use the AddItem Method
    villain = CharacterFunctions::AddItem(villain, "Everything Bagel");
    villain = CharacterFunctions::AddItem(villain, "Multiversal Wardrobe");
    villain = CharacterFunctions::AddItem(villain, "Existential Dread");
    std::cout << '\n'; // space for formatting between functions
    // Print the stats of the hero
    CharacterFunctions::PrintStats(hero);
    // Print the inventory of the hero
    CharacterFunctions::DisplayInventory(hero);
    std::cout << '\n';
    // Print the stats of the villain
    CharacterFunctions::PrintStats(villain);
    // Print the inventory of the villian
    CharacterFunctions::DisplayInventory(villain);
    Helper::BannerRPG(); // Call the function to display my multicolor banner before the pause console window prompt to being the auto run RPG
    std::cout << "Press ENTER to load the multiverse. \nBattle will begin once you hit ENTER again.\n"; // prompt the user to hit ENTER to load program and unpause the console window
    Helper::PauseConsoleWindow(); // Call Helper function to pause the console window
    std::cout << "\n\nBATTLE TO DECIDE THE FATE OF THE MULTIVERSE...\n\n";
    // Create a Program Loop
    int rockUniverseTurns = 0; // creating counter to track events, if triggered
    int heroAttacks = 0;
    int heroHeals = 0;
    int heroDrops = 0;
    int heroSpeaks = 0;
    int villainAttacks = 0;
    int villainHeals = 0;
    int villainDrops = 0;
    int villainSpeaks = 0;
    int hotdogFingers = 0;
    int rockUniverse = 0;
    int weAreRocks = 0;
    int everythingBagel = 0;
    int googlyEyes = 0;
    int auditIRS = 0;
    int mimeBox = 0;
    int makeItWork = 0;
    while (hero.health > 0 && villain.health > 0) // continue loop while both characters still have health, this check is completed at the start and then again AFTER random healing for each turn
    {
        if (rockUniverseTurns > 0) // Check if Rock Universe is in effect
        {
            rockUniverseTurns--; // reduce the value of turns remaining in the Rock Universe
            // reduce count first so count remaining shows properly below
            // while turns in the Rock Universe (character time out) remain
            // instead of allowing the standard loop to complete, print this message for the events happening in the Rock Universe instead
            std::cout << Helper::ORANGE 
                << "\nThe battle remains suspended in the Rock Universe...\n"
                << "Existence is meaningless. The rocks are eternal.\n"
                << "Turns remaining: " << rockUniverseTurns
                << "\n\n-----------------------------------------------\n" // horizontal divide for formatting
                << Helper::RESET;
            weAreRocks++; // increase the count of inactive turns spent as rocks
            continue;
        }
        // Random Multiverse Event (25% chance)
        if (rockUniverseTurns == 0 && rand() % 4 == 0) // only allow a random event to trigger if Rock Universe is not active and the random number generator allows the chance
        {
            int event = GameEvents::GetRandomEvent(); // randomly select an event int value
            // output alert to the console that a multiverse event has triggered
            std::cout << Helper::ORANGE
                << "\n*** CAUTION! MULTIVERSE EVENT TRIGGERED! ***\n";
            // use the int value to determine which multiverse event to call
            if (event == 0) // activate 1st random event
            {
                // this event damages both characters by 5 health
                GameEvents::EverythingBagelEvent(hero, villain);
                everythingBagel++; // increase the count of everything bagel spawns
            }
            else if (event == 1) // activate 2nd random event
            {
                // this event applies an increase of 10 health to one character selected randomly
                GameEvents::GooglyEyeEvent(hero, villain);
                googlyEyes++; // increase the count of googly eye special heals
            }
            else if (event == 2) // activate 3rd random event
            {
                // this event permanently decreases the attack power of both characters by 5
                GameEvents::HotDogFingerEvent(hero, villain, hotdogFingers);
                // Display Updated Character Stats
                CharacterFunctions::PrintDetailedStats(hero);
                CharacterFunctions::PrintDetailedStats(villain);
                hotdogFingers++; // increase the count of hot dog finger debuffs
            }
            else if (event == 3) // activate 4th random event
            {
                //this event transforms both characters into rocks in the Rock Universe, preventing any action (attack, heal, multiverse event triggers) for 3 turns
                GameEvents::RockUniverseEvent();
                rockUniverse++; // increase the count of visits to the Rock Universe
                rockUniverseTurns = 4; // setting the counter for Rock Universe inactive turns to 4, 
                //this will be immediately reduced to 3 in the next if statement following the random event if else loop
                std::cout << hero.name << " & " << villain.name << " are petrified as rocks \nand unable to move for 3 turns.\n";
                heroSpeaks += 2; // add event dialogue to speaking counter
                villainSpeaks += 2; // add event dialogue to speaking counter
            }
            else if (event == 4) // activate 5th random event
            {
                GameEvents::IRSAudit(hero, villain);
                auditIRS++; // increase the count of IRS audits
            }
            else if (event == 5) // activate 6th random event
            {
                GameEvents::TrappedInBox(hero, villain);
                mimeBox++; // incease the count of invisible boxes escaped
            }
            else if (event == 6) // activate 7th random event
            {
                GameEvents::FashionEmergencyEvent(hero, villain);
                makeItWork++;
                heroSpeaks += 4; // add event dialogue to speaking counter for hero
                villainSpeaks += 4; // add event dialogue to speaking counter for villain
            }
            std::cout << Helper::RESET << '\n';
            std::cout << "-----------------------------------------------\n"; // horizontal divide for formatting
        }
        if (rockUniverseTurns > 0) // check if Rock Universe is in effect (only immediately following activation) and reduce the count before starting the loop again from the start
        {
            rockUniverseTurns--; // reduce turns left in the Rock Universe by 1 for the next loop
            continue;
        }
        // Use your CoinFlip method to help you decide who gets attacked
        // If heads(true) have hero attack the villain
        // If tails(false) have the villain attack the hero
        // Determine who attacks
        
        if (Helper::CoinFlip())
        {
            // If heads(true) have hero attack the villain
            villain = CharacterFunctions::Attack(hero, villain);
            heroAttacks++; // increase the count of hero attacks
            // Print out the name of the Character attacking who and by how much damage
            // The damage dealt should always be equal to the character’s attack power
            std::cout << Helper::RED
              << hero.name << " attacks "
                << villain.name << " for "
                << hero.attackPower << " damage!"
                << Helper::RESET << '\n';
            // 25% chance for Jobu to drop an item when hit
            if (rand() % 4 == 0)
            {
                // call the remove item function for villain
                villain = CharacterFunctions::RemoveItem(villain);
                villainDrops++; // increase the count of villain item drops
            }
            // Print out the stats of the character that got affected by the attack
            CharacterFunctions::PrintStats(villain);
        }
        else
        {
        // If tails(false) have the villain attack the hero
            hero = CharacterFunctions::Attack(villain, hero);
            villainAttacks++; // increase the count of villain attacks
            // Print out the name of the Character attacking who and by how much damage
            // The damage dealt should always be equal to the character’s attack power
            std::cout << Helper::RED
                << villain.name << " attacks "
                << hero.name << " for "
                << villain.attackPower << " damage!"
                << Helper::RESET << '\n';
            // 25% chance for Evelyn to drop an item when hit
            if (rand() % 4 == 0)
            {
                // call the remove item function for hero
                hero = CharacterFunctions::RemoveItem(hero);
                heroDrops++; // increase the count of hero item drops
            }
           // Print out the stats of the character that got affected by the attack
           CharacterFunctions::PrintStats(hero);
        }
        // adding random character dialogue after each attack
        // // Determine who speaks
        if (Helper::CoinFlip())
        {
            // If heads(true) have hero speak
            std::cout << "\n" << Helper::LIGHT_PINK << "[Evelyn]\n" 
                << "\"" << CharacterFunctions::GetEvelynDialogue() << "\"\n";
            heroSpeaks++; // increase the count of hero speaking lines
        }
        else // If tails(false) have villain speak
        {
            std::cout << "\n" << Helper::PURPLE << "[Jobu]\n" 
                << "\"" << CharacterFunctions::GetJobuDialogue() << "\"\n";
            villainSpeaks++; // increase the count of villain speaking lines
        }
        // Make a variable that holds a random value to heal with a range from[1, 5], 1 to 5 inclusively
        int healingAmount = (rand() % 5) + 1;
        // Use your CoinFlip method again to decide who gets healed
        if (Helper::CoinFlip()) // If heads(true) heal the hero Character
        {
            // Heal Hero
            hero = CharacterFunctions::Heal(hero, healingAmount);
            heroHeals++; //increase the count of hero heals
            // Print out the Character’s name who received healing and by how much
            std::cout << Helper::GREEN << "\n + + + " << hero.name << " heals for "
                << healingAmount << " health! + + + \n" << Helper::RESET;
            std::cout << "-----------------------------------------------\n"; // horizontal divide for formatting
        }
        else // If tails(false) health the villain Character
        {
            // Heal Villain
            villain = CharacterFunctions::Heal(villain, healingAmount);
            villainHeals++; // increase the count of villain heals
            // Print out the Character’s name who received healing and by how much
            std::cout << Helper::GREEN << "\n + + + " << villain.name << " heals for "
            << healingAmount << " health! + + + \n" << Helper::RESET;
            std::cout << "-----------------------------------------------\n"; // horizontal divide for formatting
        }
    
        // Continue the loop until one of the Characters has no health
    }
    // Final Character Stats
    std::cout << "\n\t   ===== END OF BATTLE =====\n\n";
    // After the loop is over, print the stats of both Character objects   
    CharacterFunctions::PrintStats(hero);
    std::cout << " \n";
    CharacterFunctions::PrintStats(villain);
    // Print which Character was the winner is in a single line using a ternary operator
    // Announce Winner
    std::cout << "\n\n" << Helper::GOLD
        << "===============================================\n"
        << "             FINAL BATTLE RESULTS!\n"
        << "===============================================\n\t   "
        << (hero.health > 0 ? hero.name : villain.name)
        << " IS THE WINNER!\n"
        << "===============================================\n"
        << "\n\nBattle statistics by character:" 
        << "\n\nEvelyn attacks: " << heroAttacks << "\tEvelyn heals : " << heroHeals
        << "\nEvelyn speaks: " << heroSpeaks << "\tEvelyn item drops : " << heroDrops
        << "\n\nJobu attacks: " << villainAttacks << "\t\tJobu heals: " << villainHeals
        << "\nJobu speaks: " << villainSpeaks << "\t\tJobu item drops : " << villainDrops
        << "\n\nMultiverse Events triggered:" 
        << "\n\tHot Dog Finger debuffs: " << hotdogFingers 
        << "\n\tRock Universe visits: " << rockUniverse 
        << "\n\tTurns spent as rocks: " << weAreRocks
        << "\n\tEverything Bagel spawns: " << everythingBagel 
        << "\n\tGoogly Eye special heals: " << googlyEyes
        << "\n\tIRS audits endured: " << auditIRS
        << "\n\tInvisible boxes escaped: " << mimeBox
        << "\n\tRunways stomped: " << makeItWork
        << "\n===============================================\n"
        << Helper::RESET;
    // output a unique end message to the console using a ternary operator based on the winner of the battle
    std::cout << (hero.health > 0 ? 
        "\nThe multiverse is SAVED by Evelyn Prime!!!!!! \nFree wash and fold for all!\n\n\n\n\n" : "\nWe are all sucked into the EVERYTHING BAGEL! \nThe multiverse is consumed!\n\n\n\n\n");
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

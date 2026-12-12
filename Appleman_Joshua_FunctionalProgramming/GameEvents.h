#pragma once
#include "Character.h"
#include "CharacterFunctions.h"
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
// creating a namespace for game events
namespace GameEvents
{
    // creating Everything Bagel event to reduce health of both characters by 5
    inline void EverythingBagelEvent(Character& hero, Character& villain)
    {
        std::cout << "\n*** EVERYTHING BAGEL *** [DEBUFF ALL]\n"
            << "THE EVERYTHING BAGEL HAS SPAWNED!\n"
            << "The universe trembles...\n"
            << Helper::RESET;

        hero.health -= 5; // reducing health of the hero by 5
        villain.health -= 5; // reducing health of the villain by 5
        std::cout << Helper::RED <<  hero.name << " and " << villain.name << " have lost 5 health!" 
            << Helper::RESET << "\nIt was sucked into the Everything Bagel!\n";
    }

    // creating Googly Eye event to give one character an increase of 10 health and add it as a special item to inventory
    inline void GooglyEyeEvent(Character& hero, Character& villain)
    {
        if (rand() % 2 == 0)
        {
            // buff health of hero by 10
            hero.health += 10;
            std::cout << "\n*** MYSTIC GOOGLY EYE *** [BUFF]\n" 
                << "A googly eye appears from another dimension!\n" 
                << "The googly eye lands on Evelyn's forehead!\n" 
                << "She temporarily attains universal enlightenment!\n"
                << Helper::GREEN << hero.name << " recovers 10 health!\n"
                << Helper::RESET << "Googly Eye added to her inventory.\n";
            hero = CharacterFunctions::AddItem(hero, "Googly Eye");
            CharacterFunctions::PrintDetailedStats(hero);
        }
        else
        {
            // buff health of villain by 10
            villain.health += 10;
            std::cout << "\n*** MYSTIC GOOGLY EYE *** [BUFF]\n"
                << "A googly eye appears from another dimension!\n"
                << "The googly eye lands on Jobu's forehead!\n"
                << "She temporarily attains universal enlightenment!\n"
                << Helper::GREEN << villain.name << " recovers 10 health!\n"
                << Helper::RESET << "Googly Eye added to her inventory.\n";
            villain = CharacterFunctions::AddItem(villain, "Googly Eye");
            CharacterFunctions::PrintDetailedStats(villain);
        }
    }

    // creating Hot Dog Finger event to reduce attack power (or increase if players evolve through repetition) of both characters and add special items to inventory
    inline void HotDogFingerEvent(Character& hero, Character& villain, int hotdogFingers)
    {
        if (hotdogFingers < 2) // checks that the counter for the times this debuff has already been applied is not more than once previously, 
            // keeping the debuff from lowering the attack power of both players to 0 or even a negative value allowing them to heal each other rather than inflict damage
        {
            hero.attackPower -= 5; // reduces the attack power of the hero by 5
            villain.attackPower -= 5; // reduces the attack power of the villain by 5
            std::cout << Helper::ORANGE
                << "\n*** HOT DOG FINGERS *** [DEBUFF]\n"
                << "Both fighters struggle with their new hot dog fingers!\n"
                << "Both characters lose 5 attack power!\n"
                << Helper::RESET << "Ketchup and mustard packets added to their inventory.\n";
            hero = CharacterFunctions::AddItem(hero, "Ketchup and mustard packets"); // adds this special item to the hero inventory
            villain = CharacterFunctions::AddItem(villain, "Ketchup and mustard packets"); // adds this special item to the villain inventory
        }
        else
        {
            hero.attackPower += 10; // increases the attack power of the hero by 10
            villain.attackPower += 10; // increases the attack power of the villain by 10
            std::cout << Helper::ORANGE
                << "\n*** HOT DOG FINGERS *** [EVOLUTION]\n"
                << "Both fighters have adapted to hot dog fingers!\n"
                << "Both gain 10 attack power!\n"
                << Helper::RESET << "Coney sauce and sauerkraut added to their inventory.\n";
            hero = CharacterFunctions::AddItem(hero, "Coney sauce"); // adds this special item to the hero inventory
            hero = CharacterFunctions::AddItem(hero, "Sauerkraut"); // adds this special item to the hero inventory
            villain = CharacterFunctions::AddItem(villain, "Coney sauce"); // adds this special item to the villain inventory
            villain = CharacterFunctions::AddItem(villain, "Sauerkraut"); // adds this special item to the villain inventory
        }
    }

    inline void RockUniverseEvent()
    {
        // output to console explaining that the characters have become rocks in the Rock Universe, both skipping the next three turns
        std::cout << Helper::ORANGE
            << "\n*** ROCK UNIVERSE *** [TIME OUT ALL]\n"
            << "Evelyn and Jobu have become rocks.\n"
            << "There is nothing to do...\n"
            << "They contemplate the meaning of existence.\n";
            std::cout << Helper::PURPLE
            << "\n[Rock Evenlyn] \"...I have contemplated eternity.\n"
            << "\n[Rock Jobu] \"...\"\n"
            << "\n[Rock Evenlyn] \"I still hate doing taxes.\"\n"
            << "\n[Rock Jobu] \"...\" [rock sigh]\n" << Helper::RESET;
        std::cout << "\nNeither character is able to attack or heal\n" 
            << "while in the Rock Universe. Random multiverse events\n"
            << "will not trigger while they are in the Rock Universe.\n"
            << "They're just two rocks watching the sunset on a cliff\n"
            << "in relative silence and peace.\n\n";
    }

    // creating IRS audit event to reduce the health of the character with the most health by 10 and add special item to inventory
    inline void IRSAudit(Character& hero, Character& villain)
    {
        if (hero.health > villain.health)
        {
            // reduce health of hero by 10
            hero.health -= 10;

            std::cout << "\n*** SURPISE IRS AUDIT *** [DEBUFF]\n" 
                << "The IRS has arrived!\n"
                << "Nobody is emotionally prepared for it!\n"
                << "Especially not " << Helper::LIGHT_PINK << "Evelyn.\n" << Helper::ORANGE
                << "As the character with the most health,\n" 
                << "she is assessed a tax liability penalty\n"
                << "in the form of instant health reduction.\n"
                << Helper::RED << hero.name << " loses 10 health!\n" << Helper::RESET
                << "IRS penalty form was added to her inventory.\n";
            // add special tiem to inventory
            hero = CharacterFunctions::AddItem(hero, "IRS penalty form");
            // print detailed stats to show the updates
            CharacterFunctions::PrintDetailedStats(hero);
        }
        else
        {
            // reduce health of villain by 10
            villain.health -= 10;

            std::cout << "\n*** SURPISE IRS AUDIT *** [DEBUFF]\n" 
                << "The IRS has arrived!\n"
                << "Nobody is emotionally prepared for it!\n"
                << "Especially not " << Helper::PURPLE << "Jobu.\n" << Helper::ORANGE
                << "As the character with the most health,\n"
                << "she is assessed a tax liability penalty\n"
                << "in the form of instant health reduction.\n"
                << Helper::RED << villain.name << " loses 10 health!\n" << Helper::RESET 
                << "IRS penalty form was added to her inventory.\n";
            // add special item to inventory
            villain = CharacterFunctions::AddItem(villain, "IRS penalty form");
            // print detailed stats to show the updates
            CharacterFunctions::PrintDetailedStats(villain);
        }
    }
    
    // create humorous absurd event, no battle effects, special item added to inventory
    inline void TrappedInBox(Character& hero, Character& villain)
    {
        std::cout << "\n*** MIME UNIVERSE *** [ ]\n" 
            << "Both characters are trapped in an invisible box." 
            << "\nIt could also be two individual invisible boxes." 
            << "\nIt's hard to tell, really." 
            << "\nThere's really not much else to say about it." 
            << "\nThey pull themselves along an invisible rope" 
            << "\nto locate the hidden exit and escape.\n" << Helper::RESET;
        std::cout << "White face paint was added to their inventory.\n";
        // add special item to inventory
        hero = CharacterFunctions::AddItem(hero, "White face paint");
        // print detailed stats to show the updates
        CharacterFunctions::PrintDetailedStats(hero);
        // add special item to inventory
        villain = CharacterFunctions::AddItem(villain, "White face paint");
        // print detailed stats to show the updates
        CharacterFunctions::PrintDetailedStats(villain);
    }

    inline void FashionEmergencyEvent(Character& hero, Character& villain)
    {
        // create twelve absurd multiverse outfits for the character's to randomly appear in, model, then add to their inventories
        const std::string outfits[12] =
        {
            "Inflatable Dinosaur Costume",
            "Disco Ball Tuxedo",
            "Giant Banana Suit",
            "Victorian Clown Wedding Dress",
            "Full-Body Traffic Cone Outfit",
            "Sparkly IRS Accountant Uniform",
            "High-Fashion Trash Bag Gown",
            "Raw Meat Dress",
            "Paper Mache Pinata Jumper",
            "Vintage Straight Jacket Parka",
            "Wood Panel Poodle Skirt",
            "Chainmail Coveralls"
        };

        // create a vector of strings for the announcer's introduction for the selected outfit
        const std::string introductions[12] =
        {
            "MAKE WAY! THE JURASSIC RUNWAY HAS ARRIVED!",
            "WARNING! THIS CONTESTANT IS ABOUT TO DISCO-DOMINATE THE MULTIVERSE!",
            "PEEL YOUR EYES! THE FASHION WORLD HAS GONE BANANAS!",
            "A TRAGIC ROMANCE! A QUESTIONABLE CIRCUS! A FASHION REVOLUTION!",
            "CAUTION! EXTREME LEVELS OF STYLE AHEAD!",
            "THE TAXES ARE HIGH, THE GLAMOUR IS HIGHER!",
            "ONE PERSON'S TRASH IS ANOTHER PERSON'S COUTURE!",
            "FRESH FROM THE BUTCHER! THE RUNWAY HAS NEVER BEEN SO RAW!",
            "A WALKING PARTY FAVOR! PLEASE DO NOT HIT THE MODEL!",
            "CONFINEMENT MEETS HIGH FASHION!",
            "THE 1950s HAVE ENTERED THE MULTIVERSE!",
            "MEDIEVAL ARMOR HAS NEVER LOOKED SO INDUSTRIAL!"
        };

        // create a vector of strings for the hero's reaction to the selected outfit
        const std::string heroReactions[12] =
        {
            "[Evelyn] \"Why do I look like a rejected dinosaur mascot?\"",
            "[Evelyn] \"I can see my reflection in my own chest. This is horrifying.\"",
            "[Evelyn] \"I run a laundromat. I am not a fruit.\"",
            "[Evelyn] \"I didn't agree to get married, especially not to a clown!\"",
            "[Evelyn] \"I look like I'm directing traffic at a construction site!\"",
            "[Evelyn] \"I already have enough problems with the IRS!\"",
            "[Evelyn] \"I've spent my entire life working and this is what I get?\"",
            "[Evelyn] \"I think something is dripping on my shoes.\"",
            "[Evelyn] \"Please don't let anyone hit me.\"",
            "[Evelyn] \"I already feel trapped in this family.\"",
            "[Evelyn] \"I look like a 1950s housewife!\"",
            "[Evelyn] \"At least this one has some practical value.\""
        };

        // create a vector of strings for the villain's reaction to the selected outfit
        const std::string villainReactions[12] =
        {
            "[Jobu] \"Extinction has never looked so fabulous.\"",
            "[Jobu] \"I am the light at the end of the disco ball.\"",
            "[Jobu] \"I contain multitudes. And potassium.\"",
            "[Jobu] \"I am the bride, the groom, and the entire wedding.\"",
            "[Jobu] \"I am the warning sign you chose to ignore.\"",
            "[Jobu] \"Your financial suffering is my runway.\"",
            "[Jobu] \"I have transcended material possessions. I am the material.\"",
            "[Jobu] \"I am the delicacy and the dinner.\"",
            "[Jobu] \"I contain candy, chaos, and the void.\"",
            "[Jobu] \"Sanity is merely a fashion restriction.\"",
            "[Jobu] \"The past is dead. Long live the poodle.\"",
            "[Jobu] \"I have achieved medieval enlightenment.\""
        };

        // Randomly select an outfit for each character from the vector of strings
        int heroOutfit = rand() % 12;
        int villainOutfit = rand() % 12;
        
        // output event description
        std::cout << Helper::ORANGE
            << "\n*** FASHION EMERGENCY UNIVERSE! ***\n"
            << "Reality has been temporarily replaced by a\n" 
            << "fashion show! Both fighters are now wearing\n" 
            << "absolutely ridiculous outfits.\n"
            << "Gurrrrrrrrrrrl. YOU. BETTER. WORK.\n";

        // output intro to fashion show to console
        std::cout << Helper::ORANGE
            << "\nWELCOME TO THE MULTIVERSE FASHION SHOW!\n"
            << "Tonight's contestants are\n" 
            << "Evelyn Wang and Jobu Tupaki!\n"
            << Helper::RESET;

        // Evelyn walks the runway
        std::cout << "\nEvelyn steps onto the runway...\n" << Helper::HOT_PINK
            << "[Fashion Announcer]\n" 
            << "\"" << introductions[heroOutfit] << "\"\n"
            << "[Fashion Announcer]\n" 
            << "\"Presenting Evelyn in the "
            << outfits[heroOutfit] << "!\"\n" << Helper::LIGHT_PINK
            << heroReactions[heroOutfit] << "\n"
            << Helper::RESET;

        // Jobu walks the runway
        std::cout << "\nJobu dramatically enters the runway...\n" << Helper::HOT_PINK
            << "[Fashion Announcer]\n"
            << "\""
            << introductions[villainOutfit] << "\"\n"
            << "[Fashion Announcer]\n"
            << "\"Presenting Jobu in the "
            << outfits[villainOutfit] << "!\"\n" << Helper::PURPLE
            << villainReactions[villainOutfit] << "\n"
            << Helper::RESET;

        std::cout << Helper::LIGHT_PINK
            << "\n[Evelyn] \"Why am I wearing this?!\"\n" << Helper::PURPLE
            << "[Jobu] \"It suits you. Nice shape and color.\n" << Helper::LIGHT_PINK
            << "[Evelyn] \"We look ridiculous!\"\n" << Helper::PURPLE
            << "[Jobu] \"It's called haute couture.\"\n" << Helper::LIGHT_PINK
            << "[Evelyn] \"We look like crazy people!\"\n" << Helper::PURPLE
            << "[Jobu] \"And yet, we are still serving.\"\n"
            << Helper::RESET << "\nBoth outfits have been added to their inventories!\n";

        // Add the outfits to their inventories and print the detailed stats for both
        hero = CharacterFunctions::AddItem(hero, outfits[heroOutfit]);
        CharacterFunctions::PrintDetailedStats(hero);
        villain = CharacterFunctions::AddItem(villain, outfits[villainOutfit]);
        CharacterFunctions::PrintDetailedStats(villain);

        std::cout << Helper::ORANGE
            << "\nTHE FASHION EMERGENCY IS OVER!\n"
            << Helper::RESET;                                    
    }

    inline int GetRandomEvent()
    {
        return rand() % 7;
    }
        
   
}
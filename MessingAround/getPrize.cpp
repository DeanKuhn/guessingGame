#include "getPrize.h"
#include "intro.h"
#include "viewInventory.h"

#include <iostream>
#include <random>

// number generator for prize range
int static generatePrizeRange(int numDouble)
{
	static std::random_device rd{};
	static std::seed_seq ss{ rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd() };
	static std::mt19937 mt{ ss };

	static std::uniform_int_distribution randNum{ 0, (numDouble * 2) };
	return randNum(mt);
}

// exciting prize function!
void getPrize()
{
	if (stats::money <= 0)
	{
		std::cout << "Sorry, man, but you need money to play the prize game.";
		pressToContinueGameVersion();
		std::cout << "\n\n";
		return;
	}

	std::cout << "Welcome to the arcade!\n";

	std::cout << "How much would you like to bet on a prize?\n";
	int bettingAmount{};

	while (true)
	{
		std::cin >> bettingAmount;

		if (!std::cin.fail() && (bettingAmount <= stats::money)) break;
		else std::cout << "\nPlease make sure you are entering an integer, and that you can affort your purchase.\n";
		clearbuffer();
	}
	
	std::cout << "Perfect!  You entered " << bettingAmount << ".\n";

	stats::money -= bettingAmount;

	int prizeAmount{ generatePrizeRange(bettingAmount) };

	std::cout << "Press enter to generate your prize, between zero and " << (bettingAmount * 2) << "!\n";

	pressToContinueGameVersion();

	std::cout << "Your number is... ";

	pressToContinue();

	std::cout << prizeAmount << "!\n";

	pressToContinue();

	stats::money += prizeAmount;

	if (prizeAmount > bettingAmount) std::cout << "Nice!  Seems luck is on your side.\n";
	if (prizeAmount == bettingAmount) std::cout << "Well, that wasn't very exciting.\n";
	if (prizeAmount < bettingAmount) std::cout << "Tough luck.  Maybe gambling isn't your thing.\n";

	stats::prizesEarned += 1;
	int finalOutcome{ prizeAmount - bettingAmount };
	stats::totalPrizeMoney += (prizeAmount - bettingAmount);
	if (finalOutcome > 0) stats::totalMoneyEarned += finalOutcome;
	if (finalOutcome < 0) stats::totalMoneyLost += finalOutcome;

	pressToContinue();

	std::cout << '\n';
}
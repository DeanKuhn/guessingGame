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
		std::cout << "Sorry, man, but you need money to play the prize game.\n";
		pressToContinueGameVersion();
		return;
	}

	std::cout << "Welcome to the arcade!  For the rules, press 'y' and hit enter.  Otherwise, hit any key and press enter to continue.\n";
	char prizeRules{};
	std::cin >> prizeRules;

	if (prizeRules == 'y')
	{
		std::cout << '\n';
		std::cout << "The rules are simple: (press enter to continue)";
		pressToContinueGameVersion();
		std::cout << "You input the amount of money you'd like to spend on a prize.";
		pressToContinue();
		std::cout << "(you must own the money in your wallet)";
		pressToContinue();
		std::cout << "I will then double your initial bet and then generate a random number between zero and double your initial bet.";
		pressToContinue();
		std::cout << "For example, let's say you bet 20 dollars on a prize.  Twenty times two is 40.  So I will generate a random number between zero and 40 that will end up being your prize winnings.";
		pressToContinue();
		std::cout << "Statistically, you are just as likely to win as you are to lose.  You could get $40 back and double your earnings, or you could lose it all.";
		pressToContinue();
		std::cout << "Isn't that fun?  Who doesn't love a little bit of chance?";
		pressToContinue();
		std::cout << "Anyways, it's your time to shine.";

		clearbuffer();
		std::cout << "\n\n";
	}
	else
	{
		clearbuffer();
		std::cout << '\n';
	}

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
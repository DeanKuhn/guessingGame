#include "playGuessingGame.h"
#include "intro.h"
#include "viewInventory.h"

#include <iostream>
#include <random>
#include <limits>

// for double or nothing
void doGameAgain()
{
	playGuessingGame();
}

// random number generator
int randomNumberGenerator(int bound)
{
	static std::random_device rd{};
	static std::seed_seq ss{ rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd() };
	static std::mt19937 mt{ ss };

	static std::uniform_int_distribution randNum{ 1, bound };
	return randNum(mt);
}

// main guessing game
void playGuessingGame()
{
	clearbuffer();
	std::cout << "Welcome!\n";
	std::cout << "Pick your upper bound (type in a), b), c), or d) and press enter):\n";
	std::cout << "a), bound = 100, 6 guesses (1x money)\n";
	std::cout << "b), bound = 30, 4 guesses (2x money)\n";
	std::cout << "c), bound = 10, 2 guesses (3x money)\n";
	std::cout << "d), bound = 2,147,483,647, 31 guesses (10x money)\n";

	int upperBound{};
	int numGuesses{};

	char upperBoundOption{};

	while (true)
	{
		std::cin >> upperBoundOption;
		if (upperBoundOption == 'a')
		{
			upperBound = 100;
			numGuesses = 6;
			stats::moneyWonMultiplier *= 1;
			break;
		}

		if (upperBoundOption == 'b')
		{
			upperBound = 30;
			numGuesses = 4;
			stats::moneyWonMultiplier *= 2;
			break;
		}

		if (upperBoundOption == 'c')
		{
			upperBound = 10;
			numGuesses = 2;
			stats::moneyWonMultiplier *= 3;
			break;
		}

		if (upperBoundOption == 'd')
		{
			upperBound = 2147483647;
			numGuesses = 31;
			stats::moneyWonMultiplier *= 10;
			break;
		}

		else
		{
			std::cout << "Please choose one of the options above.\n\n";
			clearbuffer();
			continue;
		}

		std::cout << '\n';
		clearbuffer();
	}

	std::cout << '\n';
	std::cout << "Alright, you chose " << upperBound << "!\n";
	std::cout << "You will get " << numGuesses << " chances to guess the number I'm thinking of.  Press enter to generate a random number.\n";

	pressToContinue();
	clearbuffer();

	int randNum{ randomNumberGenerator(upperBound) };

	std::cout << "Random number generated!\n";

	int guess{};
	bool guessedIt{ false };

	for (int i{ 1 }; i <= numGuesses; ++i)
	{
		std::cout << "Guess #" << i << ": ";
		std::cin >> guess;

		if (guess == randNum)
		{
			std::cout << "You've guessed it!\n";
			clearbuffer();
			guessedIt = true;
		}

		if (guess > randNum)
		{
			std::cout << "Too high!\n";
			clearbuffer();
		}

		if (guess < randNum)
		{
			std::cout << "Too low!\n";
			clearbuffer();
		}

		if (guessedIt == true) break;
	}

	if (guessedIt == false)
	{
		std::cout << "You've lost.  Unfortunate.  The number was " << randNum << ".\n";
		std::cout << "Total money lost from wallet: " << stats::moneyLost << "\n\n";

		stats::money = stats::money - stats::moneyLost;
		stats::totalMoneyLost += stats::moneyLost;
		stats::prizeMoneyMultiplier = 1;
		stats::moneyWonMultiplier = 1;
		stats::gamesLost += 1;
		clearbuffer();
	}

	if (guessedIt == true)
	{
		std::cout << "Nice!  You guessed my number!\n";
		stats::gamesWon += 1;

		// asking for double or nothing
		std::cout << "Would you like to go double or nothing? (press 'y' and hit enter for yes, otherwise hit any other key and press enter for no)\n";

		char doubleOrNothing{};
		bool continueWithoutMoney{ false };

		std::cin >> doubleOrNothing;

		if (doubleOrNothing == 'y')
		{
			stats::prizeMoneyMultiplier *= 3;
			continueWithoutMoney = true;
			std::cout << '\n';
			std::cout << "Alright, let's go again! (press enter to continue!)\n\n";
			clearbuffer();

			// sends player to play the same function again
			doGameAgain();
		}

		else
		{
			int totalMoneyWon{ stats::moneyWon * stats::moneyWonMultiplier * stats::prizeMoneyMultiplier };
			std::cout << '\n';
			std::cout << "Alright!  You've won " << totalMoneyWon << " dollars!\n";
			std::cout << '\n';

			stats::money += totalMoneyWon;

			stats::totalMoneyEarned += totalMoneyWon;

			stats::moneyWonMultiplier = 1;
			stats::prizeMoneyMultiplier = 1;
			clearbuffer();
		}
	}
}

void ruleRecap()
{
	clearbuffer();

	std::cout << "Which rules would you like to go over?\n\n";
	std::cout << "Press (a) for guessing game reminders.\n";
	std::cout << "Press (b) for prize winning rules.\n";
	std::cout << "Press (c) for an overview on the objective and reminders on levels and raises.\n";
	std::cout << "Press (f) to exit.\n";

	char input{};
	std::cin >> input;
	std::cout << '\n';
	
	while (input != 'a' && input != 'b' && input != 'f' && input != 'c')
	{
		std::cout << "Please enter one of the options above.\n";
		std::cin >> input;
		std::cout << '\n';
	}

	if (input == 'a')
	{
		clearbuffer();
		viewGameRules();
	}

	if (input == 'b')
	{
		viewPrizeRules();
	}

	if (input == 'c')
	{
		clearbuffer();
		viewObjectiveRules();
	}

	if (input == 'f')
	{
		clearbuffer();
		return;
	}

	clearbuffer();
	return;
}

static void viewGameRules()
{
	std::cout << "Here are some guessing game reminders, as requested:\n";
	pressToContinue();
	std::cout << "You need to win games to gain money.  Raises only come after you've won a certain amount of games.";
	pressToContinue();
	std::cout << "The games are purposefully rigged.  There is no 'secret technique' to winning.  That is the point.";
	pressToContinue();
	std::cout << "Other than that, the rest should be pretty self-explanatory.";
	pressToContinue();
	std::cout << "Just remember, if you feel like you're playing the game wrong, you're doing it right.";
	pressToContinue();
	std::cout << "\n\n";
}

static void viewPrizeRules()
{
	std::cout << '\n';
	std::cout << "The rules are simple: (press enter to continue)\n";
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

	pressToContinue();
	std::cout << "\n\n";
}

static void viewObjectiveRules()
{
	std::cout << "Time to remind you why you're even playing this game:\n";
	pressToContinue();
	std::cout << "You want to become a millionare, remember?";
	pressToContinue();
	std::cout << "You may reply, 'Yes, but I am in huge debt.  I keep losing more than I am winning.'";
	pressToContinue();
	std::cout << "That is okay.  That is actually less concerning than if it were the other way around.\n";
	pressToContinue();
	std::cout << "Check out your inventory stats.  You will see the line, 'Next raise at _ games won.";
	pressToContinue();
	std::cout << "Below, you will see your total games won.  Once you reach this number, you will start earning much, much more than you will be losing per game.";
	pressToContinue();
	std::cout << "So, keep that number in mind.\n";
	pressToContinue();

	std::cout << "Now, you may have just increased levels, and wonder, 'Why did increasing my level make my lose more money?'";
	pressToContinue();
	std::cout << "Sorry, but that is how it works.  Just like taxes.  The more you make, the more you lose.  Levels are meant to make the game last longer.";
	pressToContinue();
	std::cout << "Usually, each raise will be followed by a level-up, to counteract your increased earnings with increased losses.";
	pressToContinue();
	std::cout << "Of course, this ends once you hit a million.  You can expect to hit a million only after about 100 wins :o\n";
	pressToContinue();

	std::cout << "So buckle up and get ready for a fun ride :)";
	pressToContinue();

	std::cout << "\n\n";
}
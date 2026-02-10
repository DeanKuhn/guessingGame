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
	std::cout << "d), bound = 2,147,483,647 (10x money)\n";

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
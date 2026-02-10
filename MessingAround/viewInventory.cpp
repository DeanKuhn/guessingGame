#include "viewInventory.h"
#include "playGuessingGame.h"
#include "intro.h"

#include <iostream>


// namespace for all the stats stuff
namespace stats
{
	int money{ 10 };
	int level{};
	int gamesWon{};
	int gamesLost{};
	double winLossPercentage{ (static_cast<double>(gamesWon) / static_cast<double>(gamesLost)) * 100 };

	int prizesEarned{};

	int moneyLost{ 10 };
	int moneyWon{ 5 };
	int moneyWonMultiplier{ 1 };

	int prizeMoneyMultiplier{ 1 };
	int totalPrizeMoney{ 0 };

	int nextLevelAt{};
	int nextRaiseAt{};

	int totalMoneyLost{};
	int totalMoneyEarned{};
}


void viewInventory()
{
	using namespace stats;

	std::cout << "Inventory:\n\n";
	std::cout << "Wallet: $" << money << '\n';
	std::cout << "Level: " << level << '\n';
	std::cout << "Money won after guessing correct number: $" << moneyWon << '\n';
	std::cout << "Money lost after not guessing correct number: $" << moneyLost << '\n';
	std::cout << "Next level at $" << nextLevelAt << '\n';
	std::cout << "Next raise at " << nextRaiseAt << " games won\n";
	std::cout << "Games won: " << gamesWon << '\n';
	std::cout << "Press 't' and hit enter to see more game stats!\n";
	std::cout << "Otherwise, press any key and hit enter to go back home.\n";

	char gameStats{};
	std::cin >> gameStats;

	if (gameStats == 't')
	{
		std::cout << '\n';
		std::cout << "Games lost: " << gamesLost << '\n';
		std::cout << "Win/Loss percentage: " << winLossPercentage << '\n';
		std::cout << "Prizes played: " << prizesEarned << '\n';

		std::cout << "Press enter to return home.\n\n";
		pressToContinueGameVersion();
	}
	else std::cout << '\n';
}


// increments moneyWon after a certain amount of games won
// I was told early returns are a sin, however I am too lazy to add some random bool
// and a bunch of unnecessary nests

// please look away
void checkGamesWon()
{
	using namespace stats;

	bool skip{ false };


	if (gamesWon > 99)
	{
		moneyWon = 100000;
		nextRaiseAt = 100000;
		std::cout << "Congratulations!  You've made it to " << gamesWon << " games won!  Your money earned per win has been upped to " << moneyWon << "!\n\n";
		return;
	}

	if (gamesWon > 74)
	{
		moneyWon = 10000;
		nextRaiseAt = 10000;
		std::cout << "Congratulations!  You've made it to " << gamesWon << " games won!  Your money earned per win has been upped to " << moneyWon << "!\n\n";
		return;
	}

	if (gamesWon > 49)
	{
		moneyWon = 2000;
		nextRaiseAt = 2000;
		std::cout << "Congratulations!  You've made it to " << gamesWon << " games won!  Your money earned per win has been upped to " << moneyWon << "!\n\n";
		return;
	}

	if (gamesWon > 29)
	{
		moneyWon = 500;
		nextRaiseAt = 500;
		std::cout << "Congratulations!  You've made it to " << gamesWon << " games won!  Your money earned per win has been upped to " << moneyWon << "!\n\n";
		return;
	}

	if (gamesWon > 19)
	{
		moneyWon = 200;
		nextRaiseAt = 200;
		std::cout << "Congratulations!  You've made it to " << gamesWon << " games won!  Your money earned per win has been upped to " << moneyWon << "!\n\n";
		return;
	}

	if (gamesWon > 9)
	{
		moneyWon = 50;
		nextRaiseAt = 50;
		std::cout << "Congratulations!  You've made it to " << gamesWon << " games won!  Your money earned per win has been upped to " << moneyWon << "!\n\n";
		return;
	}

	if (gamesWon > 4)
	{
		moneyWon = 10;
		nextRaiseAt = 10;
		std::cout << "Congratulations!  You've made it to " << gamesWon << " games won!  Your money earned per win has been upped to " << moneyWon << "!\n\n";
		return;
	}

	else
	{
		nextRaiseAt = 5;
		return;
	}
}


// increments levels based on money in wallet
// if you gain a level, moneyLost per game increases
void checkLevel()
{
	using namespace stats;

	static bool level1{ false };
	static bool level2{ false };
	static bool level3{ false };
	static bool level4{ false };
	static bool level5{ false };
	static bool level6{ false };
	static bool level7{ false };
	
	if (money >= 100000)
	{
		if (level7) return;
		level = 7;
		moneyLost = 50000;
		nextLevelAt = 1000000;
		std::cout << '\n' << "Oh no!  You've made it to level " << level << ".  Prepare to lose $" << moneyLost << " after every loss.\n\n";
		level7 = true;
		return;
	}

	if (money >= 20000)
	{
		if (level6) return;
		level = 6;
		moneyLost = 10000;
		nextLevelAt = 100000;
		std::cout << '\n' << "Oh no!  You've made it to level " << level << ".  Prepare to lose $" << moneyLost << " after every loss.\n\n";
		level6 = true;
		return;
	}

	if (money >= 5000)
	{
		if (level5) return;
		level = 5;
		moneyLost = 2000;
		nextLevelAt = 20000;
		std::cout << '\n' << "Oh no!  You've made it to level " << level << ".  Prepare to lose $" << moneyLost << " after every loss.\n\n";
		level5 = true;
		return;
	}

	if (money >= 2000)
	{
		if (level4) return;
		level = 4;
		moneyLost = 1000;
		nextLevelAt = 5000;
		std::cout << '\n' << "Oh no!  You've made it to level " << level << ".  Prepare to lose $" << moneyLost << " after every loss.\n\n";
		level4 = true;
		return;
	}

	if (money >= 1000)
	{
		if (level3) return;
		level = 3;
		moneyLost = 500;
		nextLevelAt = 2000;
		std::cout << '\n' << "Oh no!  You've made it to level " << level << ".  Prepare to lose $" << moneyLost << " after every loss.\n\n";
		level3 = true;
		return;
	}

	if (money >= 100)
	{
		if (level2) return;
		level = 2;
		moneyLost = 50;
		nextLevelAt = 1000;
		std::cout << '\n' << "Oh no!  You've made it to level " << level << ".  Prepare to lose $" << moneyLost << " after every loss.\n\n";
		level2 = true;
		return;
	}

	else
	{
		if (level1) return;
		level = 1;
		nextLevelAt = 100;
		level1 = true;
		return;
	}
}



void updateCheck()
{
	checkGamesWon();
	checkLevel();
}
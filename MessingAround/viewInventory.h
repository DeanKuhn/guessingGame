#ifndef VIEW_INVENTORY_H
#define VIEW_INVENTORY_H

void viewInventory();

void updateCheck();

void checkLevel();

void checkGamesWon();

// namespace for all the stats stuff
namespace stats
{
	extern int money;
	extern int level;
	extern int gamesWon;
	extern int gamesLost;
	extern double winLossPercentage;

	extern int prizesEarned;
	extern int totalPrizeMoney;

	extern int moneyLost;
	extern int moneyWon;
	extern int moneyWonMultiplier;

	extern int prizeMoneyMultiplier;

	extern int nextLevelAt;
	extern int nextRaiseAt;

	extern int totalMoneyLost;
	extern int totalMoneyEarned;
}

#endif
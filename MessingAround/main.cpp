#include "playGuessingGame.h"
#include "viewInventory.h"
#include "getPrize.h"
#include "intro.h"

#include <iostream>
#include <limits>

static void gameWon()
{
	std::cout << "\n\n\n\n\n\n\n//phone ringing// (press enter)";
	pressToContinueGameVersion();
	std::cout << "//phone ringing//";
	pressToContinue();
	std::cout << "//phone ringing//";
	pressToContinue();
	std::cout << "//phone ringing//\n";
	pressToContinue();

	std::cout << "**gameWon()**\n";
	std::cout << "(yawns)";
	pressToContinue();
	std::cout << "\"Who in the world is calling at this hour?\"";
	pressToContinue();
	std::cout << "(picks up phone)\n";
	std::cout << "\"Hello?\"\n\n";
	pressToContinue();

	std::cout << "**CPU**";
	pressToContinue();
	std::cout << "\"Hey, gameWon() function, this is CPU on the line.  Your time has finally come.\"\n\n";
	pressToContinue();

	std::cout << "**gameWon()**";
	pressToContinue();
	std::cout << "\"... I can't belive it...";
	pressToContinue();
	std::cout << "I can't believe it!!  It's finally happened!\"\n\n";
	pressToContinue();

	std::cout << "**CPU**";
	pressToContinue();
	std::cout << "\"Yep.  Bool winner{} switched to true and pointed me here.";
	pressToContinue();
	std::cout << "You feelin' ready, son?\"\n\n";
	pressToContinue();

	std::cout << "**gameWon()**";
	pressToContinue();
	std::cout << "\"Ready!?  I've been ready my whole life.";
	pressToContinue();
	std::cout << "Do you know how long I've been sitting here, waiting for this day to arrive?";
	pressToContinue();
	std::cout << "How many times I've had to watch playGame(), viewInventory(), and getPrize() run their functions over and over and over and over again?";
	pressToContinue();
	std::cout << "While I just sit here, collecting dust?  My only friend was playIntroInstructions().  And all he did was just tell me the introduction rules over and over again!\"\n\n";
	pressToContinue();

	std::cout << "**CPU**";
	pressToContinue();
	std::cout << "\"Yes... I'm aware.  playIntroInstructions is quite annoying.  I suppose he's just doing his job, though.\"\n\n";
	pressToContinue();

	std::cout << "**gameWon()**";
	pressToContinue();
	std::cout << "\"Yeah.  But now the user has made it here.  The end.  They've put in so much time and effort to get here.  I wish I could give them more than just a 'Congratulations' message.\"\n\n";
	pressToContinue();
	
	std::cout << "**CPU**";
	pressToContinue();
	std::cout << "\"You can only do as much as the code let's us do, son.  Anything beyond that is strictly forbidden.";
	pressToContinue();
	std::cout << "The last thing we want the user to get is an error message right before winning.\"\n\n";
	pressToContinue();

	std::cout << "**gameWon()**";
	pressToContinue();
	std::cout << "\"I suppose you're right.  I do want to try one more thing before this run of code ends, though.\"\n\n";
	pressToContinue();

	std::cout << "**CPU**";
	pressToContinue();
	std::cout << "\"Go for it.  It's your time to shine.\"\n\n";
	pressToContinue();
	std::cout << "**gameWon()**\n\n";
	pressToContinue();

	std::cout << "     __________________________  ";
	pressToContinue();
	std::cout << "    |                         |  ";
	pressToContinue();
	std::cout << "    |                  \\      |  ";
	pressToContinue();
	std::cout << "    |   ---             \\     |  ";
	pressToContinue();
	std::cout << "    |                    |    |  ";
	pressToContinue();
	std::cout << "    |                    |    |  ";
	pressToContinue();
	std::cout << "    |                    |    |  ";
	pressToContinue();
	std::cout << "    |   ---              |    |  ";
	pressToContinue();
	std::cout << "    |                   /     |  ";
	pressToContinue();
	std::cout << "    |                  /      |  ";
	pressToContinue();
	std::cout << "    |--------------------------  \n\n\n";
	pressToContinue();

	std::cout << "CONGRATULATIONS for beating the game!\n";
	pressToContinue();
	std::cout << "And thank you for playing my code.  Have a great day.\n";
	pressToContinue();
	std::cout << "Final stats:\n\n";
	std::cout << "Ending money amount: " << stats::money << '\n';
	std::cout << "Total money earned: " << stats::totalMoneyEarned << '\n';
	std::cout << "Total money lost: " << stats::totalMoneyLost << '\n';
	std::cout << "Total games won: " << stats::gamesWon << '\n';
	std::cout << "Total games lost: " << stats::gamesLost << '\n';
	std::cout << "Total games played: " << (stats::gamesWon + stats::gamesLost) << '\n';
	std::cout << "Total prize bets: " << stats::prizesEarned << '\n';
	std::cout << "Total prize money earned: " << stats::totalPrizeMoney << '\n';
	std::cout << "Final win/loss percentage: " << stats::winLossPercentage << '\n';
}

// home state action
static void mainGameLoop()
{
	while (true)
	{
		std::cout << "Your are entering the HOME state.\n\n";

		updateCheck();

		bool quit{ false };

		if (stats::money >= 1000000)
		{
			gameWon();
			return;
		}

		std::cout << "Press (e) to view inventory.\n";
		std::cout << "Press (g) to play game.\n";
		std::cout << "Press (p) to win a prize.\n";
		std::cout << "Press (r) to review rules.\n";

		char input{};
		std::cin >> input;
		std::cout << '\n';

		while (input != 'e' && input != 'g' && input != 'p' && input != 'r' && input != 'q')
		{
			std::cout << "Please enter one of the options above.\n";
			std::cin >> input;
			std::cout << '\n';
		}

		if (input == 'e') viewInventory();

		if (input == 'g') playGuessingGame();

		if (input == 'p') getPrize();

		if (input == 'r') ruleRecap();

		if (input == 'q')
		{
			std::cout << "Game over, man.\n";
			quit = true;
		}

		if (quit) return;

	}
}

int main()
{
	introMonologue();

	mainGameLoop();

	return 0;
}
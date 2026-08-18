#include "intro.h"

#include <limits>
#include <iostream>

void clearbuffer()
{
	std::cin.clear();
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// press enter to continue (redundant function, I know)
void pressToContinue()
{
	std::cin.clear();
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// for some odd reason I have to use this in the playGuessingGame file
void pressToContinueGameVersion()
{
	std::cin.clear();
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::cin.get();
}

// long monologue at the beginning, going over rules and such
void introMonologue()
{
	// skipping option
	std::cout << "To skip rules, press (s) and hit enter, otherwise, press anything and hit enter)\n";

	char skipRules{};
	std::cin >> skipRules;
	if (skipRules == 's')
	{
		std::cout << '\n';
		clearbuffer();
		return;
	}

	clearbuffer();
	std::cout << '\n';
	std::cout << "Welcome to the #1 guessing game, with:\n";
	std::cout << "1) Monetary raises!\n";
	std::cout << "2) Prize betting!\n";
	std::cout << "3) Stat tracking!\n";
	std::cout << "4) And more!\n\n";
	std::cout << "Let's begin! (press enter to move on (if you ever feel stuck, press enter) )\n\n\n";

	pressToContinue();

	// rules about the one-less guess mechanism
	std::cout << "First up, an explanation on the rules:\n";
	pressToContinue();
	std::cout << "The objective is to become a millionare.  You start with $10 dollars.\n\n";
	std::cout << "You will be playing a number guessing game.  However, the game will purposefully be rigged so that you will always have one or morew guesses less than the minimum amount needed to always guess the correct number.\n";
	pressToContinue();
	std::cout << "As an example, say that I give you a range of 100 numbers.  One through 100.  In seven guesses, you should always be able to guess the number correctly through binary elimination:\n";
	pressToContinue();
	std::cout << "Guess #1: 50 | Result: too high";
	pressToContinue();
	std::cout << "Guess #2: 25 | Result: too high";
	pressToContinue();
	std::cout << "Guess #3: 13 | Result: too high";
	pressToContinue();
	std::cout << "Guess #4: 7 | Result: too high";
	pressToContinue();
	std::cout << "Guess #5: 4 | Result: too high";
	pressToContinue();
	std::cout << "Guess #6: 2 | Result: too high";
	pressToContinue();
	std::cout << "FINAL GUESS, MAKE IT COUNT!\n";
	std::cout << "Guess #7: 1 | Result: correct!\n";
	pressToContinue();
	std::cout << "Notice how you could cut the number in half every time, and even when your guess wasn't a perfect split (since the previous guess was an odd number), by giving your guess the un-benefit of the doubt, you were still able to know, to an absolute degree, that your final guess would be correct.\n";
	pressToContinue();

	// logarithmic junk
	std::cout << "With that in mind, by doing a simple logarithmic calculation (the floor of log(base 2, guessingRange#)), I can always give you a single guess less than the amount that guarantees you the guess (currently the game plays with fixed ranges, custom ranges may be coming soon).\n";
	pressToContinue();

	// money rules
	std::cout << "Now, for additional rules!\n";
	pressToContinue();
	std::cout << "You will gain a certain amount of money every time you guess correctly, and you will lose a certain amount of money every time you guess incorrectly.\n";
	pressToContinue();
	std::cout << "Initially, the game will feel rigged.  It is.  I can guarantee you that you will at some point fall into debt.\n";
	pressToContinue();
	std::cout << "This is where raises come in.  Each time you guess a correct number, you will earn one game win.\n";
	pressToContinue();
	std::cout << "After a certain amount of game wins, your money earned per win will go up.  This is how you eventually start making ends meet instead of falling into more and more debt.\n";
	pressToContinue();
	std::cout << "To counteract this, after you earn a certain amount of money, the level of difficulty will go up.  This will increase the amount of money you lose upon an incorrect guess.\n";
	pressToContinue();
	std::cout << "So, while you get raises for more wins, each time your wallet gets a little too large, the difficulty ramps up.\n";
	pressToContinue();
	std::cout << "Of course, this ends once you get to a million dollars.  In that case, the game ends.  You've won.\n";
	pressToContinue();

	// now about prizes
	std::cout << "There will also be an option for winning prizes!  More rules will be provided in-game on that matter.\n";
	pressToContinue();
	std::cout << "For now, all you need to know is that you need money to earn money for prizes.  It's very much like gambling.  Just with binary, not financial, consequences.\n";
	pressToContinue();

	// inventory shenanigans
	std::cout << "You will be able to see you inventory/stats while you play.\n";
	pressToContinue();
	std::cout << "Press 'e' to see your inventory.  You can only see your inventory when you're in the HOME state.  Your inventory reviews:\n";
	pressToContinue();
	std::cout << "1) Your balance ($ in wallet)";
	pressToContinue();
	std::cout << "2) Your current winnings per correct guess";
	pressToContinue();
	std::cout << "3) Your current losings per incorrect guess";
	pressToContinue();
	std::cout << "4) Money needed for next difficulty level";
	pressToContinue();
	std::cout << "5) Game wins needed for next raise";
	pressToContinue();
	std::cout << "6) Total games won\n\n";
	pressToContinue();

	std::cout << "The rest of the controls will be given to you when prompted.  For example, you may see the line:\n";
	std::cout << "Press (x) for normal earnings.\nPress (y) for double-or-nothing.\nPress (x) for mystery prize.\n";
	pressToContinue();
	std::cout << "Make sure that you type each key in lowercase, without any spaces before or after.  Then, you will need to press enter to submit your input.\n";
	pressToContinue();
	std::cout << "If, for any odd reason, you would like to read through these rules again, press (r) when in the HOME state (not playing a game).\n";
	pressToContinue();
	std::cout << "That about wraps up the rules!  Let's play the game!  It'll be fun :)\n\n";
	clearbuffer();
}
#include<iostream>
#include<string>
#include<cstdlib>

using namespace std;

enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };

enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

struct stRoundResults {

	short RoundNumber = 0;
	enGameChoice PlayerChoice;
	enGameChoice ComputerChoice;
	enWinner RoundWinner;
};

struct stGameResults {

	short NumberOfRounds = 0;
	short Player1WonTimes = 0;
	short ComputerWonTimes = 0;
	short DrawTimes = 0;
	enWinner enFinalWinner;
	string FinalWinner = "";
};

short ReadRoundsNumber(short From, short To) {

	int Number = 1;

	do {
		cout << "How Many Rounds ? (1 to 10)" << endl;
		cin >> Number;
	} while (Number < From || Number > To);

	return Number;

}

enGameChoice ReadPlayerChoice(short From, short To) {

	int Choice = 1;

	do {
		cout << "Your Choice : [1]:Stone, [2]:Paper, [3]:Scissors : ? ";
		cin >> Choice;
	} while (Choice < From || Choice > To);

	return (enGameChoice)Choice;

}

int RandomNumber(int From, int To) {

	int Number = rand() % (To - From + 1) + From;

	return Number;
}

enGameChoice GetComputerChoice() {

	return (enGameChoice)RandomNumber(1, 3);
}

string WinnerName(enWinner Winner) {

	string WinnerArr[3] = { "Player1", "Computer", "No Winner" };

	return WinnerArr[Winner - 1];
}

string ChoisesNames(enGameChoice Choice) {

	string ChoiceArr[3] = { "Stone", "Paper", "Scissors" };

	return ChoiceArr[Choice - 1];
}

void SetWinnerScreenColor(enWinner Winner) {

	switch (Winner) {

	case(enWinner::Player1):
		system("color 2F");
		break;
	case(enWinner::Computer):
		system("color 4F");
		cout << "\a";
		break;
	case(enWinner::Draw):
		system("color 6F");
		break;

	}
}


void ShowRoundResults(stRoundResults RoundResults) {

	cout << "_____________Round [" << RoundResults.RoundNumber << "]____________\n\n";
	cout << "Player1 Choice : " << ChoisesNames(RoundResults.PlayerChoice) << endl;
	cout << "Computer Choice : " << ChoisesNames(RoundResults.ComputerChoice) << endl;
	cout << "Round Winner : " << WinnerName(RoundResults.RoundWinner) << endl;
	cout << "_______________________________________________________\n\n";

	SetWinnerScreenColor(RoundResults.RoundWinner);
}


enWinner WhoWonTheRound(stRoundResults RoundResults) {


	if (RoundResults.PlayerChoice == RoundResults.ComputerChoice) {

		return enWinner::Draw;
	}
	else {

		switch (RoundResults.PlayerChoice) {

		case(enGameChoice::Stone):
			if (RoundResults.ComputerChoice == enGameChoice::Paper)
				return enWinner::Computer;
		case(enGameChoice::Paper):
			if (RoundResults.ComputerChoice == enGameChoice::Scissors)
				return enWinner::Computer;
		case(enGameChoice::Scissors):
			if (RoundResults.ComputerChoice == enGameChoice::Stone)
				return enWinner::Computer;
		}
	}

	return enWinner::Player1;
}

enWinner WhoWonTheGame(short Player1WonTimes, short ComputerWonTimes) {

	if (ComputerWonTimes == Player1WonTimes) {

		return enWinner::Draw;
	}
	else if (ComputerWonTimes > Player1WonTimes) {
		return enWinner::Computer;
	}
	else
		return enWinner::Player1;
}


stGameResults PlayGame(short Rounds) {


	stRoundResults RoundResults;

	short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

	for (short RoundNumber = 1; RoundNumber <= Rounds; RoundNumber++) {

		cout << "Round [" << RoundNumber << "] begins : " << endl;
		RoundResults.RoundNumber = RoundNumber;
		RoundResults.PlayerChoice = ReadPlayerChoice(1, 3);
		RoundResults.ComputerChoice = GetComputerChoice();

		RoundResults.RoundWinner = WhoWonTheRound(RoundResults);

		switch (RoundResults.RoundWinner) {

		case(enWinner::Player1):
			Player1WinTimes++;
			break;
		case(enWinner::Computer):
			ComputerWinTimes++;
			break;
		case(enWinner::Draw):
			DrawTimes++;
			break;
		}

		ShowRoundResults(RoundResults);

	}

	return { Rounds, Player1WinTimes, ComputerWinTimes, DrawTimes, WhoWonTheGame(Player1WinTimes, ComputerWinTimes),WinnerName(WhoWonTheGame(Player1WinTimes, ComputerWinTimes)) };
}

string Tabs(short NumberOfTabs) {

	for (int i = 1; i <= NumberOfTabs; i++) {

		cout << "\t";
	}

	return "\t";
}

void PrintGameOver() {

	cout << Tabs(3) << "______________________________________________________________________\n\n";
	cout << Tabs(3) << "                        + + + G a m e O v e r + + +\n\n";
	cout << Tabs(3) << "______________________________________________________________________\n\n";
}

void ShowGameResults(stGameResults GameResults) {

	cout << Tabs(3) << "___________________________[Game Results______________________________\n\n";
	cout << Tabs(3) << "Game Rounds           : " << GameResults.NumberOfRounds << endl;
	cout << Tabs(3) << "Player1 Won Times     : " << GameResults.Player1WonTimes << endl;
	cout << Tabs(3) << "Computer Won Times    : " << GameResults.ComputerWonTimes << endl;
	cout << Tabs(3) << "Draw Times            : " << GameResults.DrawTimes << endl;
	cout << Tabs(3) << "Final Winner          : " << GameResults.FinalWinner << endl;

	//SetWinnerScreenColor(GameResults.enFinalWinner);
}


void ResetScreen() {

	system("cls");
	system("color 0F");

}

void StartGame() {

	char PlayAgain = 'y';

	do {

		ResetScreen();

		stGameResults GameResults = PlayGame(ReadRoundsNumber(1, 10));

		PrintGameOver();
		ShowGameResults(GameResults);

		cout << Tabs(3) << "Do You Want To Play Again? (Y/N) ? ";
		cin >> PlayAgain;

	} while (PlayAgain == 'y' || PlayAgain == 'Y');
}


int main() {

	srand((unsigned)time(NULL));
	StartGame();

	return 0;
}
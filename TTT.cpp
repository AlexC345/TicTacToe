#include <iostream>
#include <cstring>
using namespace std;

void printGrid(char grid[3][3]){ //prints the grid
	cout << "  1 2 3" << endl; //prints numbers horizontally
	char characters[] = {'a','b','c'};
	for (int i=0; i < 3; i++){ //prints grid and letters vertically
		cout << characters[i] << " ";
		for (int j=0; j < 3; j++){
			cout << grid[i][j] << " ";
		}
		cout << endl;
	}
}

bool isWon(char grid[3][3], char turn){ //checks to see if a player has won
	//check horizontal
	for (int i=0; i<3; i++){
		bool horzCheck = true;
		for (int j=0; j<3; j++){
			if (not(grid[i][j] == turn)){
				horzCheck = false;
			}
		}
		if (horzCheck){
			return true;
		}
	}
	//check vertical
	for (int i=0; i<3; i++){
		bool vertCheck = true;
		for (int j=0; j<3; j++){
			if (not(grid[j][i] == turn)){
				vertCheck = false;
			}	
		}
		if (vertCheck){
			return true;
		}
	}
	//check diagonals
	if (((grid[0][0] == turn) and (grid[1][1] == turn) and (grid[2][2] == turn)) or ((grid[0][2] == turn) and (grid[1][1] == turn) and (grid[2][0] == turn))){
		return true;
	}
	return false; //if none have triggered, return false (no one has won)
}

bool isTie(char grid[3][3], char turn){ //checks for a tie
	int filledTiles = 0;
	for (int i=0; i<3; i++){ //counts the number of non empty tiles
		for (int j=0; j<3; j++){
			if (not(grid[i][j] == ' ')){
				filledTiles += 1;
			}
		}
	}
	return ((filledTiles == 9) and (not isWon(grid, turn))); //if all tiles are filled and no one has won, its a tie
}

int main(){ //main loop
	
	char playAgain = 'y'; //play again variable initally at yes

	int XWins = 0;
	int OWins = 0;

	//Creates array of grid
	char grid[3][3] = {{' ',' ',' '},{' ',' ',' '},{' ',' ',' '}};
	char letters[3] = {'a','b','c'};
	char numbers[3] = {'1','2','3'};

	int turn = 0; // 0=X   1=O

	char turnType[2] = {'X', 'O'};
	
	while (playAgain == 'y'){ //while the players still want to play:
		cout << "NEW GAME START" << endl;
		//sets variables at start of every game (resets board, sets turn to X)
		for (int i=0; i<3; i++){
			for (int j=0; j<3; j++){
				grid[i][j] = ' ';
			}
		}
		turn = 0;
		//prints the grid initially
		printGrid(grid);
		//Game loop
		while((isWon(grid, turnType[(turn+1)%2]) == false) and (isTie(grid, turnType[(turn+1)%2]) == false)){ //while no one has won yet and the game isnt a tie:
			//Prints turn
			cout << "        Turn: " << turnType[turn] << endl;
		
			//Gets player move and only gets first 2 characters
			char move[100];
			cout << "Enter move: ";
			cin >> move;
			move[2] = '\0';
			//checks to see if input was a valid move
			bool validMove = false;
			for (int i=0; i<3; i++){
				for (int j=0; j<3; j++){
					if ((move[0] == letters[i]) and (move[1] == numbers[j])){ //if move is a valid:
						validMove = true;
						cout << "Player move: " << move << endl;
						move[0] = i + '0'; //turns move into a char
					}
				}
			}
			//checks to see if the move isnt already taken and if the move is valid
			if (validMove and grid[move[0]-'0'][move[1]-1-'0'] == ' '){
				grid[move[0]-'0'][move[1]-1-'0'] = turnType[turn]; //replace tile on grid with valid move
				printGrid(grid); //reprints grid
				turn = (turn+1)%2; //alternates move (next move)
			}
			else{ //if the move is not valid:
				//prints invalid move
				cout << "\n" << "Invalid move!" << endl;
			}
		}
		//after the game is over:
		if (isWon(grid, turnType[(turn+1)%2])){ //if someone won, print it out
			cout << turnType[(turn+1)%2] << " Wins!" << endl; //uses (turn+1)%2 because right after the move it alternates the turn so we need to go back to the original turn (being the player who won)
			if (turnType[(turn+1)%2] == 'X'){ //adds a win to whoever won
				XWins += 1;
			}
			else if (turnType[(turn+1)%2] == 'O'){
				OWins += 1;
			}
		}
		if (isTie(grid, turnType[(turn+1)%2])){ //if its a tie, print it out
			cout << "Tie!" << endl;
		}

		cout << "         X Wins: " << XWins << endl; //prints out total wins of each player
		cout << "         O Wins: " << OWins << endl;

		cout << "Play Again? (y/n): "; //ask player if they want to play again and gets player input of y or n
		cin >> playAgain;
	}
	//after player does not want to play again:
	cout << '\n' << "Thanks for playing!"; //print thanks for playing and ends program
	return 0;
}

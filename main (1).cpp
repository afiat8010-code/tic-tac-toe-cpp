/*
 * =====================================================================
 *  Tic Tac Toe Game (Console)
 * =====================================================================
 *  Author      : Afia Tasnim (CSE, BUBT)
 *  Language    : C++
 *
 *  Features:
 *      - Player vs Player mode
 *      - Player vs Computer mode (computer picks a random empty cell)
 *      - Pause a game and resume it later (saved in pausedgame.txt)
 *      - Player ranking / leaderboard (saved in ranking.txt)
 *      - Input validation for wrong or already-taken moves
 *
 *  Concepts used:
 *      2D arrays, functions, file handling (ifstream / ofstream),
 *      sorting, random number generation
 *
 *  How to run:
 *      g++ main.cpp -o main
 *      ./main
 * =====================================================================
 */

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// ---------------------------------------------------------------------
// File names and limits
// ---------------------------------------------------------------------
const string PAUSE_FILE   = "pausedgame.txt";
const string RANKING_FILE = "ranking.txt";
const int    MAX_PLAYERS  = 100;

// ---------------------------------------------------------------------
// Global game state
// ---------------------------------------------------------------------
char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

char   turn       = 'X';    // whose turn it is: 'X' or 'O'
int    gameMode   = 0;      // 1 = Player vs Player, 2 = Player vs Computer
bool   gamePaused = false;

string player1;             // always plays X
string player2;             // always plays O ("Computer" in mode 2)

// ---------------------------------------------------------------------
// Function declarations
// ---------------------------------------------------------------------
void resetBoard();
void displayBoard();
void clearInput();
bool checkWinner();
bool isBoardFull();
void playerMove();
void computerMove();
void pauseGame();
bool resumeGame();
void saveRanking(const string &winner);
void showRanking();
void playGame(int mode);

// =====================================================================
// Board Functions
// =====================================================================

// Resets the board back to numbers 1-9 and starts with X
void resetBoard()
{
    char pos = '1';
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            board[r][c] = pos++;

    turn = 'X';
    gamePaused = false;
}

// Prints the board on the screen
void displayBoard()
{
    cout << "\n";
    cout << "     |     |     \n";
    cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "\n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "\n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "\n";
    cout << "     |     |     \n";
}

// Clears wrong input from cin (for example, letters instead of numbers)
void clearInput()
{
    cin.clear();
    cin.ignore(10000, '\n');
}

// Returns true if any row, column or diagonal has the same symbol
bool checkWinner()
{
    // Check all rows and columns
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return true;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return true;
    }

    // Check both diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return true;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return true;

    return false;
}

// Returns true if every cell is filled with X or O
bool isBoardFull()
{
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] != 'X' && board[r][c] != 'O')
                return false;

    return true;
}

// =====================================================================
// Move Functions
// =====================================================================

// Takes a move from the current human player (or P to pause)
void playerMove()
{
    string input;

    while (true)
    {
        cout << "\n";
        if (turn == 'X')
            cout << player1 << "'s turn [X]\n";
        else
            cout << player2 << "'s turn [O]\n";

        cout << "Enter a number (1-9) or press P to pause: ";
        cin >> input;

        // Pause request: save the game and stop
        if (input == "P" || input == "p")
        {
            pauseGame();
            return;
        }

        // Input must be a single digit from 1 to 9
        if (input.length() != 1 || input[0] < '1' || input[0] > '9')
        {
            cout << "That is not valid. Please enter a number from 1 to 9.\n";
            continue;
        }

        // Convert position (1-9) to row and column (0-2)
        int pos = input[0] - '0';
        int row = (pos - 1) / 3;
        int col = (pos - 1) % 3;

        // The cell must be empty
        if (board[row][col] == 'X' || board[row][col] == 'O')
        {
            cout << "That spot is already taken. Try a different one.\n";
            continue;
        }

        board[row][col] = turn;
        turn = (turn == 'X') ? 'O' : 'X';   // switch turn
        break;
    }
}

// Computer picks a random empty cell
void computerMove()
{
    int available[9];
    int count = 0;

    // Collect all empty cells (stored as 0-8)
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] != 'X' && board[r][c] != 'O')
                available[count++] = r * 3 + c;

    if (count > 0)
    {
        int pick = available[rand() % count];
        board[pick / 3][pick % 3] = 'O';

        cout << "\nComputer picked position " << pick + 1 << ".\n";
        turn = 'X';
    }
}

// =====================================================================
// Pause / Resume Functions (File Handling)
// =====================================================================

// Saves the current game to a file so it can be resumed later
void pauseGame()
{
    ofstream file(PAUSE_FILE);

    if (!file)
    {
        cout << "\nSorry, could not save the game right now.\n";
        return;
    }

    // Save: mode, player names, current turn, then the board
    file << gameMode << "\n" << player1 << "\n" << player2 << "\n" << turn << "\n";

    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
            file << board[r][c] << " ";
        file << "\n";
    }

    file.close();
    gamePaused = true;

    cout << "\nGame paused and saved. You can continue from the main menu.\n";
}

// Loads the saved game from the file and continues it
bool resumeGame()
{
    ifstream file(PAUSE_FILE);

    if (!file)
    {
        cout << "\nNo saved game was found.\n";
        return false;
    }

    file >> gameMode >> player1 >> player2 >> turn;

    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            file >> board[r][c];

    file.close();
    gamePaused = false;

    cout << "\nGame loaded! Continuing from where you left off.\n";
    playGame(gameMode);

    return true;
}

// =====================================================================
// Ranking Functions (File Handling + Sorting)
// =====================================================================

// Adds one win for the winner in the ranking file
void saveRanking(const string &winner)
{
    string names[MAX_PLAYERS];
    int    wins[MAX_PLAYERS];
    int    total = 0;

    // Step 1: read existing ranking data
    ifstream inFile(RANKING_FILE);
    while (total < MAX_PLAYERS && inFile >> names[total] >> wins[total])
        total++;
    inFile.close();

    // Step 2: if the player already exists, increase their wins
    bool found = false;
    for (int i = 0; i < total; i++)
    {
        if (names[i] == winner)
        {
            wins[i]++;
            found = true;
            break;
        }
    }

    // Step 3: otherwise add them as a new player
    if (!found && total < MAX_PLAYERS)
    {
        names[total] = winner;
        wins[total]  = 1;
        total++;
    }

    // Step 4: write everything back to the file
    ofstream outFile(RANKING_FILE);
    for (int i = 0; i < total; i++)
        outFile << names[i] << " " << wins[i] << "\n";
    outFile.close();
}

// Reads the ranking file and shows the leaderboard (most wins first)
void showRanking()
{
    string names[MAX_PLAYERS];
    int    wins[MAX_PLAYERS];
    int    total = 0;

    ifstream file(RANKING_FILE);

    if (!file)
    {
        cout << "\nNo ranking data found yet. Play a game first!\n";
        return;
    }

    while (total < MAX_PLAYERS && file >> names[total] >> wins[total])
        total++;
    file.close();

    // Sort players by wins in descending order (simple exchange sort):
    // for each position i, swap in any later player with more wins
    for (int i = 0; i < total - 1; i++)
    {
        for (int j = i + 1; j < total; j++)
        {
            if (wins[j] > wins[i])
            {
                swap(wins[i], wins[j]);
                swap(names[i], names[j]);
            }
        }
    }

    cout << "\n================================\n";
    cout << "         PLAYER RANKING\n";
    cout << "================================\n";
    cout << "Rank\tPlayer\t\tWins\n";
    cout << "--------------------------------\n";

    for (int i = 0; i < total; i++)
        cout << i + 1 << "\t" << names[i] << "\t\t" << wins[i] << "\n";

    cout << "================================\n";
}

// =====================================================================
// Main Game Loop
// =====================================================================
void playGame(int mode)
{
    gameMode = mode;

    while (true)
    {
        displayBoard();

        // Decide who moves: X is always a human player.
        // O is a human in mode 1 and the computer in mode 2.
        if (turn == 'X' || gameMode == 1)
            playerMove();
        else
            computerMove();

        // Stop if the player paused the game
        if (gamePaused) return;

        // Check for a winner.
        // The turn has already switched, so the winner is the OTHER player.
        if (checkWinner())
        {
            displayBoard();

            string winner = (turn == 'O') ? player1 : player2;

            cout << "\n================================\n";
            cout << "Nice one, " << winner << "! You won the game!\n";
            cout << "================================\n";

            saveRanking(winner);
            remove(PAUSE_FILE.c_str());   // finished game: delete saved file
            break;
        }

        // Check for a draw
        if (isBoardFull())
        {
            displayBoard();

            cout << "\n================================\n";
            cout << "It's a draw! Both players did well.\n";
            cout << "================================\n";

            remove(PAUSE_FILE.c_str());
            break;
        }
    }
}

// =====================================================================
// Main Function (Menu)
// =====================================================================
int main()
{
    srand(time(0));   // different random moves every run

    int choice;

    while (true)
    {
        cout << "\n\n";
        cout << "================================\n";
        cout << "         TIC TAC TOE\n";
        cout << "================================\n";
        cout << "1. Player vs Player\n";
        cout << "2. Player vs Computer\n";
        cout << "3. Resume Paused Game\n";
        cout << "4. View Ranking\n";
        cout << "5. Exit\n";
        cout << "--------------------------------\n";
        cout << "Choose an option: ";

        cin >> choice;

        if (cin.fail())
        {
            clearInput();
            cout << "\nPlease enter a number from 1 to 5.\n";
            continue;
        }

        if (choice == 1)
        {
            resetBoard();
            cout << "\nEnter Player 1 name (one word): ";
            cin >> player1;
            cout << "Enter Player 2 name (one word): ";
            cin >> player2;
            cout << "\n" << player1 << " will play as X and "
                 << player2 << " will play as O.\n";
            playGame(1);
        }
        else if (choice == 2)
        {
            resetBoard();
            cout << "\nEnter your name (one word): ";
            cin >> player1;
            player2 = "Computer";
            cout << "\n" << player1 << " will play as X and Computer will play as O.\n";
            playGame(2);
        }
        else if (choice == 3)
        {
            resumeGame();
        }
        else if (choice == 4)
        {
            showRanking();
            cout << "\nType any letter and press Enter to go back to the menu: ";
            string tmp;
            cin >> tmp;
        }
        else if (choice == 5)
        {
            cout << "\nThanks for playing Tic Tac Toe. Bye!\n";
            break;
        }
        else
        {
            cout << "\nWrong choice. Please pick a number from 1 to 5.\n";
        }
    }

    return 0;
}

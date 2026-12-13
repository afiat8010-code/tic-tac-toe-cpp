# 🎮 Tic Tac Toe Game in C++

A console-based Tic Tac Toe game written in C++, with two game modes, pause/resume support and a player ranking system.

## ✨ Features
- **Player vs Player** mode
- **Player vs Computer** mode (the computer picks a random empty cell)
- **Pause and resume:** press `P` during a game to save it, then continue later from the menu
- **Player ranking:** every win is saved, and a sorted leaderboard can be viewed anytime
- Input validation for wrong inputs and already-taken cells

## 🧠 Concepts Used
- 2D arrays (game board)
- Functions and modular design
- File handling with `ifstream` / `ofstream` (save game and ranking)
- Sorting (leaderboard ordered by number of wins)
- Random number generation (`rand`, `srand`)

## 📂 Files Created While Playing
| File | Purpose |
|---|---|
| `pausedgame.txt` | Stores a paused game (mode, players, turn and board) |
| `ranking.txt` | Stores each player's name and number of wins |

## 🕹️ How to Play
1. Choose a mode from the menu.
2. Enter a number from **1 to 9** to place your mark:
```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```
3. Get three in a row (horizontal, vertical or diagonal) to win!

## ▶️ How to Run
```bash
g++ main.cpp -o main
./main
```

## 🚀 Future Improvements
- Smarter computer opponent using the Minimax algorithm

## 👩‍💻 Author
**Afia Tasnim** — CSE Student, Bangladesh University of Business & Technology (BUBT)
[LinkedIn](https://www.linkedin.com/in/afia-tasnim01)

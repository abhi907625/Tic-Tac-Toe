# Tic Tac Toe Game

### Description
The Tic Tac Toe is two player game, and has 3x3 board. where each player can draw either circle or cross in the box. The player won the game if the player draw three adjacent shape (circle or cross) either in verticall or horizontally or diagonally, else the game is draw.

### Dependencies
1. SFML 3.0.1
2. C++17
3. gTest 1.17 (for testing purpose)

Modes:
1. **PlayerVsPlayer**: In this mode, 2 player compete with each other. Replace 'GameMode::PlayerVsAI' with 'GameMode::PlayerVsPlayer' in main.cpp for two player mode. 
2. **PlayerVsAI**: This mode if for single player. In this mode, computer will play against player.

## Screenshots
![Tic Tac Toe](image.png)

## Build Instruction
1. Open **powershell** or **cmd**, and run 
`git clone git@github.com:abhi907625/Tic-Tac-Toe.git Tic-Tac-Toe` command.
2. `cd Tic-Tac-Toe`, then run `cmake -B build`
3. Finally, run `cmake --build build`
4. For Powershell, `build/bin/Debug/main.exe`, or If you are using cmd, `build\bin\Debug\main.exe`

## Todo
1. Background
2. Menu screen
3. Animation
4. Sound
#pragma once
#include <vector>
#include "GamePiece.h"

// GameState defines the all possible state of the game
enum class GameState
{
    Playing,
    CircleWin,
    CrossWin,
    Draw
};

GameState CheckWinCondition(std::vector<std::vector<GamePiece::PieceType>>& boardState, int turnCount);
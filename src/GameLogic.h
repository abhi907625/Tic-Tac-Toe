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

GameState CheckWinCondition(std::vector<std::vector<GamePiece::PieceType>>& boardState, int turnCount) 
{
    // Check matching rows
    for (int i = 0; i < 3; i++)
    {
        if (boardState[i][0] != GamePiece::PieceType::None &&
            boardState[i][0] == boardState[i][1] &&
            boardState[i][1] == boardState[i][2])
        {
            return (boardState[i][0] == GamePiece::PieceType::Circle) ? GameState::CircleWin : GameState::CrossWin;

        }
    }

    // Check matching columns
    for (int j = 0; j < 3; j++)
    {
        if (boardState[0][j] != GamePiece::PieceType::None &&
            boardState[0][j] == boardState[1][j] &&
            boardState[1][j] == boardState[2][j])
        {
            return (boardState[0][j] == GamePiece::PieceType::Circle) ? GameState::CircleWin : GameState::CrossWin;
        }
    }

    // Check Main diagonal (top-left to bottom-right)
    if (boardState[0][0] != GamePiece::PieceType::None &&
        boardState[0][0] == boardState[1][1] &&
        boardState[1][1] == boardState[2][2])
    {
        return (boardState[0][0] == GamePiece::PieceType::Circle) ? GameState::CircleWin : GameState::CrossWin;
    }

    // Check Anti-diagonal (top-right to bottom-left)
    if (boardState[0][2] != GamePiece::PieceType::None &&
        boardState[0][2] == boardState[1][1] &&
        boardState[1][1] == boardState[2][0])
    {
        return (boardState[0][2] == GamePiece::PieceType::Circle) ? GameState::CircleWin : GameState::CrossWin;
    }

    // Check for draw condition
    // If all cells are filled and no winner, it's a draw
    // Note: There are 9 cells in total, so if turn count reaches 9 and no winner, it's a draw
    if (turnCount == 9)
    {
        return GameState::Draw;
    }

    return GameState::Playing;
}
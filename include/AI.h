#pragma once
#include "GamePiece.h"
#include <SFML/Graphics.hpp>
#include "GameLogic.h"
#include <vector>
#include <cmath>
#include <limits>

// A clear struct for returning a move
struct Move
{
    int row = -1;
    int col = -1;
};

class AIPlayer
{
public:
    AIPlayer(GamePiece::PieceType playerSymbol);
    Move GetBestMove(std::vector<std::vector<GamePiece::PieceType>> boardState, int turnCount);
    inline GamePiece::PieceType GetPlayerSymbol() const { return m_playerSymbol; }

private:
    int EvaluateBoard(std::vector<std::vector<GamePiece::PieceType>> boardState, int turnCount);
    int MinMax(std::vector<std::vector<GamePiece::PieceType>> boardState, int turnCount, bool isMaximizing, int alpha, int beta);
    std::vector<Move> GetAvailableMoves(const std::vector<std::vector<GamePiece::PieceType>> &boardState);

private:
    GamePiece::PieceType m_playerSymbol;
    GamePiece::PieceType m_opponentSymbol;
};

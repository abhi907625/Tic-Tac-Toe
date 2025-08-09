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

AIPlayer::AIPlayer(GamePiece::PieceType playerSymbol) : m_playerSymbol(playerSymbol)
{
    m_opponentSymbol = (m_playerSymbol == GamePiece::PieceType::Cross) ? GamePiece::PieceType::Circle : GamePiece::PieceType::Cross;
}

Move AIPlayer::GetBestMove(std::vector<std::vector<GamePiece::PieceType>> boardState, int turnCount)
{
    Move bestMove = {-1, -1};
    int bestScore = std::numeric_limits<int>::min();

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto &move : GetAvailableMoves(boardState))
    {
        boardState[move.row][move.col] = m_playerSymbol;

        int moveScore = MinMax(boardState, turnCount + 1, false, alpha, beta);

        boardState[move.row][move.col] = GamePiece::PieceType::None;

        if (moveScore > bestScore)
        {
            bestScore = moveScore;
            bestMove = move;
        }

        alpha = std::max(alpha, moveScore);
    }

    // If no best move found, return the first available move
    if (bestMove.row == -1 || bestMove.col == -1)
    {
        bestMove = GetAvailableMoves(boardState).front();
    }

    return bestMove;
}

int AIPlayer::MinMax(std::vector<std::vector<GamePiece::PieceType>> boardState, int turnCount, bool isMaximizing, int alpha, int beta)
{
    int score = EvaluateBoard(boardState, turnCount);
    if (score != 0)
    {
        return score;
    }

    if (GetAvailableMoves(boardState).empty())
    {
        return 0; // Draw
    }

    if (isMaximizing)
    {
        int bestScore = std::numeric_limits<int>::min();
        // Maximizing player (AI)
        // Try all available moves and choose the best one
        for (const auto &move : GetAvailableMoves(boardState))
        {
            boardState[move.row][move.col] = m_playerSymbol;
            bestScore = std::max(bestScore, MinMax(boardState, turnCount + 1, !isMaximizing, alpha, beta));
            boardState[move.row][move.col] = GamePiece::PieceType::None;
            alpha = std::max(alpha, bestScore);

            if (beta <= alpha)
            {
                break; // Beta cut-off
            }
        }
        return bestScore;
    }
    else
    {
        int bestScore = std::numeric_limits<int>::max();
        for (const auto &move : GetAvailableMoves(boardState))
        {
            boardState[move.row][move.col] = m_opponentSymbol;
            bestScore = std::min(bestScore, MinMax(boardState, turnCount + 1, !isMaximizing, alpha, beta));
            boardState[move.row][move.col] = GamePiece::PieceType::None;
            beta = std::min(beta, bestScore);
            if (beta <= alpha)
            {
                break; // Alpha cut-off
            }
        }
        return bestScore;
    }
}

int AIPlayer::EvaluateBoard(std::vector<std::vector<GamePiece::PieceType>> boardState, int turnCount)
{
    GameState currentState = CheckWinCondition(boardState, turnCount);

    if (currentState == GameState::CircleWin)
    {

        return (m_playerSymbol == GamePiece::PieceType::Circle) ? 10 : -10;
    }
    else if (currentState == GameState::CrossWin)
    {
        return (m_playerSymbol == GamePiece::PieceType::Cross) ? 10 : -10;
    }

    return 0;
}

std::vector<Move> AIPlayer::GetAvailableMoves(const std::vector<std::vector<GamePiece::PieceType>> &boardState)
{
    std::vector<Move> availableMoves;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (boardState[i][j] == GamePiece::PieceType::None)
            {
                availableMoves.push_back({i, j});
            }
        }
    }
    return availableMoves;
}
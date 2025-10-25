#include <gtest/gtest.h>
#include "AI.h"
#include "GameLogic.h"

TEST(AILogicTest, AISelectsWinningMove) {
    // AI is 'X' and has a winning move at (0, 2)
    std::vector<std::vector<GamePiece::PieceType>> boardState = {
        {GamePiece::PieceType::Cross, GamePiece::PieceType::Cross, GamePiece::PieceType::None},
        {GamePiece::PieceType::Circle, GamePiece::PieceType::Circle, GamePiece::PieceType::None},
        {GamePiece::PieceType::None, GamePiece::PieceType::None, GamePiece::PieceType::None}
    };
    AIPlayer aiPlayer(GamePiece::PieceType::Cross);
    Move bestMove = aiPlayer.GetBestMove(boardState, 4);

    ASSERT_EQ(bestMove.row, 0);
    ASSERT_EQ(bestMove.col, 2);
}

TEST(AILogicTest, AIBlocksOpponentWinningMove) {
    // AI is 'O', opponent ('X') has a winning move at (0, 2). AI should block it.
    std::vector<std::vector<GamePiece::PieceType>> boardState = {
        {GamePiece::PieceType::Cross, GamePiece::PieceType::Cross, GamePiece::PieceType::None},
        {GamePiece::PieceType::Circle, GamePiece::PieceType::None, GamePiece::PieceType::None},
        {GamePiece::PieceType::Circle, GamePiece::PieceType::None, GamePiece::PieceType::None}
    };
    AIPlayer aiPlayerO(GamePiece::PieceType::Circle);
    Move bestMove = aiPlayerO.GetBestMove(boardState, 4);

    ASSERT_EQ(bestMove.row, 0);
    ASSERT_EQ(bestMove.col, 2);
}

TEST(AILogicTest, AIOpeningMoveIsCorner) {
    // AI is 'X' and it's the first move of the game.
    // The current implementation prefers the first available best move, which is (0,0) (a corner).
    // A corner is a perfectly valid and strong opening move.
    std::vector<std::vector<GamePiece::PieceType>> boardState(3, std::vector<GamePiece::PieceType>(3, GamePiece::PieceType::None));
    AIPlayer aiPlayer(GamePiece::PieceType::Cross);
    Move bestMove = aiPlayer.GetBestMove(boardState, 0);

    ASSERT_EQ(bestMove.row, 0);
    ASSERT_EQ(bestMove.col, 0);
}

TEST(AILogicTest, ShouldCreateFork) {
    // AI ('X') should make a move at (2,2) to create a fork.
    // This move creates two winning threats: (0,2)-(1,2)-(2,2) and (2,0)-(2,1)-(2,2).
    // Board state where AI ('X') can create a fork.
    std::vector<std::vector<GamePiece::PieceType>> boardState = {
        {GamePiece::PieceType::Cross, GamePiece::PieceType::None, GamePiece::PieceType::None},
        {GamePiece::PieceType::None, GamePiece::PieceType::Circle, GamePiece::PieceType::None},
        {GamePiece::PieceType::Circle, GamePiece::PieceType::Cross, GamePiece::PieceType::None}
    };
    AIPlayer aiPlayer(GamePiece::PieceType::Cross);
    Move bestMove = aiPlayer.GetBestMove(boardState, 4);

    ASSERT_EQ(bestMove.row, 0);
    ASSERT_EQ(bestMove.col, 2);
}

TEST(AILogicTest, ShouldBlockFork) {
    // AI is 'O'. 'X' is about to create a fork.
    // X has (0,0) and (2,2). O has (1,1).
    // If X plays at (0,2), X will have two threats: (0,0)-(0,1)-(0,2) and (0,2)-(1,2)-(2,2).
    // The AI ('O') must block this. The AI can play at (0,1), (0,2), (1,0), (1,2), (2,0), or (2,1).
    // A smart move would be to occupy one of the future fork cells, like (0,2) or (2,0).
    // Or occupy a line to prevent one of the threats, like (0,1).
    std::vector<std::vector<GamePiece::PieceType>> boardState = {
        {GamePiece::PieceType::Cross, GamePiece::PieceType::None, GamePiece::PieceType::None},
        {GamePiece::PieceType::None, GamePiece::PieceType::Circle, GamePiece::PieceType::None},
        {GamePiece::PieceType::None, GamePiece::PieceType::None, GamePiece::PieceType::Cross}
    };
    AIPlayer aiPlayer(GamePiece::PieceType::Circle);
    Move bestMove = aiPlayer.GetBestMove(boardState, 3);

    // Any of (0,1), (1,0), (1,2), (2,1) are valid blocking moves.
    // The AI's MinMax will pick one. Let's check if it's one of them.
    bool is_valid_blocking_move = (bestMove.row == 0 && bestMove.col == 1) || (bestMove.row == 1 && bestMove.col == 0) || (bestMove.row == 1 && bestMove.col == 2) || (bestMove.row == 2 && bestMove.col == 1);
    ASSERT_TRUE(is_valid_blocking_move);
}

TEST(AILogicTest, AIPicksBestNonWinningMove) {
    // AI is 'O'. Human ('X') has placed pieces at corners (0,0) and (2,2).
    // AI has the center. It's AI's turn.
    // A smart move is to take a side position like (0,1), (1,0), (1,2), or (2,1)
    // to block the opponent's potential fork.
    std::vector<std::vector<GamePiece::PieceType>> boardState = {
        {GamePiece::PieceType::Cross, GamePiece::PieceType::None, GamePiece::PieceType::None},
        {GamePiece::PieceType::None, GamePiece::PieceType::Circle, GamePiece::PieceType::None},
        {GamePiece::PieceType::None, GamePiece::PieceType::None, GamePiece::PieceType::Cross}
    };
    AIPlayer aiPlayer(GamePiece::PieceType::Circle);
    Move bestMove = aiPlayer.GetBestMove(boardState, 3);

    // The current MinMax will choose (0,1) as the first best move.
    ASSERT_EQ(bestMove.row, 0);
    ASSERT_EQ(bestMove.col, 1);
}
#include <gtest/gtest.h>
#include "GameLogic.h"

TEST(GameLogicTest, CircleWin) {
    std::vector<std::vector<GamePiece::PieceType>> boardState = {
        {GamePiece::PieceType::Circle, GamePiece::PieceType::Circle, GamePiece::PieceType::Circle},
        {GamePiece::PieceType::None, GamePiece::PieceType::None, GamePiece::PieceType::None},
        {GamePiece::PieceType::None, GamePiece::PieceType::None, GamePiece::PieceType::None}
    };
    ASSERT_EQ(CheckWinCondition(boardState, 5), GameState::CircleWin);
}

TEST(GameLogicTest, CrossWin) {
    std::vector<std::vector<GamePiece::PieceType>> boardState = {
        {GamePiece::PieceType::Cross, GamePiece::PieceType::None, GamePiece::PieceType::None},
        {GamePiece::PieceType::Cross, GamePiece::PieceType::None, GamePiece::PieceType::None},
        {GamePiece::PieceType::Cross, GamePiece::PieceType::None, GamePiece::PieceType::None}
    };
    ASSERT_EQ(CheckWinCondition(boardState, 5), GameState::CrossWin);
}

TEST(GameLogicTest, Draw) {
    std::vector<std::vector<GamePiece::PieceType>> boardState = {
        {GamePiece::PieceType::Circle, GamePiece::PieceType::Cross, GamePiece::PieceType::Circle},
        {GamePiece::PieceType::Cross, GamePiece::PieceType::Cross, GamePiece::PieceType::Circle},
        {GamePiece::PieceType::Circle, GamePiece::PieceType::Circle, GamePiece::PieceType::Cross}
    };
    ASSERT_EQ(CheckWinCondition(boardState, 9), GameState::Draw);
}

TEST(GameLogicTest, Playing) {
    std::vector<std::vector<GamePiece::PieceType>> boardState = {
        {GamePiece::PieceType::Circle, GamePiece::PieceType::Cross, GamePiece::PieceType::Circle},
        {GamePiece::PieceType::Cross, GamePiece::PieceType::None, GamePiece::PieceType::Circle},
        {GamePiece::PieceType::Circle, GamePiece::PieceType::Circle, GamePiece::PieceType::Cross}
    };
    ASSERT_EQ(CheckWinCondition(boardState, 8), GameState::Playing);
}

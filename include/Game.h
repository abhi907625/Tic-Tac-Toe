#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "GamePiece.h"
#include "GameLogic.h"
#include <string>
#include "AI.h"
#include "Utility.h"

enum class GameMode
{
    PlayerVsPlayer,
    PlayerVsAI
};

// Player enum to represent the two player of the game
enum class Player
{
    Circle = 0,
    Cross = 1
};

// Forward declaration of CircleShape to avoid circular dependency
namespace sf
{
    class CircleShape;
}

// Game class to manage and implement the game logic
class Game
{
public:
    Game(sf::RenderWindow &window, std::string fontPath = "", GameMode gameMode = GameMode::PlayerVsPlayer, Player aiPlayer = Player::Circle);
    ~Game();
    void ProcessEvent();
    void Update();
    void Render();

private:
    void DrawBoard();                                   // Draw the grid for the game
    void HandleMouseClick(const sf::Event &event);      // Handling Mouse Click Event
    void DrawPieces();                                  // Draw the game pieces on the board
    void MakeHumanMove(int row, int col);               // Helper to handle human moves
    void MakeAIMove();                                  // Helper to handle AI moves
    void CheckForGameOver();                            // Helper to check game state

private:
    sf::RenderWindow &m_window;
    sf::RectangleShape m_board[3][3];                           // 3x3 grid for the game board
    sf::Font m_font;
    GameMode m_gameMode;                                        // Current game mode
    std::unique_ptr<AIPlayer> m_aiPlayer;
    Player m_humanPlayer;                                       // Human player type

    Player m_currentPlayer;                                      // Current player, who is playing
    std::vector<std::unique_ptr<GamePiece>> m_pieces;            // Store game pieces
    GameState m_gameState;                                       // Current game state
    std::vector<std::vector<GamePiece::PieceType>> m_boardState; // 0 for Circle, 1 for Cross, -1 for empty
    int m_turnCount = 0;                                         // Count of turns taken
};

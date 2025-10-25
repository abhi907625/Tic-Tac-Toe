#pragma once
#include <SFML/Graphics.hpp>

// Cross fundamentally consists of two rectangle lines
// Note: In sfml, a line with thickness and length is same as a rectangle with a width and height
struct Cross
{
    sf::RectangleShape line[2];
};

class GamePiece
{
public:

    // PiecType defined the type of game piece
    // Game pieces are either Circle or Cross
    // None is used to represent an empty cell
    enum class PieceType
    {
        None = -1,
        Circle,
        Cross
    };

    GamePiece(PieceType type, const sf::RectangleShape &board)
        : m_type(type), m_board(board)
    {
        // Initialize the game piece based on its type
        if (type == PieceType::Circle)
        {
            m_circleShape = sf::CircleShape();
            SetupCircle(m_circleShape, m_board);
        }
        else
        {
            m_crossShape = Cross();
            SetupCross(m_crossShape, m_board);
        }
    }

    void Draw(sf::RenderWindow &window);                // Draw the game piece on the window
    GamePiece::PieceType GetType() const { return m_type; } // Get the type of the game piece

private:
    void SetupCross(Cross &cross, const sf::RectangleShape &board);     // Draw a Cross
    void SetupCircle(sf::CircleShape &circle, const sf::RectangleShape &board); // Draw a Circle

private:
    PieceType m_type;
    sf::RectangleShape m_board;
    sf::CircleShape m_circleShape;
    Cross m_crossShape;
};

// Comparison operators for PieceType
// Note: These operator overloaders are avoidable in C++20, but are provided for compatibility with older standards.
inline bool operator==(GamePiece::PieceType lhs, GamePiece::PieceType rhs)
{
    return static_cast<int>(lhs) == static_cast<int>(rhs);
}

inline bool operator!=(GamePiece::PieceType lhs, GamePiece::PieceType rhs)
{
    return static_cast<int>(lhs) != static_cast<int>(rhs);
}

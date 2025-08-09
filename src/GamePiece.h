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

void GamePiece::SetupCross(Cross &cross, const sf::RectangleShape &board)
{
    sf::FloatRect gBoardBound = board.getGlobalBounds();
    float boxSize = gBoardBound.size.x; // Board box width
    float diagonalLineSize = boxSize * std::sqrt(2); // Length of the diagonal line
    float lineThickness = 5.f; // Thickness of the cross lines

    // Common setup for both lines
    for (int i = 0; i < 2; ++i)
    {
        cross.line[i].setSize(sf::Vector2f(diagonalLineSize, lineThickness));
        cross.line[i].setFillColor(sf::Color::Blue);

        // Correctly set the origin to the center of the rectangle
        sf::FloatRect lLineBound = cross.line[i].getLocalBounds();
        cross.line[i].setOrigin(sf::Vector2f(lLineBound.size.x / 2.0f, lLineBound.size.y / 2.0f));

        // Position the origin at the center of the board box
        cross.line[i].setPosition(sf::Vector2f(gBoardBound.position.x + gBoardBound.size.x / 2.0f, gBoardBound.position.y + gBoardBound.size.y / 2.0f));
    }

    // Main Diagonal Line (rotates 45 degrees)
    cross.line[0].setRotation(sf::degrees(45.f));

    // Anti-Diagonal Line (rotates -45 degrees)
    cross.line[1].setRotation(sf::degrees(-45.f));
}

void GamePiece::SetupCircle(sf::CircleShape &circle, const sf::RectangleShape &board)
{
    sf::FloatRect gBoxBound = board.getGlobalBounds();
    circle.setRadius(30.0f);
    circle.setOutlineThickness(5.f);
    circle.setOutlineColor(sf::Color(55, 218, 239, 255));
    circle.setFillColor(sf::Color::Transparent);
    sf::FloatRect lCircleBound = circle.getLocalBounds();
    circle.setOrigin(sf::Vector2f(lCircleBound.size.x / 2.0f, lCircleBound.size.x / 2.0f)); // Set origin to the center of the circle

    // Position the circle at the center of the board box
    circle.setPosition(sf::Vector2f((gBoxBound.position.x + gBoxBound.size.x / 2.0f), (gBoxBound.position.y + gBoxBound.size.y / 2.0f)));
}

void GamePiece::Draw(sf::RenderWindow &window)
{
    // Draw the game piece based on its type
    if (m_type == PieceType::Circle)
    {
        // Draw Circle
        SetupCircle(m_circleShape, m_board);
        window.draw(m_circleShape);
    }
    else
    {
        // Draw Cross
        SetupCross(m_crossShape, m_board);
        for (const auto &line : m_crossShape.line)
        {
            window.draw(line);
        }
    }
}
#include "GamePiece.h"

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
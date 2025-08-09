#include "Game.h"
#include <SFML/Graphics.hpp>
#include "AI.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Tic Tac Toe");
    Game game(window, "Resources/font/KeepSinging-ao1K.ttf", GameMode::PlayerVsAI, Player::Circle);

    while (window.isOpen())
    {
        game.ProcessEvent();
        game.Render();
        game.Update();
    }

    return 0;
}
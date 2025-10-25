#include <SFML/Graphics.hpp>
#include "Game.h"
#include "AI.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Tic Tac Toe");
    
    Game game(window, "KeepSinging-ao1K.ttf", GameMode::PlayerVsAI, Player::Circle); // Replace GameMode::PlayerVsAI with GameMode::PlayerVsPlayer for two player mode

    while (window.isOpen())
    {
        game.ProcessEvent();
        game.Render();
        game.Update();
    }

    return 0;
}
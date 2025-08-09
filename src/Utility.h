#pragma once
#include <SFML/Graphics.hpp>

void TextAlignCenter(sf::Text &text, sf::RenderWindow &window)
{
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin({textBounds.position.x + textBounds.size.x / 2.0f, textBounds.position.y + textBounds.size.y / 2.0f});
    text.setPosition({window.getSize().x / 2.0f, window.getSize().y / 2.0f});
}

void TextBackground(const sf::Color &color, sf::Text &text, sf::RenderWindow &window)
{
    if (text.getString().isEmpty())
        return;
        
    sf::RectangleShape textBackground;
    sf::FloatRect textBounds = text.getLocalBounds();
    textBackground.setSize(sf::Vector2f(textBounds.size.x + 20.f, textBounds.size.y + 20.f));
    textBackground.setFillColor(color); // Semi-transparent blue background
    textBackground.setOrigin(textBackground.getSize() / 2.0f);
    textBackground.setPosition(text.getPosition());

    window.draw(textBackground);
}
#include "C_setting.h"

C_Settings::C_Settings()
{
    // font.loadFromFile("assets/font.ttf");

    // title.setFont(font);
    title.setString("SETTINGS - Press ESC to return");
    title.setCharacterSize(28);
    title.setPosition(100, 100);
    title.setFillColor(sf::Color::White);
}

void C_Settings::processEvents(sf::RenderWindow& window, const sf::Event& event)
{
    // ESC géré dans C_Game
}

void C_Settings::update()
{
}

void C_Settings::draw(sf::RenderWindow& window)
{
    window.draw(title);
}

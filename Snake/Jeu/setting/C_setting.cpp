#include "C_setting.h"
#include <iostream>

C_Settings::C_Settings(sf::Vector2f position, sf::Vector2f size, const std::string& text)
{
    m_shape.setPosition(position);
    m_shape.setSize(size);
    m_shape.setFillColor(sf::Color(220, 120, 60));

    // if (!m_font.loadFromFile("assets/font.ttf"))
    //     std::cout << "Erreur police\n";

    m_text.setFont(m_font);
    m_text.setString(text);
    m_text.setCharacterSize(24);
    m_text.setFillColor(sf::Color::White);
    m_text.setPosition(position.x + 20, position.y + 10);
}

bool C_Settings::isClicked(const sf::RenderWindow& window, const sf::Event& event) const
{
    if (event.type == sf::Event::MouseButtonPressed)
    {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        if (m_shape.getGlobalBounds().contains(mousePos.x, mousePos.y))
            return true;
    }
    return false;
}

void C_Settings::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(m_shape, states);
    target.draw(m_text, states);
}

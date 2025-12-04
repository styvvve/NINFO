#ifndef C_STARTGAME_H
#define C_STARTGAME_H

#include <SFML/Graphics.hpp>
#include <string>

class C_StartGame : public sf::Drawable
{
public:
    C_StartGame(sf::Vector2f position, sf::Vector2f size, const std::string& text);

    bool isClicked(const sf::RenderWindow& window, const sf::Event& event) const;

private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;

    sf::RectangleShape m_shape;
    sf::Font m_font;
    sf::Text m_text;
};

#endif

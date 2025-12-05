#ifndef C_PLAYGAME_H
#define C_PLAYGAME_H

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

class C_PlayGame
{
public:
    C_PlayGame();

    void processEvents(sf::RenderWindow& window, const sf::Event& event);
    void update();
    void draw(sf::RenderWindow& window);

private:
    sf::RectangleShape snakeHead;
    sf::Music deathSound;
};

#endif

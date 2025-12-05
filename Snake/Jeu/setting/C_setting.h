#ifndef C_SETTINGS_H
#define C_SETTINGS_H

#include <SFML/Graphics.hpp>

class C_Settings
{
public:
    C_Settings();

    void processEvents(sf::RenderWindow& window, const sf::Event& event);
    void update();
    void draw(sf::RenderWindow& window);

private:
    sf::Font font;
    sf::Text title;
};

#endif

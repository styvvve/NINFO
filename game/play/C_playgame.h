#ifndef C_PLAYGAME_H
#define C_PLAYGAME_H

#include "../Snake/Snake.h"
#include "map/C_map.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class C_PlayGame
{
public:
    C_PlayGame();

    void processEvents(sf::RenderWindow& window, const sf::Event& event);
    void update();
    void draw(sf::RenderWindow& window);

private:
    sf::RectangleShape snakeHead;

    //std::vector<std::string> tilePaths; // chemins des sprites

    //init d'un snake 
    Snake snake; 
    C_map map; // objet map
};

#endif

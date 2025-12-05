#include "C_playgame.h"

C_PlayGame::C_PlayGame(, int tileSize)
    : tilePaths({
        "assets/tile0.png",
        "assets/tile1.png",
        "assets/tile2.png"
      }),
      map(mapSize, 1, 0, tileSize, tilePaths) // size, difficulty, border, taille_tuile, tilePaths
{
    // Initialisation du serpent
    snakeHead.setSize({(float)tileSize, (float)tileSize});
    snakeHead.setFillColor(sf::Color::Green);
    snakeHead.setPosition(mapSize / 2 * tileSize, mapSize / 2 * tileSize);
}

void C_PlayGame::processEvents(sf::RenderWindow& window, const sf::Event& event)
{
    // ici plus tard : gérer déplacements du serpent
}

void C_PlayGame::update()
{
    // futur : logique du jeu
}

void C_PlayGame::draw(sf::RenderWindow& window)
{
    // Dessiner la map
    map.draw(window);

    // Dessiner le serpent
    window.draw(snake);
}

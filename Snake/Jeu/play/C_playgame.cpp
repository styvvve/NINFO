#include "C_playgame.h"

#include "../../Outils/Score/Score.hpp"

extern ScoreUI s_scoreUI;

C_PlayGame::C_PlayGame()
{
    snakeHead.setSize({20, 20});
    snakeHead.setPosition(400, 300);
    snakeHead.setFillColor(sf::Color::Green);

    initScoreUI();
}

void C_PlayGame::processEvents(sf::RenderWindow& window, const sf::Event& event)
{
    // plus tard : commandes du snake
}

void C_PlayGame::update()
{
    // futur : déplacement snake
}

void C_PlayGame::draw(sf::RenderWindow& window)
{
    window.draw(snakeHead);

    sf::Text scoreUI = s_scoreUI.UIText;
    window.draw(scoreUI);
}

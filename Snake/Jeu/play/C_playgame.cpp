#include "C_playgame.h"

#include "../../Outils/Score/Score.hpp"
#include "../../Outils/Timer/Timer.hpp"

extern ScoreUI s_scoreUI;
extern ScoreUI s_timerUI;

C_PlayGame::C_PlayGame()
{
    snakeHead.setSize({20, 20});
    snakeHead.setPosition(400, 300);
    snakeHead.setFillColor(sf::Color::Green);

    if (!deathSound.openFromFile("metal.ogg")) {
        exit(-1);
    }
    deathSound.setLoop(false);
    deathSound.setVolume(55.f); // 55 %

    initScoreUI();
    initTimerUI();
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
    sf::Text timerUI = s_timerUI.UIText;
    window.draw(timerUI);
}

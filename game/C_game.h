#ifndef C_GAME_H
#define C_GAME_H

#include <SFML/Graphics.hpp>
#include "play/C_startgame.h"
#include "setting/C_setting.h"

class C_Game
{
public:
    C_Game();
    void run();

private:
    void processEvents();
    void update();
    void render();

private:
    sf::RenderWindow m_window;
    sf::Texture m_backgroundTexture;
    sf::Sprite m_background;

    C_StartGame m_startGameButton;
    C_Settings m_settingsButton;

    bool m_isRunning;
};

#endif

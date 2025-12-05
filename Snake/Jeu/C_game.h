#ifndef C_GAME_H
#define C_GAME_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "play/C_playgame.h"
#include "setting/C_setting.h"

class C_Game
{
public:
    C_Game();
    void run();

private:
    void processEvents(sf::Music *);
    void update();
    void render();

    bool isClicked(const sf::Event& event, const sf::FloatRect& bounds) const;

    // --- états ---
    bool state_menu     = true;
    bool state_play     = false;
    bool state_settings = false;

    // --- fenetre ---
    sf::RenderWindow window;

    // --- menu ---
    sf::Texture backgroundTexture;
    sf::Sprite background;

    sf::RectangleShape btn_play;
    sf::RectangleShape btn_settings;

    sf::Font font;
    sf::Text text_play;
    sf::Text text_settings;

    // --- écrans ---
    C_PlayGame playGame;
    C_Settings settings;

    sf::Music menuMusic;
    sf::Music gameMusic;
};

#endif

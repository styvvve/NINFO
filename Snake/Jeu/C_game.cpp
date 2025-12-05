#include "C_game.h"
#include <iostream>

#include <SFML/Audio.hpp>

C_Game::C_Game()
    : window(sf::VideoMode(800, 600), "Snake - Menu"), playGame(window)
{
    if (!backgroundTexture.loadFromFile("Ressources/Images/background.jpg"))
    {
        std::cout << "Erreur : impossible de charger l'image\n";
    }
    background.setTexture(backgroundTexture);

    // Taille de la fenêtre
    sf::Vector2u winSize = window.getSize();

    // Taille de l'image (texture)
    sf::Vector2u texSize = backgroundTexture.getSize();

    // Adapter l'image à la fenêtre
    background.setScale(
        float(winSize.x) / texSize.x,
        float(winSize.y) / texSize.y);

    this->font.loadFromFile("Ressources/Polices/stocky.ttf");

    // --- play button ---
    btn_play.setSize({200, 50});
    btn_play.setPosition({300, 250});
    btn_play.setFillColor(sf::Color(0, 150, 0));

    text_play.setFont(this->font);
    text_play.setString("Play Game");
    text_play.setCharacterSize(24);
    text_play.setPosition(330, 260);

    // --- settings button ---
    btn_settings.setSize({200, 50});
    btn_settings.setPosition({300, 350});
    btn_settings.setFillColor(sf::Color(150, 150, 0));

    text_settings.setFont(this->font);
    text_settings.setString("Settings");
    text_settings.setCharacterSize(24);
    text_settings.setPosition(340, 360);
}

bool C_Game::isClicked(const sf::Event &event, const sf::FloatRect &bounds) const
{
    if (event.type == sf::Event::MouseButtonPressed)
    {
        sf::Vector2i mouse = sf::Mouse::getPosition(window);
        return bounds.contains(mouse.x, mouse.y);
    }
    return false;
}

void C_Game::run()
{
    // musique du menu principal
    
    if (!menuMusic.openFromFile("Ressources/Audio/Musiques/wii-party.ogg"))
    {
        exit(-1);
    }
    menuMusic.setLoop(true);
    menuMusic.setVolume(35.f); // 35 %
    menuMusic.play();

    if (!gameMusic.openFromFile("Ressources/Audio/Musiques/milky-ways.ogg"))
    {
        exit(-1);
    }
    gameMusic.setLoop(true);
    gameMusic.setVolume(35.f); // 35 %

    // boucle principale
    while (window.isOpen())
    {
        processEvents(&menuMusic);
        update();
        render();
    }
}

void C_Game::processEvents(sf::Music *menuMusic)
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            menuMusic->stop();
            window.close();
        }

        if (state_menu)
        {
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                menuMusic->stop();
                window.close();
            }
            if (isClicked(event, btn_play.getGlobalBounds()))
            {
                state_menu = false;
                state_play = true;
                menuMusic->stop();
                gameMusic.play();

            }

            if (isClicked(event, btn_settings.getGlobalBounds()))
            {
                state_menu = false;
                state_settings = true;
                menuMusic->stop();
            }
        }
        else if (state_play)
        {
            playGame.processEvents(window, event);

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                state_play = false;
                state_menu = true;
            }
        }
        else if (state_settings)
        {
            settings.processEvents(window, event);

            // Retour menu si ESC
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                state_settings = false;
                state_menu = true;
            }
        }
    }
}

void C_Game::update()
{
    if (state_play)
        if(playGame.update())
            {
                menuMusic.play();
                gameMusic.stop();
                state_play = false;
                state_menu = true;
            }
    else if (state_settings)
        settings.update();
}

void C_Game::render()
{
    window.clear();

    if (state_menu)
    {
        window.draw(background);
        window.draw(btn_play);
        window.draw(text_play);
        window.draw(btn_settings);
        window.draw(text_settings);
    }
    else if (state_play)
    {
        playGame.draw(window);
    }
    else if (state_settings)
    {
        settings.draw(window);
    }

    window.display();
}

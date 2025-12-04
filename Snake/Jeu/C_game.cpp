#include "C_game.h"
#include <iostream>

C_Game::C_Game()
    : m_window(sf::VideoMode(800, 600), "Snake Menu"),
      m_startGameButton({300, 250}, {200, 50}, "Start Game"),
      m_settingsButton({300, 350}, {200, 50}, "Settings"),
      m_isRunning(true)
{
    if (!m_backgroundTexture.loadFromFile("assets/background.png"))
        std::cout << "Erreur chargement background\n";

    m_background.setTexture(m_backgroundTexture);
}

void C_Game::run()
{
    while (m_window.isOpen())
    {
        processEvents();
        update();
        render();
    }
}

void C_Game::processEvents()
{
    sf::Event event;
    while (m_window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            m_window.close();

        if (m_startGameButton.isClicked(m_window, event))
            std::cout << "Start Game Clicked !\n";

        if (m_settingsButton.isClicked(m_window, event))
            std::cout << "Settings Clicked !\n";
    }
}

void C_Game::update()
{
}

void C_Game::render()
{
    m_window.clear();
    m_window.draw(m_background);
    m_window.draw(m_startGameButton);
    m_window.draw(m_settingsButton);
    m_window.display();
}

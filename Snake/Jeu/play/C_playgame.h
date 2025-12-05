#ifndef C_PLAYGAME_H
#define C_PLAYGAME_H

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <stdio.h>
#include <random>
#include <math.h>
#include <chrono>
#include <thread>
#include <iostream>

class C_PlayGame
{
public:
    C_PlayGame(sf::RenderWindow &window);

    void processEvents(sf::RenderWindow &window, const sf::Event &event);
    bool update();
    void draw(sf::RenderWindow &window);
    int genNumber(int min, int max);

private:
    float scale;

    float tailleCase;
    float vitesse;
    float rayon;

    float randPosX;
    float randPosY;

    // Création du serpent
    std::vector<sf::CircleShape> snake;

    // Création du fruit
    sf::CircleShape fruit;
    sf::Vector2u windowSize;

    sf::Vector2f direction;
    sf::Texture backgroundTexture;
    sf::Sprite background;

    sf::RectangleShape snakeHead;
    sf::Music deathSound;
};

#endif

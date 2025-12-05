#include "C_playgame.h"

#include <SFML/Graphics.hpp>
#include <stdio.h>
#include <random>
#include <math.h>
#include <chrono>
#include <thread>
#include <iostream>

#include "../../Outils/Score/Score.hpp"
#include "../../Outils/Timer/Timer.hpp"
#include "../../Outils/Random/Random.hpp"

static std::random_device rd;

extern ScoreUI s_scoreUI;
extern ScoreUI s_timerUI;

static int scoreMult = 1;

int C_PlayGame::genNumber(int min, int max)
{
    std::uniform_int_distribution<> distrib(min, max);
    std::mt19937 generator(rd());

    return distrib(generator);
}

C_PlayGame::C_PlayGame(sf::RenderWindow &window)
{
    windowSize = window.getSize();
    snakeHead.setSize({20, 20});
    snakeHead.setPosition(400, 300);
    snakeHead.setFillColor(sf::Color::Green);

    if (!deathSound.openFromFile("Ressources/Audio/Sons/metal.ogg"))
    {
        exit(-1);
    }
    deathSound.setLoop(false);
    deathSound.setVolume(55.f); // 55 %

    initScoreUI();
    initTimerUI();

    this->backgroundTexture.loadFromFile("Ressources/Images/Grille.jpg");
    this->background.setTexture(this->backgroundTexture);
    float scale = (float)window.getSize().x / this->backgroundTexture.getSize().x;
    this->background.setScale(scale, scale);

    this->tailleCase = windowSize.x / 20;
    this->vitesse = tailleCase;
    this->rayon = tailleCase / 2;

    this->randPosX = genNumber(0, 19);
    this->randPosY = genNumber(0, 14);

    sf::Vector2f direction(0.f, 0.f);

    this->snake.push_back(sf::CircleShape(this->rayon));
    this->snake[0].setFillColor(sf::Color(0, 100, 0));
    this->snake[0].setPosition(this->tailleCase / 2 + this->tailleCase * 9, this->tailleCase / 2 + this->tailleCase * 5);
    this->snake[0].setOrigin(this->rayon, this->rayon);

    this->fruit.setRadius(this->rayon);
    this->fruit.setFillColor(sf::Color::Red);
    this->fruit.setPosition(this->tailleCase/2 + (this->randPosX *tailleCase) , this->tailleCase/2 + (this->randPosY *tailleCase));
    this->fruit.setOrigin(this->rayon / 2, this->rayon / 2);
    bool is_finish = false;
}

void C_PlayGame::processEvents(sf::RenderWindow &window, const sf::Event &event)
{
    if (event.type == sf::Event::Closed)
        window.close();

    if (event.type == sf::Event::KeyPressed)
    {
        // Fermeture de la fenêtre
        if (event.key.code == sf::Keyboard::Escape)
            window.close();

        // Gestion des touches de déplacement
        if ((event.key.code == sf::Keyboard::Z || event.key.code == sf::Keyboard::Up) && !(direction.y > 0))
        {
            direction.x = 0.f;
            direction.y = -vitesse;
        }

        else if ((event.key.code == sf::Keyboard::S || event.key.code == sf::Keyboard::Down) && !(direction.y < 0))
        {
            direction.x = 0.f;
            direction.y = vitesse;
        }

        else if ((event.key.code == sf::Keyboard::Q || event.key.code == sf::Keyboard::Left) && !(direction.x > 0))
        {
            direction.x = -vitesse;
            direction.y = 0.f;
        }

        else if ((event.key.code == sf::Keyboard::D || event.key.code == sf::Keyboard::Right) && !(direction.x < 0))
        {

            direction.x = vitesse;
            direction.y = 0.f;
        }
    }
}

bool C_PlayGame::update()
{
    sf::FloatRect snakeBorder = snake[0].getGlobalBounds();
    float snakeTop = snakeBorder.top;
    float snakeBottom = snakeBorder.top + snakeBorder.height;
    float snakeLeft = snakeBorder.left;
    float snakeRight = snakeBorder.left - snakeBorder.width;

    // Définition des bords du fruit
    sf::FloatRect fruitBorder = fruit.getGlobalBounds();
    float fruitTop = fruitBorder.top;
    float fruitBottom = fruitBorder.top + fruitBorder.height;
    float fruitLeft = fruitBorder.left;
    float fruitRight = fruitBorder.left - fruitBorder.width;

    // Génération de position x et y aléatoires
    randPosX = genNumber(0 + (rayon / 2), windowSize.x - (rayon / 2));
    randPosY = genNumber(0 + (rayon / 2), windowSize.y - (rayon / 2));
    sf::Vector2f previous = snake[0].getPosition();

    snake[0].move(direction);

    // puis chaque segment prend l'ancienne position du segment précédent
    for (int i = 1; i < snake.size(); i++)
    {
        sf::Vector2f temp = snake[i].getPosition(); // on sauvegarde sa position actuelle
        snake[i].setPosition(previous);             // on place ce segment à l'ancienne position du précédent
        previous = temp;                            // on met à jour "previous" pour le prochain segment
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Collisions avec le bord de l'écran
    if (snakeTop < 0.f || snakeLeft < 0.f || snakeBottom > windowSize.y || snakeRight > windowSize.x)
    {
        int r = randomNumber(2);
        if (r == 0)
        {
            if (!deathSound.openFromFile("Ressources/Audio/Sons/metal.ogg"))
            {
                return -1;
            }
        }
        else if (r == 1)
        {
            if (!deathSound.openFromFile("Ressources/Audio/Sons/oof.ogg"))
            {
                return -1;
            }
        }
        else if (r == 2)
        {
            if (!deathSound.openFromFile("Ressources/Audio/Sons/mario.ogg"))
            {
                return -1;
            }
        }
        deathSound.setLoop(false);
        deathSound.setVolume(100.f);
        deathSound.play();

        scoreMult = 1;

        sf::CircleShape get = snake[0];

        snake.clear();
        snake.push_back(get);
        this->snake[0].setPosition(this->tailleCase / 2 + this->tailleCase * 9, this->tailleCase / 2 + this->tailleCase * 5);

        direction.x = 0.f;
        direction.y = 0.f;
        return true;
    }

    // Collisions avec le fruit (collision si dist cercle1 et cercle2 < rayon(cercle1) + rayon(cercle2) )
    sf::Vector2f posSnake = snake[0].getPosition();
    sf::Vector2f posFruit = fruit.getPosition();

    float distX = posFruit.x - posSnake.x;
    float distY = posFruit.y - posSnake.y;
    float dist = sqrt((distX * distX) + (distY * distY));

    if (dist < rayon * 2)
    {
        addScore(20 * scoreMult);
        
        fruit.setPosition(this->tailleCase/2 + (this->randPosX *tailleCase) , this->tailleCase/2 + (this->randPosY *tailleCase));
        snake.push_back(sf::CircleShape(rayon));

        snake[snake.size() - 1].setFillColor(sf::Color::Green);
        snake[snake.size() - 1].setOrigin(rayon, rayon);
        snake[snake.size() - 1].setPosition({snake[snake.size() - 2].getPosition().x - direction.x, snake[snake.size() - 2].getPosition().y - direction.y});
    }

    for (int i = 1; i < snake.size(); i++)
    {
        if (snake[0].getPosition().x == snake[i].getPosition().x && snake[0].getPosition().y == snake[i].getPosition().y)
        {
            int r = randomNumber(2);
            if (r == 0)
            {
                if (!deathSound.openFromFile("Ressources/Audio/Sons/metal.ogg"))
                {
                    return -1;
                }
            }
            else if (r == 1)
            {
                if (!deathSound.openFromFile("Ressources/Audio/Sons/oof.ogg"))
                {
                    return -1;
                }
            }
            else if (r == 2)
            {
                if (!deathSound.openFromFile("Ressources/Audio/Sons/mario.ogg"))
                {
                    return -1;
                }
            }
            deathSound.setLoop(false);
            deathSound.setVolume(100.f);
            deathSound.play();

            scoreMult = 1;

            sf::CircleShape get = snake[0];

            snake.clear();
            snake.push_back(get);
            this->snake[0].setPosition(this->tailleCase / 2 + this->tailleCase * 9, this->tailleCase / 2 + this->tailleCase * 5);
            return true;
        }
    }
    return false;
}

void C_PlayGame::draw(sf::RenderWindow &window)
{
    window.draw(background);

    sf::Text scoreUI = s_scoreUI.UIText;
    window.draw(scoreUI);
    sf::Text timerUI = s_timerUI.UIText;
    window.draw(timerUI);

    for (int i = 0; i < snake.size(); i++)
        window.draw(snake[i]);
    window.draw(fruit);
}

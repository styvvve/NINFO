#include <SFML/Graphics.hpp>
#include <stdio.h>
#include <random>
#include <math.h>
#include <chrono>
#include <thread>
#include <iostream>

static std::random_device rd;
static std::mt19937 generator(rd());

int genNumber(int min, int max)
{
    std::uniform_int_distribution<> distrib(min, max);
    return distrib(generator);
}

int main()
{
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Test SFML - WSL", sf::Style::Fullscreen);
    sf::Vector2u windowSize = window.getSize();

    // Gestion du background
    sf::Texture backgroundTexture;
    sf::Sprite background;

    backgroundTexture.loadFromFile("Grille.jpg");
    background.setTexture(backgroundTexture);
    float scale = (float)windowSize.x / backgroundTexture.getSize().x;
    background.setScale(scale, scale);

    const float tailleCase = windowSize.x / 20;
    const float vitesse = tailleCase;
    const float rayon = tailleCase / 2;

    float randPosX = genNumber(0 + (rayon / 2), windowSize.x - (rayon / 2));
    float randPosY = genNumber(0 + (rayon / 2), windowSize.y - (rayon / 2));

    sf::Vector2f direction(0.f, 0.f);

    // Création du serpent
    std::vector<sf::CircleShape> snake;
    snake.push_back(sf::CircleShape(rayon));
    snake[0].setFillColor(sf::Color(0, 100, 0));
    snake[0].setPosition(tailleCase / 2 + tailleCase * 9, tailleCase / 2 + tailleCase * 5);
    snake[0].setOrigin(rayon, rayon);

    // Création du fruit
    sf::CircleShape fruit(rayon);
    fruit.setFillColor(sf::Color::Red);
    fruit.setPosition(randPosX, randPosY);
    fruit.setOrigin(rayon / 2, rayon / 2);
    bool is_finish = false;

    while (!is_finish)
    {
        // Définition des bords du serpent
        // sf::FloatRect snakeBorder = snake[0].getGlobalBounds();
        // float snakeTop = snakeBorder.top;
        // float snakeBottom = snakeBorder.top + snakeBorder.height;
        // float snakeLeft = snakeBorder.left;
        // float snakeRight  = snakeBorder.left - snakeBorder.width;

        // // Définition des bords du fruit
        // sf::FloatRect fruitBorder = fruit.getGlobalBounds();
        // float fruitTop = fruitBorder.top;
        // float fruitBottom = fruitBorder.top + fruitBorder.height;
        // float fruitLeft = fruitBorder.left;
        // float fruitRight  = fruitBorder.left - fruitBorder.width;

        // // Génération de position x et y aléatoires
        // randPosX = genNumber(0 + (rayon/2), windowSize.x - (rayon/2));
        // randPosY = genNumber(0 + (rayon/2), windowSize.y - (rayon/2));

        sf::Event event;
        while (window.pollEvent(event))
        {
            // if (event.type == sf::Event::Closed)
            //     window.close();

            // if (event.type == sf::Event::KeyPressed){
            //     // Fermeture de la fenêtre
            //     if (event.key.code == sf::Keyboard::Escape)
            //         window.close();

            //     // Gestion des touches de déplacement
            //     if ((event.key.code == sf::Keyboard::Z || event.key.code == sf::Keyboard::Up) && !(direction.y > 0)){
            //         direction.x = 0.f;
            //         direction.y = -vitesse;
            //     }

            //     else if ((event.key.code == sf::Keyboard::S || event.key.code == sf::Keyboard::Down) && !(direction.y < 0)){
            //         direction.x = 0.f;
            //         direction.y = vitesse;
            //     }

            //     else if ((event.key.code == sf::Keyboard::Q || event.key.code == sf::Keyboard::Left) && !(direction.x > 0)){
            //         direction.x = -vitesse;
            //         direction.y = 0.f;
            //     }

            //     else if ((event.key.code == sf::Keyboard::D || event.key.code == sf::Keyboard::Right) && !(direction.x < 0)){

            //         direction.x = vitesse;
            //         direction.y = 0.f;
            //     }
            // }
        }

        sf::Vector2f previous = snake[0].getPosition();

        // on déplace la tête
        // snake[0].move(direction);

        // // puis chaque segment prend l'ancienne position du segment précédent
        // for (int i = 1; i < snake.size(); i++)
        // {
        //     sf::Vector2f temp = snake[i].getPosition(); // on sauvegarde sa position actuelle
        //     snake[i].setPosition(previous);             // on place ce segment à l'ancienne position du précédent
        //     previous = temp;                            // on met à jour "previous" pour le prochain segment
        // }
        //         std::this_thread::sleep_for(std::chrono::milliseconds(100));

        //         // Collisions avec le bord de l'écran
        //         if (snakeTop < 0.f || snakeLeft < 0.f || snakeBottom > windowSize.y || snakeRight > windowSize.x){
        //             is_finish = true;
        //         }

        //         // Collisions avec le fruit (collision si dist cercle1 et cercle2 < rayon(cercle1) + rayon(cercle2) )
        //         sf::Vector2f posSnake = snake[0].getPosition();
        //         sf::Vector2f posFruit = fruit.getPosition();

        //         float distX = posFruit.x - posSnake.x;
        //         float distY = posFruit.y - posSnake.y;
        //         float dist = sqrt((distX*distX) + (distY*distY));

        //         if (dist < rayon*2){
        //             fruit.setPosition(randPosX, randPosY);
        //             snake.push_back(sf::CircleShape(rayon));

        //             snake[snake.size()-1].setFillColor(sf::Color::Green);
        //             snake[snake.size()-1].setOrigin(rayon, rayon);
        //             snake[snake.size()-1].setPosition({snake[snake.size()-2].getPosition().x -  direction.x, snake[snake.size()-2].getPosition().y -  direction.y});

        //         }

        //          for(int i =1; i< snake.size();i++){
        //             if (snake[0].getPosition().x  == snake[i].getPosition().x &&snake[0].getPosition().y  == snake[i].getPosition().y ) {

        //                 return 0;
        //             }
        //         }
        // window.clear();
        // window.draw(background);
        // for(int i =0; i< snake.size();i++)
        // window.draw(snake[i]);
        // window.draw(fruit);
        // window.display();
    }

    sf::Font font;
    if (!font.loadFromFile("font.ttf"))
    {
        std::cout << "Erreur : impossible de charger la police !" << std::endl;
        return -1;
    }

    // Création du texte (font, string, etc.)
    sf::Text text;
    text.setFont(font);
    text.setString("Vous avez perdu !");
    text.setCharacterSize(40);
    text.setFillColor(sf::Color::White);

    // 1. Récupérer la taille du texte
    sf::FloatRect bounds = text.getLocalBounds();

    // 2. Changer l'origine pour que le centre soit (0,0)
    text.setOrigin(bounds.left + bounds.width / 2.0f,
                   bounds.top + bounds.height / 2.0f);

    // 3. Placer au centre de la fenêtre
    text.setPosition(window.getSize().x / 2.0f,
                     window.getSize().y / 2.0f);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                // Fermeture de la fenêtre
                if (event.key.code == sf::Keyboard::Escape)
                {
                    window.close();
                }
            }

            window.clear();
            window.draw(text);

            window.display();
        }
    }
    return 0;
}
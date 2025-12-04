/* -- Fichier de démo pour utiliser la plupart des éléments de SFML 2.6.2. --
!! NE PAS INCLURE DANS LE RENDU FINAL !!
*/

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

int main()
{
    // --- Fenêtre ---
    sf::VideoMode fullscreenMode = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(fullscreenMode, "Snake Main Window", sf::Style::Fullscreen);

    window.setFramerateLimit(60);

    // --- Texture + Sprite ---
    sf::Texture texture;
    if (!texture.loadFromFile("cherry.png")) {
        return -1;
    }

    sf::Sprite sprite(texture);
    sprite.setPosition(100.f, 100.f);

    // --- Police + Texte ---
    sf::Font font;
    if (!font.loadFromFile("stocky.ttf")) {
        return -1;
    }

    sf::Text textScore("Score\t56 220", font, 36);
    textScore.setFillColor(sf::Color::White);
    textScore.setPosition(20.f, 20.f);

    sf::Text textTimer("Timer\t3:35", font, 36);
    textTimer.setFillColor(sf::Color::White);
    textTimer.setPosition(20.f, 50.f);

    // --- Musique ---
    sf::Music music;
    if (!music.openFromFile("milky-ways.ogg")) {
        return -1;
    }
    music.setLoop(true);
    music.setVolume(35.f); // 35 %
    music.play();

    // --- Boucle principale ---
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // --- Input clavier simple ---
        const float speed = 200.f;
        float dt = 1.f / 60.f;  // fixe (si tu veux un deltaTime dynamique on peut le faire)

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            sprite.move(-speed * dt, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            sprite.move(speed * dt, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            sprite.move(0, -speed * dt);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            sprite.move(0, speed * dt);

        // --- Rendu ---
        window.clear(sf::Color::Black);

        window.draw(sprite);
        window.draw(textScore);
        window.draw(textTimer);

        window.display();
    }

    return 0;
}

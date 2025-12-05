#include "C_map.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

C_map::C_map(int size, int difficulty, int border, int taille_tuile, const std::vector<std::string>& tilePaths)
    : m_size(size), m_difficulty(difficulty), m_border(border), m_taille_tuile(taille_tuile)
{
    table = new int[m_size * m_size];
    clear();

    m_tileCount = tilePaths.size();

    textures.resize(m_tileCount);
    sprites.resize(m_tileCount);

    for (int i = 0; i < m_tileCount; ++i) {
        if (!textures[i].loadFromFile(tilePaths[i])) {
            std::cout << "Erreur chargement " << tilePaths[i] << "\n";
        }
        sprites[i].setTexture(textures[i]);
        // Optionnel : scale pour que chaque sprite corresponde à taille_tuile
        sf::Vector2u texSize = textures[i].getSize();
        sprites[i].setScale(
            (float)m_taille_tuile / texSize.x,
            (float)m_taille_tuile / texSize.y
        );
    }

    std::srand(static_cast<unsigned int>(std::time(nullptr))); // seed pour random
}

// retourne la valeur d'une case
int C_map::get_case_value(int x, int y) const {
    if (x < 0 || x >= m_size || y < 0 || y >= m_size)
        return -1;
    return table[y * m_size + x];
}

// définit la valeur d'une case
void C_map::set_case_value(int x, int y, int value) {
    if (x < 0 || x >= m_size || y < 0 || y >= m_size)
        return;
    if (value < 0 || value >= m_tileCount)
        return;
    table[y * m_size + x] = value;
}

// efface la map
void C_map::clear() {
    for (int i = 0; i < m_size * m_size; ++i) table[i] = 0;
}

// remplit aléatoirement la map
void C_map::randomize() {
    for (int i = 0; i < m_size * m_size; ++i) {
        table[i] = std::rand() % m_tileCount;
    }
}

// retourne le sprite correspondant à la valeur d'une case
sf::Sprite& C_map::getSpriteForValue(int value) {
    if (value < 0 || value >= m_tileCount) return sprites[0];
    return sprites[value];
}

// dessine la map
void C_map::draw(sf::RenderWindow& window) {
    for (int y = 0; y < m_size; ++y) {
        for (int x = 0; x < m_size; ++x) {
            int value = get_case_value(x, y);
            sf::Sprite& sprite = getSpriteForValue(value);
            sprite.setPosition(x * m_taille_tuile + m_border,
                               y * m_taille_tuile + m_border);
            window.draw(sprite);
        }
    }
}

C_map::~C_map() {
    delete[] table;
}

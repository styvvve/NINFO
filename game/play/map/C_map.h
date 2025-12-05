#ifndef C_MAP_H
#define C_MAP_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class C_map {
public:
    // Constructor
    C_map(int size, int difficulty, int border, int taille_tuile, const std::vector<std::string>& tilePaths);

    // Accès aux cases
    int get_case_value(int x, int y) const;
    void set_case_value(int x, int y, int value);

    // Mise à jour de la map
    void clear(); // remplie la map de 0
    void randomize(); // remplit la map aléatoirement selon nb de tuiles

    // Dessin
    void draw(sf::RenderWindow& window);

    // Utilitaires
    int getSize() const { return m_size; }
    int getTileCount() const { return m_tileCount; }

    ~C_map();

private:
    int* table;        // tableau 1D représentant la grille 2D
    int m_size;        // taille de la grille (m_size x m_size)
    int m_difficulty;  // niveau de difficulté (pour futur usage)
    int m_border;      // marge autour de la grille
    int m_taille_tuile;// taille d’une tuile en pixels

    int m_tileCount;   // nombre de types de tuiles
    std::vector<sf::Texture> textures; // textures pour chaque type de tuile
    std::vector<sf::Sprite> sprites;   // sprites correspondants

    // méthodes internes
    sf::Sprite& getSpriteForValue(int value);
};

#endif

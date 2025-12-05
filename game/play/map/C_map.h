#ifndef C_MAP_H
#define C_MAP_H
class C_map {
    public:
    
    C_map(int size, int difficulty,int border);

    void draw(sf::RenderWindow& window);
    private:
    int m_size;
    int m_difficulty;
    int border;
}

#endif
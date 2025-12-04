#ifndef C_MAP_H
#define C_MAP_H
class C_map : public sf::Drawable{
    public:
    
    C_map();

    private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
    
}

#endif
//
// Created by NGUELE Steve  on 04/12/2025.
//

#ifndef SNAKE_H
#define SNAKE_H

#include <deque>
#include "segment.h"
#include "Direction.h"
#include <SFML/Graphics.hpp>

class Snake {
public:
    Snake(); //constructeur

    ~Snake(); //destructeur

    void move(); //logique pour bouger

    int getLength() const;

    void eat() const;



    private:
      std::deque<Segment> m_body;
      enum Direction direction;
};



#endif //SNAKE_H

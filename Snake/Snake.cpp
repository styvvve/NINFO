//
// Created by NGUELE Steve  on 04/12/2025.
//

#include "Snake.h"


Snake::Snake() {
    //initialisation du serpent avec une taille de 2
    for (int i = 0; i < 2; i++) {
      m_body.push_front(Segment());
    }
    direction = UP;
}

Snake::~Snake() {
  m_body.clear();
}
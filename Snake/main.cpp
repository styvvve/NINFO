#include "Jeu/C_game.h"

#include "Outils/Random/Random.hpp"

int main()
{
    initRandom();
    
    C_Game game;
    game.run();
    return 0;
}

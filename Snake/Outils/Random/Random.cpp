#include "Random.hpp"

#include <time.h>
#include <stdlib.h>

void initRandom()
{
	srand(time(NULL));
}

/**
 * @brief Entre min et max inclus
 * 
 * @param min 
 * @param max 
 * @return int 
 */
int randomNumber(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

/**
 * @brief Entre 0 et max inclus
 * 
 * @param max 
 * @return int 
 */
int randomNumber(int max)
{
    return rand() % (max + 1);
}
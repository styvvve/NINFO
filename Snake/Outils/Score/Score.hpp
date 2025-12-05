#ifndef SCORE_H_256
#define SCORE_H_256

#include <SFML/Graphics.hpp>

#include <cassert>
#include <string>

/* UI entièrement personnalisable */
typedef struct 
{
	float posX, posY;
	sf::Font font;
	std::string displayText;
} ScoreUIConfig;

typedef struct
{
	ScoreUIConfig config;
	sf::Text UIText;
} ScoreUI;

void initScoreUI();
void addScore(int points);

static void updateScoreUI();

#endif
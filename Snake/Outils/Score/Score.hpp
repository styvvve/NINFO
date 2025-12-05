#ifndef SCORE_H_256
#define SCORE_H_256

#include <SFML/Graphics.hpp>

#include <cassert>
#include <string>

static const int MIN_SCORE = 0;
static const int MAX_SCORE = 999999999;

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

static ScoreUI s_scoreUI;
static int s_score;

void initScoreUI();
void addScore(int points);

static void updateScoreUI();

#endif
#ifndef TIMER_H_256
#define TIMER_H_256

#include <SFML/Graphics.hpp>

#include <cassert>
#include <string>

/* UI entièrement personnalisable */
typedef struct 
{
	float posX, posY;
	sf::Font font;
	std::string displayText;
} TimerUIConfig;

typedef struct
{
	TimerUIConfig config;
	sf::Text UIText;
} TimerUI;

void initTimerUI();
void incrementTimer();

static void updateTimerUI();

#endif
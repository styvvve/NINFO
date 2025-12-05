#include "Timer.hpp"

#include <cassert>
#include <string>
#include <iomanip>
#include <sstream>

TimerUI s_timerUI;
static int s_seconds;

std::string asReadableString(int totalSeconds)
{
	assert(totalSeconds >= 0);
	assert(totalSeconds <= 99 * 60 + 59);

	int minutes = totalSeconds / 60;
	int seconds = totalSeconds % 60;

	std::ostringstream oss;
	oss << std::setw(2) << std::setfill('0') << minutes
		<< ":"
		<< std::setw(2) << std::setfill('0') << seconds;

	return oss.str();
}

void incrementTimer()
{
	assert(s_seconds < 99 * 60 + 59);

	s_seconds++;
	updateTimerUI();
}

static void updateTimerUI()
{
	std::string display = std::string(s_timerUI.config.displayText + "    " + asReadableString(s_seconds));

	/* Champ TXT de l'UI */
	s_timerUI.UIText = sf::Text(display, s_timerUI.config.font, 36);
	s_timerUI.UIText.setFillColor(sf::Color::White);
	s_timerUI.UIText.setPosition(s_timerUI.config.posX, s_timerUI.config.posY);
}

void initTimerUI()
{
	/* Config de l'UI */
	s_timerUI.config.displayText = "Timer";
	s_timerUI.config.posX = 20.f;
	s_timerUI.config.posY = 60.f;
	if (!s_timerUI.config.font.loadFromFile("Ressources/Polices/stocky.ttf"))
	{
		exit(-1);
	}

	/* Timer */
	s_seconds = 121;

	updateTimerUI();
}
#include "Score.hpp"

#include <cassert>

static const int MIN_SCORE = 0;
static const int MAX_SCORE = 999999999;

ScoreUI s_scoreUI;
static int s_score;

void addScore(int points)
{
	assert(points > 0);
	assert(points + s_score <= MAX_SCORE);

	s_score += points;
	updateScoreUI();
}

static std::string asReadableString(int value)
{
	std::string s = std::to_string(value);
	std::string out;

	int count = 0;
	for (int i = s.size() - 1; i >= 0; --i)
	{
		out.push_back(s[i]);
		if (++count == 3 && i != 0)
		{
			out.push_back(' ');
			count = 0;
		}
	}
	std::reverse(out.begin(), out.end());
	return out;
}

static void updateScoreUI()
{
	std::string display = std::string(s_scoreUI.config.displayText + "    " + asReadableString(s_score));

	/* Champ TXT de l'UI */
	s_scoreUI.UIText = sf::Text(display, s_scoreUI.config.font, 36);
	s_scoreUI.UIText.setFillColor(sf::Color::Black);
	s_scoreUI.UIText.setPosition(s_scoreUI.config.posX, s_scoreUI.config.posY);
}

void initScoreUI()
{
	/* Config de l'UI */
	s_scoreUI.config.displayText = "Score";
	s_scoreUI.config.posX = 20.f;
	s_scoreUI.config.posY = 20.f;
	if (!s_scoreUI.config.font.loadFromFile("Ressources/Polices/stocky.ttf"))
	{
		exit(-1);
	}

	/* Score */
	s_score = 0;

	updateScoreUI();
}
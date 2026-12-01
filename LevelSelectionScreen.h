#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "CampaignSave.h"
using namespace sf;
using namespace std;

class LevelSelectionScreen
{
private:
	Texture background, button, lockIcon, starIcon;
	Font font;
	bool fontLoaded;
	int selectedAct, selected, hovered, request;
	string message;
	CampaignSave* progress;
	FloatRect actBounds(int act) const;
	FloatRect tileBounds(int slot) const;
	int levelAtSlot(int slot) const;
	void activate(int index);
	void image(RenderWindow& window, const Texture& texture, Vector2f position, Vector2f size, Color tint = Color::White);
	void fittedText(RenderWindow& window, const string& value, unsigned size, Vector2f position, Color color, float maxWidth, bool centered = false);
	void highlight(RenderWindow& window, FloatRect bounds, Color color);
	void updateHover(Vector2f point);
public:
	LevelSelectionScreen();
	void setProgress(CampaignSave* save);
	void handleEvent(const Event& event, RenderWindow& window);
	void draw(RenderWindow& window);
	int takeRequest();
	void showMessage(const string& value);
};

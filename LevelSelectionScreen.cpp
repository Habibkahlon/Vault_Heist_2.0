#include "LevelSelectionScreen.h"
#include "CampaignLevels.h"
#include "NumberToString.h"

LevelSelectionScreen::LevelSelectionScreen()
{
	background.loadFromFile("assets/images/level_selection/campaign_background.png");
	button.loadFromFile("assets/images/level_selection/button.png");
	lockIcon.loadFromFile("assets/images/level_selection/lock.png");
	starIcon.loadFromFile("assets/images/level_selection/star.png");
	fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");
	if (!fontLoaded)
	{
		fontLoaded = font.openFromFile("assets/fonts/corbel.ttf");
	}
	selectedAct = 0;
	selected = 0;
	hovered = -1;
	request = -1;
	progress = NULL;
}

void LevelSelectionScreen::setProgress(CampaignSave* save)
{
	progress = save;
}

void LevelSelectionScreen::showMessage(const string& value)
{
	message = value;
}

void LevelSelectionScreen::image(RenderWindow& window, const Texture& texture, Vector2f position, Vector2f size, Color tint)
{
	if (texture.getSize().x == 0 || texture.getSize().y == 0)
	{
		return;
	}

	Sprite sprite(texture);
	sprite.setPosition(position);
	sprite.setScale({ size.x / texture.getSize().x, size.y / texture.getSize().y });
	sprite.setColor(tint);
	window.draw(sprite);
}

void LevelSelectionScreen::fittedText(RenderWindow& window, const string& value, unsigned size, Vector2f position, Color color, float maxWidth, bool centered)
{
	if (!fontLoaded)
	{
		return;
	}

	Text label(font, value, size);
	label.setFillColor(color);
	label.setOutlineColor(Color(22, 8, 35));
	label.setOutlineThickness(0.6f);

	FloatRect bounds = label.getLocalBounds();
	float scale = 1.0f;

	if (bounds.size.x > maxWidth && bounds.size.x > 0.0f)
	{
		scale = maxWidth / bounds.size.x;
	}

	label.setScale({ scale, scale });

	if (centered)
	{
		label.setOrigin({
			bounds.position.x + bounds.size.x / 2.0f,
			bounds.position.y + bounds.size.y / 2.0f
			});
	}

	label.setPosition(position);
	window.draw(label);
}

// Coordinates are measured from the supplied artwork and scaled to 1600 x 900.
FloatRect LevelSelectionScreen::actBounds(int act) const
{
	return FloatRect({144.0f, 190.0f + 102.0f * act}, {315.0f, 84.0f});
}

FloatRect LevelSelectionScreen::tileBounds(int slot) const
{
	if (slot < 2)
	{
		return FloatRect({537.0f + 302.0f * slot, 275.0f}, {287.0f, 126.0f});
	}
	int i = slot - 2;
	return FloatRect({510.0f + 243.0f * (i % 4), 461.0f + 145.0f * (i / 4)}, {225.0f, 124.0f});
}

// The top two tiles show the selected act; the remaining eight show other acts.
int LevelSelectionScreen::levelAtSlot(int slot) const
{
	if (slot < 2)
	{
		return selectedAct * 2 + slot;
	}
	int index = slot - 2;
	if (index >= selectedAct * 2)
	{
		index += 2;
	}
	return index;
}

void LevelSelectionScreen::activate(int index)
{
	selected = index;
	selectedAct = index / 2;
	if (progress != NULL && progress->isUnlocked(index))
	{
		request = index;
		message = "";
	}
	else
	{
		message = "Complete the previous mission to unlock this level.";
	}
}

void LevelSelectionScreen::updateHover(Vector2f point)
{
	hovered = -1;
	for (int i = 0; i < 10; i++)
	{
		if (tileBounds(i).contains(point))
		{
			hovered = levelAtSlot(i);
			break;
		}
	}
}

void LevelSelectionScreen::handleEvent(const Event& event, RenderWindow& window)
{
	if (const Event::MouseMoved* mouse = event.getIf<Event::MouseMoved>())
	{
		updateHover(window.mapPixelToCoords(mouse->position));
	}
	if (const Event::MouseButtonPressed* mouse = event.getIf<Event::MouseButtonPressed>())
	{
		if (mouse->button != Mouse::Button::Left)
		{
			return;
		}
		Vector2f point = window.mapPixelToCoords(mouse->position);
		if (FloatRect({65, 790}, {220, 65}).contains(point))
		{
			request = -2;
			return;
		}
		for (int act = 0; act < 5; act++)
		{
			if (actBounds(act).contains(point))
			{
				selectedAct = act;
				selected = act * 2;
				hovered = -1;
				message = "";
				return;
			}
		}
		updateHover(point);
		if (hovered >= 0)
		{
			activate(hovered);
		}
	}
	if (const Event::KeyPressed* key = event.getIf<Event::KeyPressed>())
	{
		if (key->code == Keyboard::Key::Escape)
		{
			request = -2;
		}
		else if (key->code == Keyboard::Key::Enter)
		{
			activate(selected);
		}
		else if (key->code == Keyboard::Key::Up || key->code == Keyboard::Key::Down)
		{
			selectedAct = (selectedAct + (key->code == Keyboard::Key::Up ? 4 : 1)) % 5;
			selected = selectedAct * 2;
			message = "";
		}
		else if (key->code == Keyboard::Key::Left || key->code == Keyboard::Key::Right)
		{
			selected = selectedAct * 2 + (1 - selected % 2);
			message = "";
		}
	}
}

int LevelSelectionScreen::takeRequest()
{
	int result = request;
	request = -1;
	return result;
}

void LevelSelectionScreen::highlight(RenderWindow& window, FloatRect bounds, Color color)
{
	// Match the clipped corners of the existing artwork.
	ConvexShape shape(8);
	float w = bounds.size.x, h = bounds.size.y, c = 18.0f;
	shape.setPoint(0, {c, 0});
	shape.setPoint(1, {w-c, 0});
	shape.setPoint(2, {w, c});
	shape.setPoint(3, {w, h-c});
	shape.setPoint(4, {w-c, h});
	shape.setPoint(5, {c, h});
	shape.setPoint(6, {0, h-c});
	shape.setPoint(7, {0, c});
	shape.setPosition(bounds.position);
	shape.setFillColor(Color(color.r, color.g, color.b, 28));
	shape.setOutlineColor(color);
	shape.setOutlineThickness(3.0f);
	window.draw(shape);
}

void LevelSelectionScreen::draw(RenderWindow& window)
{
	const char* names[10] = {"Map the City", "Scout the Districts", "Fastest Escape", "Toll Trap", "Build the Tunnel", "Power the District", "Schedule the Heist", "Crew Assignment", "Find the Weak Point", "Escape Capacity"};
	const char* acts[5] = {"Exploring the City", "The Escape Route", "Connecting the City", "The Master Plan", "The Final Escape"};
	image(window, background, {0, 0}, {1600, 900});
	highlight(window, actBounds(selectedAct), Color(55, 235, 185));
	fittedText(window, string("Act ") + intToString(selectedAct + 1) + ": " + acts[selectedAct], 25, {825, 218}, Color(65, 34, 22), 570, true);
	for (int slot = 0; slot < 10; slot++)
	{
		int index = levelAtSlot(slot);
		FloatRect r = tileBounds(slot);
		float x = r.position.x + r.size.x / 2.0f;
		float y = r.position.y;
		bool unlocked = progress != NULL && progress->isUnlocked(index);
		if (index == selected || index == hovered)
		{
			highlight(window, r, unlocked ? Color(55, 235, 185) : Color(160, 140, 165));
		}
		Color ink = unlocked ? Color(255, 235, 190) : Color(185, 170, 190);
		fittedText(window, intToString(index / 2 + 1) + "." + intToString(index % 2 + 1), 28, {x, y + 27}, ink, r.size.x - 20, true);
		fittedText(window, names[index], 19, {x, y + 59}, ink, r.size.x - 24, true);
		if (!unlocked)
		{
			image(window, lockIcon, {x - 15, y + 80}, {30, 30});
		}
		else
		{
			for (int i = 0; i < 3; i++)
			{
				image(window, starIcon, {x - 45 + 31.0f * i, y + 80}, {28, 28}, i < progress->getStars(index) ? Color::White : Color(95, 80, 100));
			}
		}
	}
	image(window, button, {65, 790}, {220, 65});
	fittedText(window, "BACK", 24, {175, 822}, Color(255, 225, 150), 180, true);
	int cleared = progress == NULL ? 0 : progress->getClearedCount();
	int stars = progress == NULL ? 0 : progress->getTotalStars();
	fittedText(window, intToString(cleared) + " / 10 Missions Cleared     |     " + intToString(stars) + " / 30 Stars", 23, {850, 815}, Color(255, 225, 150), 850, true);
	fittedText(window, message, 19, {850, 765}, Color(255, 180, 150), 950, true);
}

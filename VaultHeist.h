#pragma once
#include <SFML/Graphics.hpp>
#include "MainMenu.h"
#include "LevelSelectionScreen.h"
#include "CampaignSave.h"
#include "AudioManager.h"
#include "SettingsScreen.h"
#include "CampaignLevels.h"
using namespace sf;
using namespace std;

class VaultHeist
{
private:
	RenderWindow window;
	AudioManager audio;
	SettingsScreen* settingsScreen;
	MainMenu* mainMenu;
	LevelSelectionScreen* levelSelection;
	CampaignSave campaignSave;
	int currentScreen;
	bool controlsFromMenu;
	bool openCampaignLevel(int index);
	void handleEvents();
	void update();
	void draw();
	void openMenu();
public:
	VaultHeist(bool windowed = false);
	~VaultHeist();
	void run();
};

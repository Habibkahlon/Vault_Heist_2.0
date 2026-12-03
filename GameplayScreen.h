#pragma once
#include "LevelManager.h"
#include "MapChallenge.h"
#include "ScoutChallenge.h"
#include "ScheduleChallenge.h"
#include "CrewChallenge.h"
#include "GraphRenderer.h"
#include "UIButton.h"
#include "AudioManager.h"

class GameplayScreen
{
private:
	AudioManager* audioManager;
	int lastAudioHoveredChest;
	LevelManager manager;
	MapChallenge challenge;
	ScoutChallenge scout;
	UIButton stepButton, runButton;
	void scoutClick(Vector2f mouse);
	void scoutVisit(int vertex);
	bool autoRunning;
	int assistance;
	Clock traversalClock;
	void scoutAdvance();
	void drawScout(RenderWindow& window, Vector2f mouse);
	bool scouting() const;
	// Act 4 (Student 2): level 4.1 topological sort, level 4.2 bipartite
	ScheduleChallenge schedule;
	CrewChallenge crew;
	UIButton claimButton, crewSubmit;   // "Impossible" / "Not bipartite", and "Submit teams"
	bool scheduling() const;
	bool crewing() const;
	void scheduleClick(Vector2f mouse);
	void crewClick(Vector2f mouse);
	void act4Check(bool levelSolved);
	void drawSchedule(RenderWindow& window, Vector2f mouse);
	void drawCrew(RenderWindow& window, Vector2f mouse);
	int mistakes() const;
	int progress() const;
	int total() const;
	GraphRenderer renderer;
	Font font;
	Texture background, missionTexture, logTexture, alarmTexture;
	int backgroundAct;
	bool missionLoaded, logLoaded, alarmLoaded;
	bool fontLoaded, backgroundLoaded;
	bool vertices[50], edges[250];
	UIButton answers[8], submit, restart, back, tabs[3];
	int answer, tab, result;
	bool leaving, showResult, nextRequested;
	Texture starTexture;
	UIButton popupRetry, popupSelect, popupNext;
	bool starLoaded;
	void drawResultPopup(RenderWindow& window);
	string feedback;
	void clearSelection();
	void playSound(int effect);
	void panel(RenderWindow& window, const Texture& texture, bool loaded, float x, float y, float w, float h);
	void plaque(RenderWindow& window, float x, float y, float w, float h);
	void centered(RenderWindow& window, const string& value, float x, float y, unsigned int size);
	void ink(RenderWindow& window, const string& value, float x, float y, unsigned int size);
	void text(RenderWindow& window, const string& value, float x, float y, unsigned int size);
public:
	GameplayScreen();
	void setAudioManager(AudioManager* manager);
	bool open(int act, int level);
	void handleEvent(const Event& event, RenderWindow& window);
	void draw(RenderWindow& window);
	void update(bool focused);
	bool takeBack();
	bool takeNext();
	int getStars() const;
	int getAct() const;
	const string& getTitle() const;
};

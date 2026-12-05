#pragma once
#include "LevelManager.h"
#include "1.1-MapChallenge.h"
#include "1.2-ScoutChallenge.h"
#include "2.1-DijkstraChallenge.h"
#include "2.2-BellmanFordChallenge.h"
#include "3.1-KruskalChallenge.h"
#include "3.2-PrimChallenge.h"
#include "4.1-ScheduleChallenge.h"
#include "4.2-CrewChallenge.h"
#include "5.1-WeakPointChallenge.h"
#include "5.2-FlowChallenge.h"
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
	DijkstraChallenge dijkstraChallenge;
	BellmanFordChallenge bellmanChallenge;
	KruskalChallenge kruskalChallenge;
	PrimChallenge primChallenge;
	UIButton acceptEdge, rejectEdge;
	bool spanning() const;
	void mstClick(Vector2f mouse);
	void mstFeedback(bool correct);
	void drawMST(RenderWindow& window, Vector2f mouse);
	bool routing() const;
	void routeClick(Vector2f mouse);
	void routeStep(int id);
	void drawRoute(RenderWindow& window, Vector2f mouse);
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
	// Act 5 (Student 2): level 5.1 LowLink weak points, level 5.2 Edmonds-Karp max flow
	WeakPointChallenge weak;
	FlowChallenge flow;
	// The two action buttons of the Act 4 and Act 5 levels; their labels change per level:
	// 4.1 Impossible | 4.2 Submit teams + Not bipartite | 5.1 Submit | 5.2 Clear path + No more paths / Finish
	UIButton actionButton, altButton;
	bool scheduling() const;
	bool crewing() const;
	bool weakPointing() const;
	bool flowing() const;
	void scheduleClick(Vector2f mouse);
	void crewClick(Vector2f mouse);
	void weakClick(Vector2f mouse);
	void flowClick(Vector2f mouse);
	void guidedStep();
	bool guidedClick(Vector2f mouse);
	void drawGuided(RenderWindow& window, Vector2f mouse);
	void endCheck(bool levelSolved);   // shared by the Act 4 and Act 5 levels: heat check, then victory check
	void drawSchedule(RenderWindow& window, Vector2f mouse);
	void drawCrew(RenderWindow& window, Vector2f mouse);
	void drawWeak(RenderWindow& window, Vector2f mouse);
	void drawFlow(RenderWindow& window, Vector2f mouse);
	int mistakes() const;
	int progress() const;
	int total() const;
	GraphRenderer renderer;
	int hoveredEdge(RenderWindow& window, Vector2f mouse, bool enabled, bool vertexPriority = false) const;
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
	void inkCentered(RenderWindow& window, const string& value, float x, float y, unsigned int size);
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

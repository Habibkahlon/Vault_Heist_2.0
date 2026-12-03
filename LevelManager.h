#pragma once
#include "LevelData.h"
#include "Graph.h"

class LevelManager
{
private:
	LevelData currentLevel;
	Graph graph;
	bool levelLoaded = false;
	void loadLevel1_1();
	void loadLevel1_2();
public:
	bool loadLevel(int act, int level);
	const LevelData& getLevel() const;
	const Graph& getGraph() const;
	bool isLevelLoaded() const;
};

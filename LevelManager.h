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
	void loadLevel4_1(int round);
	void loadLevel4_2(int round);
	void loadLevel5_1();
	void loadLevel5_2();
public:
	bool loadLevel(int act, int level);
	// Act 4 levels have two rounds with two different graphs: 0 = first graph, 1 = graph with the extra edge.
	void loadRound(int round);
	const LevelData& getLevel() const;
	const Graph& getGraph() const;
	bool isLevelLoaded() const;
};

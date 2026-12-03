#include "LevelManager.h"

bool LevelManager::loadLevel(int act, int level)
{
	graph.clear();
	currentLevel = LevelData();
	levelLoaded = false;
	if (act != 1 || (level != 1 && level != 2))
	{
		return false;
	}
	if (level == 1)
	{
		loadLevel1_1();
	}
	else
	{
		loadLevel1_2();
	}
	levelLoaded = true;
	return true;
}

void LevelManager::loadLevel1_1()
{
	currentLevel = {"1.1", "Map the City", "Inspect the network and answer the questions.", 1, 1, -1, -1, 4, 1, -1};
	graph.addVertex("A", 465, 470);
	graph.addVertex("B", 650, 340);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 890, 340);
	graph.addVertex("E", 890, 600);
	graph.addVertex("F", 1080, 470);
	graph.addEdge(0, 1);
	graph.addEdge(0, 2);
	graph.addEdge(1, 2);
	graph.addEdge(1, 3);
	graph.addEdge(2, 4);
	graph.addEdge(3, 4);
	graph.addEdge(4, 5);
}

const LevelData& LevelManager::getLevel() const
{
	return currentLevel;
}
const Graph& LevelManager::getGraph() const
{
	return graph;
}
bool LevelManager::isLevelLoaded() const
{
	return levelLoaded;
}

void LevelManager::loadLevel1_2()
{
	currentLevel = {"1.2", "Scout the Districts", "Explore the districts using BFS and DFS.", 1, 2, 0, -1, 4, 1, -1};
	graph.addVertex("A", 480, 430);
	graph.addVertex("B", 650, 320);
	graph.addVertex("C", 650, 540);
	graph.addVertex("D", 830, 430);
	graph.addVertex("E", 1030, 330);
	graph.addVertex("F", 1030, 570);
	graph.addEdge(0, 1);
	graph.addEdge(0, 2);
	graph.addEdge(1, 3);
	graph.addEdge(2, 3);
	graph.addEdge(4, 5);
}

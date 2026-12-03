#include "LevelManager.h"

bool LevelManager::loadLevel(int act, int level)
{
	graph.clear();
	currentLevel = LevelData();
	levelLoaded = false;
	if ((act != 1 && act != 4) || (level != 1 && level != 2))
	{
		return false;
	}
	if (act == 4)
	{
		if (level == 1)
		{
			loadLevel4_1(0);
		}
		else
		{
			loadLevel4_2(0);
		}
	}
	else if (level == 1)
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

void LevelManager::loadRound(int round)
{
	if (!levelLoaded || currentLevel.act != 4)
	{
		return;
	}
	graph.clear();
	if (currentLevel.level == 1)
	{
		loadLevel4_1(round);
	}
	else
	{
		loadLevel4_2(round);
	}
}

// Level 4.1 "Schedule the Heist": directed edges, "from" must be done before "to".
// Round 0 is a DAG. Round 1 adds F -> C, which closes the loop C -> D -> F -> C.
void LevelManager::loadLevel4_1(int round)
{
	currentLevel = {"4.1", "Schedule the Heist", "Schedule the tasks. An arrow means: finish the first task before the second.", 4, 1, -1, -1, 4, 1, -1};
	graph.addVertex("A", 465, 470);
	graph.addVertex("B", 650, 340);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 890, 340);
	graph.addVertex("E", 890, 600);
	graph.addVertex("F", 1080, 470);
	graph.addEdge(0, 1, 1, 0, true); // A -> B
	graph.addEdge(0, 2, 1, 0, true); // A -> C
	graph.addEdge(1, 3, 1, 0, true); // B -> D
	graph.addEdge(2, 3, 1, 0, true); // C -> D
	graph.addEdge(2, 4, 1, 0, true); // C -> E
	graph.addEdge(3, 5, 1, 0, true); // D -> F
	graph.addEdge(4, 5, 1, 0, true); // E -> F
	if (round == 1)
	{
		graph.addEdge(5, 2, 1, 0, true); // F -> C
	}
}

// Level 4.2 "Crew Assignment": an undirected edge joins two members who cannot share a team.
// Round 0 can be split into two teams. Round 1 adds D - E, which makes the odd cycle B - D - E.
void LevelManager::loadLevel4_2(int round)
{
	currentLevel = {"4.2", "Crew Assignment", "Split the crew into two teams. Linked members cannot share a team.", 4, 2, -1, -1, 4, 1, -1};
	graph.addVertex("A", 465, 470);
	graph.addVertex("B", 650, 340);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 890, 340);
	graph.addVertex("E", 890, 600);
	graph.addVertex("F", 1080, 470);
	graph.addEdge(0, 1); // A - B
	graph.addEdge(0, 2); // A - C
	graph.addEdge(1, 3); // B - D
	graph.addEdge(2, 4); // C - E
	graph.addEdge(3, 5); // D - F
	graph.addEdge(4, 5); // E - F
	graph.addEdge(1, 4); // B - E
	if (round == 1)
	{
		graph.addEdge(3, 4); // D - E
	}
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

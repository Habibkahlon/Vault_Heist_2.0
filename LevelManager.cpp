#include "LevelManager.h"

bool LevelManager::loadLevel(int act, int level)
{
	graph.clear();
	currentLevel = LevelData();
	levelLoaded = false;
	if ((act != 1 && act != 4 && act != 5) || (level != 1 && level != 2))
	{
		return false;
	}
	if (act == 5)
	{
		if (level == 1)
		{
			loadLevel5_1();
		}
		else
		{
			loadLevel5_2();
		}
	}
	else if (act == 4)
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
	if (!levelLoaded || (currentLevel.act != 4 && !(currentLevel.act == 5 && currentLevel.level == 1)))
	{
		return;
	}
	graph.clear();
	if (currentLevel.act == 5)
	{
		loadLevel5_1(); // 5.1 uses the same network in both rounds; only the question changes
	}
	else if (currentLevel.level == 1)
	{
		loadLevel4_1(round);
	}
	else
	{
		loadLevel4_2(round);
	}
}

// Level 5.1 "Find the Weak Point": an undirected network of 7 members.
// Two triangles (A-B-C and D-E-F) joined by the link C-D, plus G hanging off F.
//   Bridges (streets): C-D and F-G.        Articulation points (districts): C, D and F.
void LevelManager::loadLevel5_1()
{
	currentLevel = {"5.1", "Find the Weak Point", "Find the streets and districts whose loss splits the network.", 5, 1, -1, -1, 4, 1, -1};
	graph.addVertex("A", 460, 350);
	graph.addVertex("B", 460, 590);
	graph.addVertex("C", 610, 470);
	graph.addVertex("D", 790, 470);
	graph.addVertex("E", 930, 350);
	graph.addVertex("F", 930, 590);
	graph.addVertex("G", 1080, 470);
	graph.addEdge(0, 1); // A - B
	graph.addEdge(1, 2); // B - C
	graph.addEdge(0, 2); // A - C
	graph.addEdge(2, 3); // C - D   (bridge)
	graph.addEdge(3, 4); // D - E
	graph.addEdge(4, 5); // E - F
	graph.addEdge(3, 5); // D - F
	graph.addEdge(5, 6); // F - G   (bridge)
}

// Level 5.2 "Escape Capacity": a directed capacity network, source S (vertex 0) and sink T (vertex 7).
// addEdge(from, to, weight, capacity, directed).
// The shape is a main road S -> A -> B -> T with a detour above (S -> E -> F -> B)
// and a detour below (A -> C -> D -> T). The main road is the only shortest path, so Edmonds-Karp
// takes it first; the best flow then needs the REVERSE edge of A -> B to reroute part of it.
void LevelManager::loadLevel5_2()
{
	currentLevel = {"5.2", "Escape Capacity", "Push as much flow as possible from S to T.", 5, 2, 0, 7, 4, 1, -1};
	graph.addVertex("S", 465, 470);
	graph.addVertex("A", 645, 470);
	graph.addVertex("B", 885, 470);
	graph.addVertex("C", 760, 595);
	graph.addVertex("D", 960, 595);
	graph.addVertex("E", 560, 345);
	graph.addVertex("F", 760, 345);
	graph.addVertex("T", 1080, 470);
	graph.addEdge(0, 1, 1, 2, true); // S -> A  capacity 2
	graph.addEdge(1, 2, 1, 2, true); // A -> B  capacity 2
	graph.addEdge(2, 7, 1, 2, true); // B -> T  capacity 2
	graph.addEdge(1, 3, 1, 1, true); // A -> C  capacity 1
	graph.addEdge(3, 4, 1, 1, true); // C -> D  capacity 1
	graph.addEdge(4, 7, 1, 1, true); // D -> T  capacity 1
	graph.addEdge(0, 5, 1, 1, true); // S -> E  capacity 1
	graph.addEdge(5, 6, 1, 1, true); // E -> F  capacity 1
	graph.addEdge(6, 2, 1, 1, true); // F -> B  capacity 1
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

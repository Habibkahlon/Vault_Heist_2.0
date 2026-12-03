#pragma once
#include "BFS.h"
#include "DFS.h"
#include "ConnectedComponents.h"
#include "CycleDetection.h"

class ScoutChallenge
{
private:
	BFS bfs;
	DFS dfs;
	ConnectedComponents components;
	CycleDetection cycle;
	int stage = 0, position = 0, mistakes = 0;
public:
	void reset(const Graph& graph);
	int getStage() const;
	int getMistakes() const;
	int getPosition() const;
	int getCount() const;
	int expected() const;
	int parentEdge(int vertex) const;
	bool choose(int vertex);
	bool submit(int answer);
	string order(const Graph& graph, bool reference, bool depth) const;
	string frontier(const Graph& graph) const;
	int componentCount() const;
	bool hasCycle() const;
};

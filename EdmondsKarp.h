#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

struct ResidualEdge
{
	int to;
	int capacity;
	int reverse;
	int next;
};

class EdmondsKarp
{
private:
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;
	static const int MAX_RESIDUAL_EDGES = 500;

	ResidualEdge residualEdges[MAX_RESIDUAL_EDGES];

	int head[MAX_VERTICES];
	int parentEdge[MAX_VERTICES];
	int queue[MAX_VERTICES];

	bool reachable[MAX_VERTICES];

	int residualEdgeCount;
	int maxFlow;
	int minCutCapacity;

	void addResidualEdge(int from, int to, int capacity);
	bool bfs(int source, int sink);
	void calculateMinCut(const Graph& graph);

public:
	void run(const Graph& graph, int source, int sink, AlgorithmState& state);

	int getMaxFlow() const;
	int getMinCutCapacity() const;
	int getEdgeFlow(int edgeId) const;
	int getResidualCapacity(int edgeId) const;
	bool isReachable(int vertex) const;
};
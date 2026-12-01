#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class EdmondsKarp
{
private:
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;
	// Each original directed edge has paired residual edges (2*i and 2*i+1).
	// Original edge flow is the reverse residual capacity.
	int residualCapacity[2 * MAX_EDGES];
	int residualTo[2 * MAX_EDGES];
	int residualHead[MAX_VERTICES];
	int residualNext[2 * MAX_EDGES];
	int parentEdge[MAX_VERTICES];
	int queue[MAX_VERTICES];
	int totalFlow;
	bool sourceSide[MAX_VERTICES];
	int cutCapacity;

public:
	void run(const Graph& graph, int source, int sink, AlgorithmState& state);

	int getFlow(int edge) const;
	int getResidualCapacity(int edge, bool reverse) const;
	int getTotalFlow() const;
	int getParentEdge(int vertex) const;
	bool isSourceSide(int vertex) const;
	int getCutCapacity() const;
};

#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class ConnectedComponents
{
private:
	static const int MAX_VERTICES = 50;
	int component[MAX_VERTICES];
	int componentCount;

public:
	ConnectedComponents();
	void run(const Graph& graph, AlgorithmState& state);

	int getComponent(int vertex) const;
	int getComponentCount() const;
};

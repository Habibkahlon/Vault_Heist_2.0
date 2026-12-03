#pragma once
#include "Graph.h"
#include "ChestRenderer.h"

class GraphRenderer
{
private:
	ChestRenderer chest;
public:
	GraphRenderer();
	void draw(RenderWindow& window, const Graph& graph, const bool* vertices, const bool* edges, Vector2f mouse, int target = -1);
	int pickVertex(const Graph& graph, Vector2f mouse) const;
	int pickEdge(const Graph& graph, Vector2f mouse) const;
};
